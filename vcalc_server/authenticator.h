/**
 * @file authenticator.h
 * @author Урусов В.Э.
 * @version 1.0
 * @date 07.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Проверка хеша аутентификации (MD5)
 */
#pragma once
#include <string>

/** @brief Функции аутентификации
 *  @details Хеш вычисляется как MD5(SALT16 + PASSWORD) и записывается
 *  в шестнадцатеричном виде. Соль формирует клиент.
 */
class Authenticator {
public:
    /** @brief Проверка, что строка состоит из шестнадцатеричных цифр
     *  @param [in] s Проверяемая строка
     *  @return true, если все символы - шестнадцатеричные цифры
     */
    static bool isHex(const std::string& s);
    /** @brief Проверка хеша, полученного от клиента
     *  @param [in] salt16 Соль (16 шестнадцатеричных цифр)
     *  @param [in] password Пароль клиента из базы
     *  @param [in] hash16 Хеш от клиента (32 шестнадцатеричные цифры)
     *  @return true, если хеш верный
     */
    static bool verify(const std::string& salt16,
                       const std::string& password,
                       const std::string& hash16);
};
