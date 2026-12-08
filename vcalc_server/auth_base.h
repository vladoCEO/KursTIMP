/**
 * @file auth_base.h
 * @author Урусов В.Э.
 * @version 1.0
 * @date 07.12.2026
 * @copyright ИБСТ ПГУ
 * @brief База клиентов (логин:пароль)
 */
#pragma once
#include <map>
#include <string>

/** @brief База клиентов
 *  @details Файл текстовый, каждая строка имеет вид логин:пароль.
 *  Строки неверного формата пропускаются.
 */
class AuthBase {
private:
    std::map<std::string, std::string> users; ///< клиенты: логин -> пароль
public:
    /** @brief Конструктор, читает файл с базой клиентов
     *  @param [in] fileName Имя файла с базой
     *  @throw IOError (критическая), если файл не открыт или в нем нет клиентов
     */
    explicit AuthBase(const std::string& fileName);
    /** @brief Поиск пароля клиента по логину
     *  @param [in] login Логин клиента
     *  @param [out] pass Пароль клиента, если логин найден
     *  @return true, если логин найден
     */
    bool getPassword(const std::string& login, std::string& pass) const;
    /** @brief Количество клиентов в базе
     *  @return Количество клиентов
     */
    size_t size() const { return users.size(); }
};
