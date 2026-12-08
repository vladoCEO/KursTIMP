/**
 * @file logger.h
 * @author Урусов В.Э.
 * @version 1.0
 * @date 07.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Журнал работы программы
 */
#pragma once
#include <fstream>
#include <string>

/** @brief Журнал работы программы
 *  @details Запись в журнале имеет вид: дата и время | критичность | параметры ошибки
 */
class Logger {
private:
    std::ofstream f; ///< файл журнала
public:
    /** @brief Конструктор, открывает файл журнала
     *  @param [in] name Имя файла журнала
     *  @throw IOError (критическая), если файл не удалось открыть
     */
    explicit Logger(const std::string& name);
    /** @brief Записать сообщение об ошибке
     *  @param [in] critical Признак критичности ошибки
     *  @param [in] msg Параметры ошибки
     */
    void write(bool critical, const std::string& msg);
};
