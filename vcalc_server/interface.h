/**
 * @file interface.h
 * @author Урусов В.Э.
 * @version 1.0
 * @date 07.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Интерфейс командной строки
 */
#pragma once
#include <boost/program_options.hpp>
#include <cstdint>
#include <string>

namespace po = boost::program_options;

/** @brief Параметры, полученные из командной строки */
struct Params {
    std::string baseFile; ///< имя файла с базой клиентов
    std::string logFile;  ///< имя файла журнала
    uint16_t port;        ///< номер порта сервера
};

/** @brief Разбор параметров командной строки
 *  @details Использует библиотеку boost program_options.
 *  Параметры: -h, -b, -l, -p. Запуск без параметров равносилен запросу справки.
 */
class Interface {
private:
    po::options_description desc; ///< описание параметров
    po::variables_map vm;         ///< результаты парсинга
    Params params;                ///< полученные параметры
public:
    /// @brief Конструктор, создает парсер и добавляет в него параметры
    Interface();
    /** @brief Разбор параметров командной строки
     *  @param [in] argc Количество параметров
     *  @param [in] argv Массив параметров
     *  @return true - параметры получены, false - нужно выдать справку
     *  @throw po::error при ошибках в параметрах
     */
    bool Parser(int argc, const char** argv);
    /** @brief Описание параметров для справки
     *  @return Строка со справкой
     */
    std::string getDescription();
    /** @brief Получить параметры
     *  @return Структура с параметрами
     */
    Params getParams() {
        return params;
    };
};
