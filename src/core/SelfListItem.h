#pragma once
#include "core/ListItem.h"
#include "core/common.h"

// Класса-контейнера нет: "список" - указатель-голова, передаваемый по адресу

// Элемент, который сам вписывает себя в список в конструкторе и расцепляется в деструкторе,
// vtable 0x65089C. Пользователи - VehicleBase (-> Vehicle -> Car_V), MovingBox/MovingBoxBase,
// CarVFailureTimer
class SelfListItem : public ListItem {
public:
    // Пустая инициализация - для наследников, которых линкует в список сам вызыватель
    SelfListItem() = default;

    // Вся ветка предметов и машин разрушается цепочкой настоящих виртуальных деструкторов
    virtual ~SelfListItem();

    // 0x592BE0 - вписать звено в список *head: расцепить свои связки, при непустом списке уйти
    // в PutOnTail/PutOnHead (голову двигает только head-вариант), при пустом - стать головой.
    // Адрес головы запоминается в mHeadPtr
    SelfListItem(ListItem** head, int onTail);

    // 0x592CC0 - вставить звено в голову списка *head: Unlink(), перелинковка, *head = звено,
    // mHeadPtr = head. Без списка - no-op
    void LinkBefore(ListItem** head);

    // 0x592B90 - Reset(), затем LinkBefore(head)
    explicit SelfListItem(ListItem** head);
};
