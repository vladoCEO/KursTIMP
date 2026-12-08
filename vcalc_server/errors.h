/**
 * @file errors.h
 * @author Урусов В.Э.
 * @version 1.0
 * @date 07.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Классы исключений программы
 */
#pragma once
#include <stdexcept>
#include <string>

/** @brief Базовый класс ошибок программы
 *  @details Хранит признак критичности ошибки. Критическая ошибка
 *  приводит к завершению программы, некритическая - нет.
 */
class ProgramError : public std::runtime_error {
private:
    bool critical; ///< признак критичности ошибки
public:
    /** @brief Конструктор
     *  @param [in] msg Текст ошибки
     *  @param [in] crit Признак критичности (по умолчанию false)
     */
    ProgramError(const std::string& msg, bool crit = false)
        : std::runtime_error(msg), critical(crit) {}
    /** @brief Узнать критичность ошибки
     *  @return true, если ошибка критическая
     */
    bool isCritical() const { return critical; }
};

/** @brief Ошибки работы с файлами */
class IOError : public ProgramError {
public:
    using ProgramError::ProgramError;
};

/** @brief Сетевые ошибки */
class NetworkError : public ProgramError {
public:
    using ProgramError::ProgramError;
};

/** @brief Ошибки аутентификации */
class AuthError : public ProgramError {
public:
    using ProgramError::ProgramError;
};
