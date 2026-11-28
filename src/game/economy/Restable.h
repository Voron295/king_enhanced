#pragma once
#include "core/common.h"
#include "game/scheme/SchemeValue.h"

#include <stddef.h>
#include <vector>

// RESTABLE.SCH - прайс апгрейдов/ремонта СТО.
//
// Файл - список систем; каждая система = (<ключ> (<имя-варианта> <цена>) ...),
// легенда в самом файле: `;  id  (description common_price)`. Ключи - символы
// PR_FORCED_ENGINE / PR_ABS / PR_TIRES / ...; у PR_TIRES (индекс 9) вариантов
// три, у остальных по два - отсюда "19 систем, 20 чекбоксов" в меню СТО.
// Цену варианта читает GetRepairPrice (меню СТО), сумму "полного ТО" по 19
// системам - оценка стоимости тягача.

// Вариант апгрейда одной системы.
class RestableVariant {
public:
    // Цена + глубокая копия имени.
    RestableVariant(const std::vector<char>& name, double price)
        : mPrice(price), mName(name) {
    }

    double mPrice;
    std::vector<char> mName;
};

// Одна система прайса. mKey - handle ключа как он лежит в конфиге (car записи).
// Меню адресуют систему индексом в таблице (порядок строк restable.sch), но
// разборщик записи `service` переводит ключ PR_* каждого предложения узла в
// индекс через SchemeValue::KeyEquals (сравнение имён символов без учёта регистра).
class RestableSystem {
public:
    RestableSystem() {
    }

    // Handle копируется по refcount-протоколу (copy-ctor SchemeValue), вектор
    // вариантов - глубокой копией.
    RestableSystem(const RestableSystem& other)
        : mKey(other.mKey), mVariants(other.mVariants) {
    }

    // Присваивание в живом коде не используется (таблица только очищается и
    // дополняется).
    RestableSystem& operator=(const RestableSystem&) = delete;

    SchemeValue mKey;
    std::vector<RestableVariant> mVariants;
};

inline std::vector<RestableSystem> gRestable; // 0x68CC28

// Число систем техники: столько записей обязан дать restable.sch и столько
// элементов держит VehicleOrders::mCoeffs
inline constexpr size_t kVehicleSystemCount = 19;

// 0x40D020 - прочитать restable.sch каталога уровня.
void LoadRestable();
