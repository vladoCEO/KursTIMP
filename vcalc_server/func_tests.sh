#!/bin/bash
# Функциональные тесты сервера vcalc
# Запуск из папки с программой: ./func_tests.sh
# Перед запуском: собрать сервер (make) и остановить другие копии сервера (порт 33333 должен быть свободен)

SERVER=./vcalc
CLIENT=${CLIENT:-../dumb_client/client_int32_t}  # официальный тестовый клиент
PORT=33333
BASE=test_base.conf     # временная база клиентов
LOG=func_test.log       # журнал сервера во время тестов
REPORT=func_results.txt # результаты тестов
LOGIN=user
PASS='P@ssW0rd'
SALT=4F9C429F5C6884DB
PID=""
TOTAL=0
PASSED=0

# запуск сервера в фоне
start_server() {
    $SERVER -b $BASE -l $LOG -p $PORT &
    PID=$!
    sleep 1
}

# остановка сервера
stop_server() {
    if [ -n "$PID" ]; then
        kill $PID 2>/dev/null
        { wait $PID; } 2>/dev/null
        PID=""
    fi
}

# вывод результата теста: $1 - название, $2 - код проверки (0 - пройден)
result() {
    TOTAL=$((TOTAL + 1))
    if [ "$2" -eq 0 ]; then
        PASSED=$((PASSED + 1))
        echo "$1: ПРОЙДЕН" | tee -a $REPORT
    else
        echo "$1: НЕ ПРОЙДЕН" | tee -a $REPORT
    fi
}

# аутентификация: $1 - логин, $2 - пароль
# ответ сервера записывается в ANS, соединение остается открытым (дескриптор 3)
auth() {
    local hash=$(echo -n "$SALT$2" | md5sum | awk '{print toupper($1)}')
    exec 3<>/dev/tcp/127.0.0.1/$PORT
    echo -n "$1$SALT$hash" >&3
    ANS=""
    read -r -n 3 -t 1 ANS <&3
}

# запись числа int32 в сокет в виде 4 байт (младший байт первым)
send_int32() {
    printf "$(printf '\\x%02x\\x%02x\\x%02x\\x%02x' $(($1 & 255)) $((($1 >> 8) & 255)) $((($1 >> 16) & 255)) $((($1 >> 24) & 255)))" >&3
}

# проверка наличия программ
if [ ! -x $SERVER ]; then echo "Нет файла $SERVER, выполните make"; exit 1; fi
if [ ! -x $CLIENT ]; then echo "Нет тестового клиента $CLIENT"; exit 1; fi

rm -f $LOG $REPORT
echo "user:$PASS" > $BASE
echo "Функциональное тестирование, $(date '+%d.%m.%Y %H:%M:%S')" | tee $REPORT

# --- Тест 1: справка ---
$SERVER > out1.txt; RC1=$?
$SERVER -h > out2.txt; RC2=$?
[ $RC1 -eq 0 ] && [ $RC2 -eq 0 ] && grep -q "Allowed options" out1.txt && grep -q "Allowed options" out2.txt
result "Тест 1. Справка (без параметров и -h)" $?

# --- Тест 2: неверный параметр ---
$SERVER -p abc > /dev/null 2> err.txt; RC=$?
[ $RC -eq 1 ] && grep -q "error:" err.txt && grep -q "Use -h for help" err.txt
result "Тест 2. Неверное значение параметра -p" $?

# --- Тест 3: нет файла базы клиентов ---
$SERVER -b net_takogo.conf -l $LOG -p $PORT > /dev/null 2> err.txt; RC=$?
[ $RC -eq 2 ] && grep -q "Cannot open clients base" err.txt \
    && grep -qF "| CRITICAL | Cannot open clients base: net_takogo.conf" $LOG
result "Тест 3. Ошибка чтения базы клиентов" $?

# --- Тест 4: порт занят ---
start_server
$SERVER -b $BASE -l $LOG -p $PORT > /dev/null 2> err.txt; RC=$?
stop_server
[ $RC -eq 2 ] && grep -qF "| CRITICAL | bind: Address already in use" $LOG
result "Тест 4. Порт уже занят" $?

# дальше тесты работают с одним запущенным сервером
start_server

# --- Тест 5: неверный пароль ---
auth $LOGIN wrong_password; exec 3>&-
sleep 1
[ "$ANS" = "ERR" ] && grep -qF "| NON-CRITICAL | client 127.0.0.1: authentication failed, login: user" $LOG
result "Тест 5. Аутентификация с неверным паролем" $?

# --- Тест 6: неизвестный логин ---
auth nobody $PASS; exec 3>&-
sleep 1
[ "$ANS" = "ERR" ] && grep -qF "| NON-CRITICAL | client 127.0.0.1: authentication failed, login: nobody" $LOG
result "Тест 6. Аутентификация с неизвестным логином" $?

# --- Тест 7: корректная работа (официальный клиент) ---
$CLIENT -H MD5 -S c > out7.txt 2>&1
grep -q "answer: OK" out7.txt && grep -q "vector 1: 24" out7.txt && [ "$(grep -c 'vector [234]: 2147483647' out7.txt)" -eq 3 ]
result "Тест 7. Работа с корректными данными" $?

# --- Тест 8: переполнение вниз (вектор -100000, 100000) ---
auth $LOGIN $PASS
send_int32 1          # число векторов
send_int32 2          # размер вектора
send_int32 -100000
send_int32 100000
RES=$(timeout 3 head -c 4 <&3 | od -An -td4 | tr -d ' ')
exec 3>&-
[ "$ANS" = "OK" ] && [ "$RES" = "-2147483648" ]
result "Тест 8. Переполнение вниз" $?

# --- Тест 9: устойчивость ---
for i in $(seq 100); do
    $CLIENT -H MD5 -S c > /dev/null 2>&1
done
exec 3<>/dev/tcp/127.0.0.1/$PORT; echo -n "hello" >&3; exec 3>&-   # неверное сообщение
exec 3<>/dev/tcp/127.0.0.1/$PORT; exec 3>&-                         # соединение без данных
auth $LOGIN wrong_password; exec 3>&-                               # ошибка аутентификации
$CLIENT -H MD5 -S c > out9.txt 2>&1
kill -0 $PID 2>/dev/null && grep -q "vector 1: 24" out9.txt
result "Тест 9. Устойчивость (100 клиентов и клиенты с ошибками)" $?

stop_server

# --- Тест 10: формат журнала ---
BAD=$(grep -vcE '^[0-9]{4}-[0-9]{2}-[0-9]{2} [0-9]{2}:[0-9]{2}:[0-9]{2} \| (NON-)?CRITICAL \| ' $LOG)
[ -s $LOG ] && [ "$BAD" -eq 0 ]
result "Тест 10. Формат записей журнала" $?

rm -f out1.txt out2.txt out7.txt out9.txt err.txt $BASE
echo "Пройдено тестов: $PASSED из $TOTAL" | tee -a $REPORT
