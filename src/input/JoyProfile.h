#pragma once
#include "core/SelfListItem.h"
#include "input/InputManager.h"

// Профиль устройства ввода: раскладка для джойстика с заданными именем и числом осей/кнопок/POV/слайдеров.
// Три встроенных профиля плюс секции kmjin.ini; узлы живут в списке gJoyProfileHead, создаёт и уничтожает их
// только ReadAll, читает Find
class JoyProfile : public SelfListItem {
public:
    // 0x5300C0
    JoyProfile();

    // 0x530150 - пересобрать список профилей
    static void ReadAll();
    // 0x530BF0 - профиль для устройства: точное совпадение имени, осей, POV и слайдеров (возврат 1), иначе первый
    // профиль без кнопок, POV и слайдеров с одной осью (numAxes == 1) или с двумя (возврат 2). Не нашёлся или
    // numAxes == 0 - возврат 0, *out не трогается
    static int32 Find(const char* name, int32 numAxes, int32 numButtons, int32 numPovs, int32 numSliders, JoyProfile** out);

    const InputDeviceRecord& GetRecord() const {
        return mRecord;
    }

private:
    int32 mType {};       // "type" из kmjin.ini, читателей нет
    int32 mNumAxes {};    // "nums" [0]
    int32 mNumButtons {}; // "nums" [1]
    int32 mNumPovs {};    // "nums" [2]
    int32 mNumSliders {}; // "nums" [3]
    InputDeviceRecord mRecord;
};
