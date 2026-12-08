/**
 * @file main.cpp
 * @author Урусов В.Э.
 * @version 1.0
 * @date 07.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Главная функция сервера (вариант 46: MD5, произведение, int32_t, соль формирует клиент)
 */
#include "auth_base.h"
#include "errors.h"
#include "interface.h"
#include "logger.h"
#include "server.h"
#include <iostream>

/** @brief Главная функция
 *  @param [in] argc Количество параметров командной строки
 *  @param [in] argv Параметры командной строки
 *  @return 0 - успех, 1 - ошибка в параметрах, 2 - прочие ошибки
 */
int main(int argc, const char** argv)
{
    try {
        Interface iface;
        if (!iface.Parser(argc, argv)) {
            std::cout << iface.getDescription();
            return 0;
        }
        Params params = iface.getParams();
        Logger log(params.logFile);
        try {
            AuthBase base(params.baseFile);
            Server server(params.port, base, log);
            server.run();
        } catch (ProgramError& e) {
            // критическая ошибка запуска - пишем в журнал и завершаемся
            log.write(true, e.what());
            throw;
        }
    } catch (po::error& e) {
        std::cerr << "error: " << e.what() << "\n";
        std::cerr << "Use -h for help\n";
        return 1;
    } catch (std::exception& e) {
        std::cerr << "error: " << e.what() << "\n";
        return 2;
    }
    return 0;
}
