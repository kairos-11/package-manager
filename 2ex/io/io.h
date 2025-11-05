//
// Created by kairos on 10/2/25.
//

#ifndef INC_2_IO_H
#define INC_2_IO_H

#include <iostream>
#include <limits>


/**
 * @brief Функция чтения строки из входного потока
 * @param is Ссылка на входной поток
 * @return Возвращает строку std::string
 */
std::string readLine(std::istream& is);

/**
 * @brief Функия, обрабатывающая ошибки возникающие при вводе.
 * @param is Ссылка на входной поток
 */
void process_error(std::istream& is);


/**
 * @brief Шаблонная функция чтения значения из потока с обработкой ошибок
 * @tparam amogus Тип значения для чтения
 * @param is Ссылка на входной поток для чтения
 * @return Возвращает прочитанное значение типа amogus
 */
template <typename amogus>
amogus readVal(std::istream& is) {
    amogus res;
    is >> res;

    while (!is.good()) {
        process_error(is);
        is >> res;
    }
    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // ← is, не cin!
    return res;
}

/**
 * @brief Функция чтения целого числа из потока с обработкой ошибок
 * @param is Ссылка на входной поток для чтения
 * @return Вовзвращает прочитанное целое число типа int
 */
inline int readInt(std::istream &is) { return readVal<int>(is); }
/**
 * @brief Функция чтения числа с плавающей запятой из потока с обработкой ошибок
 * @param is Ссылка на входной поток для чтения
 * @return Возвращает прочитанное целое число типа int
 */
inline double readDouble(std::istream &is) { return readVal<double>(is); }


#endif //INC_2_IO_H