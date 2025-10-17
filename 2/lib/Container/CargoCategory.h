//
// Created by kairos on 10/2/25.
//

#ifndef INC_2_CARGOCATEGORY_H
#define INC_2_CARGOCATEGORY_H

/**
 * @brief enum Класс для хранения категории груза.
 */
enum class CargoCategory {
    Empty,          ///< Пустой
    Pieces,         ///< Штучный
    Bulk,           ///< Насыпной
    Liquids,        ///< Жидкости
    Gases,          ///< Газы
    Hazardous       ///< Опасный
};


#endif //INC_2_CARGOCATEGORY_H