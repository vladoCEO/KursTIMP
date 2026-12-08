/**
 * @file calculator.h
 * @author Урусов В.Э.
 * @version 1.0
 * @date 07.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Вычисление произведения значений вектора
 */
#pragma once
#include <cstddef>
#include <cstdint>

/** @brief Вычислитель
 *  @details Выполняет операцию над вектором значений типа int32_t
 */
class Calculator {
public:
    /** @brief Произведение значений вектора
     *  @details При переполнении вверх возвращается 2^31-1,
     *  при переполнении вниз -2^31. Произведение пустого вектора равно 1.
     *  @param [in] data Указатель на значения вектора
     *  @param [in] n Количество значений
     *  @return Произведение значений вектора
     */
    static int32_t product(const int32_t* data, size_t n);
};
