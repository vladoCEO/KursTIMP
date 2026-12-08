/**
 * @file server.h
 * @author Урусов В.Э.
 * @version 1.0
 * @date 07.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Сетевая часть сервера
 */
#pragma once
#include "auth_base.h"
#include "logger.h"
#include <cstdint>
#include <string>

/** @brief Однопоточный TCP-сервер
 *  @details Клиенты обслуживаются по очереди: аутентификация (MD5, соль
 *  формирует клиент), затем прием векторов int32_t и отправка произведения
 *  значений каждого вектора. Ошибки одного клиента не останавливают сервер.
 */
class Server {
private:
    int listen_sock;      ///< слушающий сокет
    const AuthBase& base; ///< база клиентов
    Logger& log;          ///< журнал работы
    /** @brief Аутентификация клиента
     *  @param [in] sock Сокет клиента
     *  @throw NetworkError при сетевых ошибках
     *  @throw AuthError при неверном сообщении, логине или пароле
     */
    void authenticate(int sock);
    /** @brief Обслуживание клиента: аутентификация и вычисления
     *  @param [in] sock Сокет клиента
     *  @throw NetworkError при сетевых ошибках
     *  @throw AuthError при ошибках аутентификации
     */
    void serve(int sock);
public:
    /** @brief Конструктор, создает сокет и привязывает порт
     *  @param [in] port Номер порта
     *  @param [in] base База клиентов
     *  @param [in] log Журнал работы
     *  @throw NetworkError (критическая) при ошибках socket, bind, listen
     */
    Server(uint16_t port, const AuthBase& base, Logger& log);
    /// @brief Деструктор, закрывает слушающий сокет
    ~Server();
    /// @brief Бесконечный цикл приема и обслуживания клиентов
    void run();
};
