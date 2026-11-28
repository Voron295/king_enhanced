#pragma once

class Mask;

// Иконки карты HUD. Грузит TheGame при входе в игру (определения - TheGame.cpp).

// 0x6F2F2C - 144 слота "свой грузовик": 24 сектора направления по 15 градусов x
// 6 фаз мигания, индекс dir * 6 + phase
extern Mask* gTruckIconMasks[144];

extern Mask* I_tr_myc_msk;  // 0x6F3350 - своя фирма
extern Mask* I_tr_opp_msk;  // 0x6F2E14 - соперник
extern Mask* I_city_msk[4]; // 0x6F2E04 - город, 4 фазы мигания
extern Mask* I_fuel_msk[4]; // 0x6F3278 - заправка
extern Mask* I_gazhold_msk; // 0x6F33A0
extern Mask* I_debris_msk;  // 0x6F2C70 - препятствие
extern Mask* I_repair_msk;  // 0x6F339C - СТО
extern Mask* I_tank_msk;    // 0x6F2D28
extern Mask* I_race_msk;    // 0x6F2D34 - финиш заезда
extern Mask* I_box_msk;     // 0x6F3398
extern Mask* I_trailer_msk; // 0x6F3288
extern Mask* I_park_msk;    // 0x6F33C8 - парковка

// 0x6F2E58 - иконки игрока [8], индекс - PlayerData::mSlotIndex
inline Mask* I_icon[8] = {};
