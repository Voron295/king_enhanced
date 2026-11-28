# Неисправленные ошибки оригинала

Ошибки игры, которые сохранены в коде как есть: исправление может изменить поведение, формат сохранений или записей заездов либо требует отдельного разбора. В коде у каждого места стоит короткое предупреждение. Исправленная ошибка удаляется из списка вместе с предупреждением.

Часть записей безвредна в обычной игре (условие недостижимо, лишняя работа) - это отмечено в последствии.

## Машины

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/vehicle/PassCar.cpp` | PassCar::AttachToContainer | на последней ветке a1 разыменовывается без проверки (базовое тело nullptr обрабатывает) | падение при привязке без контейнера |
| `game/vehicle/PassCar.cpp` | PassCar::Process | машина камеры gViewerInstance->mAttachedVehicle разыменовывается без проверки | падение без привязанной машины |
| `game/vehicle/Pursuit.cpp` | FireBullet (hotHit) | Условие local.y > fabs(local.y) всегда ложно | Ветка поджога с шансом 0.2 мертва, поджог решает только шанс 0.03 |
| `game/vehicle/Tractor.cpp` | ApplySaddleAxleLoad | mCarData тягача и полуприцепа разыменовываются без проверки | падение у машины без физики |
| `game/vehicle/Tractor.cpp` | Tractor::CoupleSemiTrailer | asin(front.z) без клампа аргумента | NaN тангажа при \ |
| `game/vehicle/Tractor.cpp` | Tractor::GetCargoPickLoadCur | без прицепа слоты 34..37 возвращают 0.0f, у базы фолбэки слотов 34/35 - -1.0f | несогласованное значение "нет груза" у тягача и у базы |
| `game/vehicle/Tractor.cpp` | Tractor::MirrorCabInputToTrailer | mCarData тягача и полуприцепа разыменовываются без проверки | падение у полуприцепа без физики |
| `game/vehicle/Tractor.cpp` | Tractor::PlaceAtPose | в ветке ошибки CreateNode зовётся у задачи тягача, хотя комната бралась у полуприцепа | перевешивается не та машина |
| `game/vehicle/Tractor.cpp` | Tractor::PlaceTrailerOnSaddle | деление оси доворота на её длину без проверки на ноль | NaN позы полуприцепа при совпадающих направлениях |
| `game/vehicle/Tractor.cpp` | Tractor::RunCoupledTrailerPhysics | при полном кольце внешних сил AddExtForce/AddExtTorque возвращают 0, и он берётся как индекс | силы сцепки перезаписывают слот 0 чужой силы; часть делений не защищена от нуля |
| `game/vehicle/Tractor.h` | Tractor::SetViewerAttached | Car_V полуприцепа не проверяется на null | Возможное обращение по nullptr у прицепа без Car_V |
| `game/vehicle/Vehicle.cpp` | TriggerMine | Анимация взрыва запускается и для уже сработавшей мины | новая задача взрыва каждый кадр, пока колесо стоит на мине |
| `game/vehicle/Vehicle.cpp` | Vehicle::ApplyLoad | Число точек Corner_Mark_W не ограничивается размером mObstacleRayCorners[4] | больше 4 точек в техданных - запись за массив |
| `game/vehicle/Vehicle.cpp` | Vehicle::InitFromTechData | Доборный колёсный слот берёт mSuspTravelMax[mNumWheels - 1] без проверки mNumWheels | техника без колёс - чтение за началом массива |
| `game/vehicle/Vehicle.cpp` | Vehicle::InitFromTechData (P16) | Поиск свободного слота класса машины всегда проверяет слот 0 | выбранный слот всегда 0 либо запись пропускается; остальные слоты не используются |
| `game/vehicle/Vehicle.cpp` | Vehicle::LimitMotionState | Угловая скорость между 30 и 1e5 не ограничивается | машина может раскручиваться до огромной угловой скорости без сброса |
| `game/vehicle/Vehicle.cpp` | Vehicle::MakeVehIn | Бит kFlagWheelVaporStrong снимается в том же кадре, где ставится | сильный пар из-под колёс в сетевом снимке не передаётся никогда |
| `game/vehicle/Vehicle.cpp` | Vehicle::OnShapeZone | Индекс луж mPuddleCount не ограничен | больше 4 луж подряд - запись за массивы |
| `game/vehicle/Vehicle.cpp` | Vehicle::RecordFrameHistory | mCarData разыменовывается без проверки на null | машина без Car_V - падение |
| `game/vehicle/Vehicle.cpp` | Vehicle::RestoreWearStep | Потолок колёсного цикла - две записи вместо числа колёс | на ступень откатываются только две первые колёсные записи независимо от числа колёс |
| `game/vehicle/Vehicle.cpp` | Vehicle::SetCarClassSlot | Ресурс старого слота класса машины выгружается без проверки на null | падение при пустом слоте |
| `game/vehicle/Vehicle.cpp` | Vehicle::SetIW | Car_V получает момент импульса mAngularMomentum вместо угловой скорости | угловая скорость физики Car_V задаётся величиной другой размерности |
| `game/vehicle/Vehicle.cpp` | Vehicle::SetV | В диагностическую строку вместо пустой строки подставляется адрес gPoolFreeLists | в лог печатается содержимое памяти пула (мусор, возможный выход за буфер 0x190) |
| `game/vehicle/Vehicle.cpp` | Vehicle::UpdateSupportPoint | Затравки min/max габарита - нули вместо +-бесконечности | начало координат кузова всегда попадает в габарит, опорная точка смещается |
| `game/vehicle/Vehicle.cpp` | Vehicle::UpdateVehinStateByNeighbour | Квадрат дистанции до соседа считается как 2x^2 + y^2 без z | порог детализации по соседу неверен вдоль X и не учитывает высоту |
| `game/vehicle/Vehicle.cpp` | семейство износа (RestoreWear*/GetWear*) | mCarData и mWearRecords разыменовываются без проверки | машина без Car_V или без таблицы зон - падение |
| `game/vehicle/Vehicle.h` | Vehicle::InitFromTechData | Имя mBlockA->mName копируется в запись 33 байта без проверки длины | Длинное имя блока переполняет запись mHistoryRoomNames[0] и портит соседние |
| `game/vehicle/VehicleCargoState.h` | Vehicle::ApplyCargoTransfer -> TransferLoad | TransferLoad вызывается с указателями на собственные поля груза | Вычитание перенесённого в хвосте обнуляет mLoadedVolume/mLoadedMass сразу после записи |
| `game/vehicle/VehicleFrame.cpp` | Vehicle::UpdateDamageLevel | при изменении уровней повреждения SendDamageState вызывается дважды | дублирующийся сетевой пакет 11 за кадр |
| `game/vehicle/VehicleGuilt.cpp` | AccrueGuilt (ветка "виновник - предмет") | Car_V::mGuiltTimestamp не обновляется, в отличие от веток "виновник - машина" | вина за предметы остывает по старой отметке времени (может обнулиться раньше трёх минут) |
| `game/vehicle/VehicleGuilt.cpp` | IsPoliceWitnessNear | голова списка соседей берётся у gViewerInstance->mAttachedVehicle без проверки | падение, если к камере не привязана машина |
| `game/vehicle/VehicleGuilt.cpp` | UpdateGuilt | veh->mCarData не проверяется на null | падение на машине без Car_V |
| `game/vehicle/VehicleGuilt.cpp` | VehicleUpdateGuiltAndPosition | gViewerInstance разыменовывается без проверки | падение, если Viewer ещё не создан |
| `game/vehicle/VehicleGuilt.cpp` | навигатор | acos от скалярного произведения единичных векторов без клампа в [-1, 1]; при NaN второй цикл развёртки угла `while (!(angle + kPi >= mNavAngle))` не завершается | зависание игры, если произведение на ULP выйдет за 1.0 |
| `game/vehicle/VehicleList.cpp` | VehiclePreDestructUnregister | У машины игрока запись состояния не пересобирается, правятся только три поля | В VR-реестр уходят позиция и комната от прошлой записи, а не текущие |
| `game/vehicle/VehicleNodes.cpp` | BlockSpaceGetTheMatrix | при space == nullptr печатается предупреждение и указатель разыменовывается дальше | падение вместо диагностики |
| `game/vehicle/VehicleNodes.cpp` | GetBlockSpaceMatrix | для блока не типа 6 out не трогается, space на null не проверяется | неинициализированная матрица у вызывающего; разыменование нуля при пустом space |
| `game/vehicle/VehicleNodes.cpp` | InitVehicleNodes | имя "%sHLRSpaceL" собирается и сразу затирается следующим sprintf в тот же буфер | скопированный блок: вероятно, задумывалось другое имя (зеркальные отражения света) |
| `game/vehicle/VehicleNodes.cpp` | ShutdownGameSessionVehicles | gCabChan разыменовывается без проверки | падение, если кабина не создана |
| `game/vehicle/VehicleRender.cpp` | SetHeadlightLamps | При lamp == nullptr и непустой lamp1 запись идёт по нулевому указателю | Краш |
| `game/vehicle/VehicleRender.cpp` | Vehicle::DrawShadowAndLightFlares | Контакт опоры i пишется в слот i, а передаётся только число опор | При дырявой маске в счёт попадают пустые слоты |
| `game/vehicle/VehicleRender.cpp` | Vehicle::Render | У полуприцепа без Car_V иконка не сбрасывается | Остаётся прежняя иконка |
| `game/vehicle/VehicleRender.cpp` | Vehicle::UpdateLampKeys | Левый стоп-сигнал выставляется дважды (по зонам 7 и 6), правый по зоне 6 | Первый вызов теряется, левый стоп зависит от износа правой зоны |
| `game/vehicle/VehicleSpawn.cpp` | SpawnSemiTrailerRecord | Полуприцеп возвращает 0 даже при успешном создании (тягач - 1) | Реестр считает запись необработанной |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::ApplyCollisionDamage | почти лобовой удар (abs(x) >= y*1.75) выходит без пересчёта mValue записи 1 | дискретная ступень записи 1 расходится с её долей |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::CalcTippingPoseMatrix | центроид базы колёс и средний вес делятся на 4 независимо от числа колёс | у машин не с 4 колёсами неверный центр укладки кузова |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::CarVBase | полуприцепам добавляется колесо без клампа числа колёс; варнинг срабатывает уже на валидном 8 | при 8 колёсах у полуприцепа счётчик становится 9 - выход за массивы [8] |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::CarVBase | проверка знаков колёсной базы шестиколёсника только пишет "prepare for made_fsm6 error." и не прерывает конструирование | машина с битыми техданными создаётся с неверной геометрией |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::CarVBase | центроид точек контакта делится на 4 при mWheelsCount слагаемых | у машин не с 4 колёсами центроид контакта смещён |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::CarVBase | число передач из техданных копируется включительно и без верхнего клампа, счётчик усекается до 16 бит | при mGearsCount >= 14 - выход за m_aGearsData[14] |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::ClutchCapRatio | деления не защищены от нуля и NaN | NaN/inf в коэффициенте сцепления |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::DriveForceAtGearArg | аргумент gear не используется, считается сила для текущей передачи | вызыватель получает силу не той передачи, которую запросил |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::EngineDragTorqueRatio | -(B/(A-B)) без проверки A == B | inf/NaN в цепочке момента |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::IntegrateStep | mBodyRotPivot.z зануляется безусловно | точка поворота кузова всегда в плоскости z = 0 локальной системы (возможно, не задумано) |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::IsWheelPairCoplanar | пороги компланарности рёбер 1-3 берутся из mAngScale.x/y/z (та же память, что techScaleVectorI), а не из отдельных порогов | порог проверки опоры зависит от масштаба угловой скорости машины |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::RepairDecayRecord | кламп записей 3..10 в ветке повреждения проверяет mValue == mSource - 2 уже после mValue = mSource | кламп не срабатывает никогда |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::RepairDecayStep | нет проверки 0 <= index < 27 и mSource != 0 | выход за mMaterialDecayTable, деление на ноль |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::ResetNearStopMotion | проекция считается после зануления mPlanarVelocity | proj всегда 0, зависящая от него часть сброса не работает |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::ResolveRolloverPenetration | при промахе на первой итерации lastSegEnd не заполняется, в mPrevMatrix.pos уходит нулевой вектор | на один кадр прошлая позиция машины - начало координат |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::SolverIterationStep | acos(cosN[i]) без клампа к [-1, 1] | при cosN чуть за пределами из-за округления - NaN в sinN и силах подвески |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::StepDamageLevel | в одной из веток доля нормируется на нижнюю границу, а не на mSource | возможно неверная доля повреждения (асимметрия оригинала) |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::StepDamageLevel / SetDamageLevel / ApplyCollisionDamage | деление на mSource без проверки на 0 | inf/NaN в доле повреждения при нулевом mSource в записи |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::TriggerRandomFailure | KingRand() % mWheelsCount без проверки на 0 | деление на ноль у машины без колёс |
| `game/vehicle/carv/CarVBase.cpp` | CarVBase::form_position1 | acos(mMovingZVector.z) без клампа в ветке демпфера ориентации | NaN в rY при abs(z) > 1 (ветка сейчас не вызывается: skipOrientDamper всегда 1) |
| `game/vehicle/carv/CarVBase.h` | CarVBase | -(B/(A-B)) без проверки A == B | NaN/inf в отношении сопротивления к моменту |
| `game/vehicle/carv/CarVBase.h` | CarVBase | аргумент gear игнорируется, берётся mGearIndex | драйв-сила считается для текущей передачи вместо запрошенной |
| `game/vehicle/carv/CarVBase.h` | CarVBase | проекция читает уже занулённый mPlanarVelocity | результат проекции всегда 0 |
| `game/vehicle/carv/CarVBase.h` | CarVBase::DistributeWheelForces | две ветки читают неинициализированные локали (CVector::Scale) | мусор в силах тяги колёс на этих ветках |
| `game/vehicle/carv/CarVBase.h` | CarVBase::IntegrateStep | z точки поворота кузова зануляется безусловно | поворот кузова считается вокруг точки на нулевой высоте |
| `game/vehicle/carv/CarVBase.h` | CarVBase::IsWheelPairCoplanar | дистанционная проверка ребра 0 берёт нормаль колеса b, а не a, как у рёбер 1-3; пороги рёбер 1-3 берутся из mAngScale | компланарность ребра (0,2) и остальных рёбер оценивается непоследовательно |
| `game/vehicle/carv/CarVBase.h` | CarVBase::SetDamageLevel | mFraction = val/mSource без проверки на 0 | inf/NaN в mFraction |
| `game/vehicle/carv/CarVBase.h` | CarVBase::StepDamageLevel | деление на mSource без проверки на 0; ветка "вниз" нормируется на нижнюю границу вместо mSource | inf/NaN в mFraction; неверная доля износа при отрицательном значении |
| `game/vehicle/carv/CarVBase.h` | CarVBase::TriggerRandomFailure | case 3 делит на mWheelsCount без проверки на 0 | деление на ноль у машины без колёс |
| `game/vehicle/carv/CarVCabState.h` | CarVCabState::AddExtTorque | при переполнении возвращает 0, а RunCoupledTrailerPhysics использует возврат как индекс слота | при полном кольце моментов затирается слот 0 |
| `game/vehicle/carv/CarVFailureTimer.cpp` | GaussianRandom | при rand() == 0 log(0) = -inf, nextTime = +inf | таймер отказа больше никогда не срабатывает (вероятность 1/32768) |
| `game/vehicle/copter/CopterSpawn.cpp` | AddHelicopter | strncpy(0x1F), последний байт буферов имён не пишется | Имя от 31 символа без завершающего нуля |
| `game/vehicle/copter/CopterSpawn.cpp` | AddHelicopter | Результат GetById не проверяется на ноль | Обращение по nullptr |
| `game/vehicle/copter/CopterSpawn.cpp` | InitHelicopters | Сообщение об отсутствии звуков формируется и никуда не выводится | Диагностика теряется |
| `game/vehicle/copter/VehicleCopterCollision.cpp` | VehicleCopterData::CollisionProtection | Аргумент acos не клампится в [-1, 1] | При модуле аргумента больше 1 получается NaN, вертолёт уходит в удержание объезда |
| `game/vehicle/copter/VehicleCopterData.cpp` | VehicleCopterData::CheckTargetVisible | Невидимая цель в пределах порога тоже сбрасывает таймер | Состояния 1 и 2 достижимы только при скачке времени |
| `game/vehicle/copter/VehicleCopterData.cpp` | VehicleCopterData::GetCrossPlaneCircle | Аргумент asin без клампа | При \ |
| `game/vehicle/copter/VehicleCopterData.cpp` | VehicleCopterData::Init0 | Если фолбэк-поиск не нашёл дорогу, после WriteLogError берётся gRoads[-1] | Чтение за границей массива (если лог не завершает игру) |
| `game/vehicle/copter/VehicleCopterData.cpp` | VehicleCopterData::UpdatePose | Аргумент asin без клампа | При \ |
| `game/vehicle/tech/TechDataLoader.cpp` | IniGetFloatArray / IniGetIntArray / IniGetFloatArrayWithDefaults | Локальный буфер дефолтов на 1000 элементов, count не проверяется | count > 1000 - запись за границу стекового буфера |
| `game/vehicle/tech/TechDataLoader.cpp` | IniReadIntArray | Пустое значение int-ключа не считается выключенным, в отличие от float-варианта | Пустой ключ даёт разбор пустой строки вместо дефолта |
| `game/vehicle/tech/TechDataLoader.cpp` | LoadTchFileTechData | Запись в gTechDataAdd без проверки индекса | Недостижимо: сообщение о переполнении на 35-й записи фатально |
| `game/vehicle/tech/TechDataLoader.cpp` | ReadTch | fclose зовётся и при отсутствии файла (с NULL) | Недостижимо, пока TechErrLog не возвращается |
| `game/vehicle/tech/TechDataLoader.cpp` | ReadTch | mGearsCount обновляется только пока равен 1 | При всех 13 заданных передаточных число передач остаётся 1 |
| `game/vehicle/tech/TechDataLoader.cpp` | ReadTch | mLoadedTopSpeedGear не инициализируется перед передачей как gearIo | Расход топлива зависит от остатка в записи от кэша |
| `game/vehicle/tech/TechDataLoader.cpp` | ReadTch | Первое чтение "tank" и чтение "fuelTimeEndurance" перезаписываются ниже | Ключ fuelTimeEndurance из .tch не действует |
| `game/vehicle/tech/TechDataLoader.cpp` | ReadTch | При отсутствии "prefix" TechErrLog зовётся безусловно, даже если "car_node" задан | Запись без "prefix" фатальна, запасной ключ car_node не работает |
| `game/vehicle/tech/TechDataLoader.cpp` | ReadTch | Сообщение "is not the tech file" форматируется, но TechErrLog не вызывается | Проверка секции [WHAT] мертва, файл без неё принимается |
| `game/vehicle/tech/TechDataLoader.cpp` | ReadTch | Условие цикла перечисления `<=` вместо `<` | При 80 записях лишняя 81-я проверка уходит в фатальный TechErrLog |
| `game/vehicle/tech/TechDataLoader.cpp` | ReadTechAddCache | fread из файла кэша до проверки FILE* на null | При отсутствии кэша - падение; сейчас не срабатывает, вызыватель зовёт только после успешного ReadTechCache |
| `game/vehicle/tech/TechDataLoader.cpp` | TechDataCopySectionNames | strcpy читает имя файла записи i + 1 | На последней итерации - чтение за концом заполненной части gTechData (при полной таблице - за границей массива); результат не используется |
| `game/vehicle/tech/TechDataLoader.cpp` | чтение кэша vehicle.tech | Ранние выходы не закрывают файл кэша | Утечка дескриптора файла |
| `game/vehicle/tech/TechDataLoader.h` | ReadTch (FuelConsumptionUnderLoad) | mLoadedTopSpeedGear не инициализируется перед вызовом | Расход топлива под нагрузкой зависит от прежнего содержимого записи |
| `game/vehicle/wear/VehicleRepair.cpp` | Vehicle::RestoreAllWearBody | mCarData не проверяется на null перед RepairDecayRecord | Падение у машины без Car_V (полуприцеп-гость, вертолёт) |
| `game/vehicle/wear/VehicleRepair.cpp` | Vehicle::RestoreAllWearBody | Цикл ремонта колёс до зон кузова ограничен `k < 2` | Колёса начиная с третьего чинятся только после записей 0, 3, 2 - бюджет может кончиться раньше |

## AI и мир участников

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/ai/AiSchemeLoad.cpp` | ParseVrIdentityEntry | Тег поля имени в names.sch не проверяется | Не-строка в поле имени читается как SchemeString |
| `game/ai/AiWorldSchemeLoad.cpp` | LoadNodeEventFromScheme | Если узел события не найден, NodeEvent не удаляется | Утечка памяти на каждой такой записи |
| `game/ai/AiWorldStart.cpp` | DumpMainPlayerPos | Без главного игрока координаты читаются из головы пула | Мусор в state-dump |
| `game/ai/AiWorldStart.cpp` | ProvideNoncontradictoryPositions | Стековые массивы на 512 записей без проверки переполнения | То же |
| `game/ai/AiWorldStart.cpp` | ResetAllGameArrays | Объекты Present при сбросе мира не удаляются | Утечка памяти при каждом сбросе мира |
| `game/ai/AiWorldStart.cpp` | SendForSomething | GetVrIdentity не проверяется на null | Обращение по nullptr у записи без личности |
| `game/ai/AiWorldStart.cpp` | updateWorld | gAiActivityCenter без главного игрока не обновляется | Центр активности остаётся от прошлого кадра/сессии |
| `game/ai/AiWorldStart.cpp` | updateWorld | xLoadEntities зовётся дважды за тик при взведённом gByte66C60A | Лишний проход стримера |
| `game/ai/AiWorldStart.cpp` | updateWorld | Гейт kFlagRemoteOwned работает только в сетевой игре | - |
| `game/ai/AiWorldStart.cpp` | updateWorld | Следующая запись пула читается после тела итерации | Удаление текущей записи в ActOnArrival/ActOnSemiArrival - чтение освобождённой памяти |
| `game/ai/EVehicle.cpp` | EVehicle_ComputeAverageLoadPerVolume | Объём кузова полуприцепа не проверяется на ноль | При нулевой грузоподъёмности тягача 0/0 = NaN портит среднее |
| `game/ai/EVehicle.cpp` | LoadEVehiclesFromScheme | Записи реестра не удаляются перед перезагрузкой | Утечка всего реестра на каждой смене уровня |
| `game/ai/EVehicle.cpp` | ParseEVehicleRecord | Тег поля варианта окраски не проверяется | Не-число читается как число |
| `game/ai/EVehicle.cpp` | ParseEVehicleRecord | Тег поля имени узла техники не проверяется | Не-строка читается как строка |
| `game/ai/EVehicle.cpp` | RatioAccepted / EVehicle_ComputeAverageLoadPerVolume | NaN-отношение проходит гейт `< 2000` | NaN попадает в gAverageLoadPerVolume |
| `game/ai/GameplayEvent.cpp` | OnRepair | В мультиплеере стоимость ремонта не списывается | Бесплатный ремонт в сетевой игре |
| `game/ai/Player.cpp` | AI_Player::ProcessVehData | Условие цикла под-блоков "!= 0" вместо ">=" | Бесконечный цикл (зависание) на порченом сохранении |
| `game/ai/Player.cpp` | AccountForGuilt | PVEH не проверяется на null | Краш у записи без тягача |
| `game/ai/Player.cpp` | AccountForGuilt | Выпавшее значение жребия прикрытия выбрасывается, всегда kCoverBlown | Ветка kCoverHolds не исполняется никогда |
| `game/ai/Player.cpp` | AiVrSlotSpawned | Результат GetById не проверяется на null | Обращение по nullptr при неизвестном vrId |
| `game/ai/Player.cpp` | BankruptcyJob::Run | Job хранит сырой указатель на узел записи | Если запись снесли за 8 с, проверка магии читает освобождённую память |
| `game/ai/Player.cpp` | CalculateNewPlace | NaN-разрыв сбрасывает минимум | В mindelta оседает разрыв последней записи пула |
| `game/ai/Player.cpp` | DisplayScreenMessage | message не проверяется на null | strlen(nullptr) - краш |
| `game/ai/Player.cpp` | EndRaceIfNoRacers | Наличие главного игрока не проверяется | Читается mActivity сентинела пула |
| `game/ai/Player.cpp` | FillViolationText | Каждое нарушение затирает предыдущее (strcpy); у NEGLIGENCE нет перевода строки | В тексте только последнее нарушение |
| `game/ai/Player.cpp` | GetCompetitionLeader | Компаратор сортировки - "не равны" вместо "меньше" | Порядок не определён, лидер выбирается неверно |
| `game/ai/Player.cpp` | GetNoncontradictoryPositionLong | Стековые массивы на 512 записей без проверки переполнения | Переполнение стека при > 512 записях рядом |
| `game/ai/Player.cpp` | IsMainPlayerAheadOf | Наличие главного игрока не проверяется | При пустом пуле читается поле сентинела |
| `game/ai/Player.cpp` | MainPlayerShareAbove015 | Наличие главного игрока не проверяется | Читается mRatingShare сентинела пула |
| `game/ai/Player.cpp` | PickRandomReleasePosition | LocalRoadParameters создаётся один раз до цикла | У близкой точки флаги остаются от прошлой итерации |
| `game/ai/Player.cpp` | PickRandomRoadPosition | Модуль жребия - длина сети в см, на ноль не проверяется | При сети короче сантиметра - деление на ноль |
| `game/ai/Player.cpp` | ReUncontradict | Стековые массивы на 512 записей без проверки переполнения | То же |
| `game/ai/Player.cpp` | RecalculateCompetitionPlace | При удачном зонде продвижение не восстанавливается | Продвижение игрока остаётся посчитанным от зонда |
| `game/ai/Player.cpp` | RefreshPlayerFlags | PVEH главного игрока разыменовывается без проверки на null | Краш у записи без тягача |
| `game/ai/Player.cpp` | ReleaseRaceRecord | У дилера печатается ассерт и запись не трогается | Счётчики и флаги дилера не снимаются |
| `game/ai/Player.cpp` | RollNextCompetition | При сложности <= 2/3.1 делитель (n - 2) нулевой или отрицательный | Деление на ноль или огромный беззнаковый делитель |
| `game/ai/Player.cpp` | TraceToArbitraryDest | Индекс узла кладётся в pos.mRoadId, а читается как nodeId; остальная часть pos - мусор | Перепутанные поля позиции |
| `game/ai/Player.cpp` | TraceToArbitraryDest | Флаги стартового узла берутся один раз, а pos в цикле затирается | Со второго прохода флаги не соответствуют позиции |
| `game/ai/Player.cpp` | TraceToOrderNumber | orderNo - слот заказа 0..8, а не индекс точки города | У города с < 9 точками маршрут пуст, хотя mActivity = 3 |
| `game/ai/Player.cpp` | TraceToOwnOrderTown | gTowns[mDestTownId] без проверки границ; mUnloadNodeId может быть -1 | Маршрут к позиции с mRoadId и mNodeId == -1 |
| `game/ai/Player.cpp` | UnregisterPlayerCounters | Счётчик спавнов техники растёт, а не убывает | Счётчик mSpawnCount только увеличивается |
| `game/ai/Player.cpp` | checkRaceTimeLimit | Гейт пересчёта - только бит 0x4000, у GetPlayerData - 0x4000 без 0x100 | Для записи с kFlagRemoteOwned тела расходятся |
| `game/ai/Player.cpp` | createPlayersRaces | Буфер имени узла 32 байта без проверки границы | Переполнение при многозначном номере этапа/слота |
| `game/ai/Player.cpp` | createPlayersRegular | Результат SearchForNodeId("node_store_0000") не проверяется | В PositionId уходит -1 |
| `game/ai/Player.cpp` | createPlayersRegular | Роды 8 и 9 пропускаются, хотя их квота проверяется | Квота остаётся невыбранной |
| `game/ai/Player.cpp` | createPlayersRegular | Цикл трассировки к node_store_0000 без счётчика попыток | Зависание загрузки, если маршрут не строится |
| `game/ai/Player.cpp` | orderVehicle | Деньги списываются до жребия, отката нет | У дилера типа 6 игрок в 30% случаев платит и ничего не получает |
| `game/ai/Player.cpp` | provideCompetitionRegular | При step < 3.0 делитель жребия равен нулю | Деление на ноль, падение процесса |
| `game/ai/Player.cpp` | provideCompetitionRegular | Размер реестра берётся до зачисления кандидата | Новый участник получает сдвиг по старому размеру |
| `game/ai/Player.cpp` | provideRacesRegular | NaN ETA проходит мимо клипа | Усечение в int даёт 0x80000000 минут |
| `game/ai/Player.cpp` | provideRacesRegular | SearchForNodeId по тому же имени зовётся второй раз | Ассерт "Node not found" печатается дважды |
| `game/ai/Player.cpp` | provideRacesRegular | При наборе кворума gRaceCountdownSeconds не обновляется до continue | Длительность отсчёта остаётся от предыдущей гонки |
| `game/ai/Player.cpp` | queryVehicleOffer | Нет точки с kFlagShop - разыменовывается end-итератор | Чтение за концом вектора |
| `game/ai/Player.cpp` | xLoadEntities | В ветке "по позиции на дороге" из relPos[1] не вычитается mCabPos | Вклад второй точки в вес близости всегда нулевой |
| `game/ai/Player.h` | GetPlayerData | Снимок перезаписывает mRaceElapsedTime и сортирует mLicenceExpiries | Повторные вызовы в кадре не идемпотентны |
| `game/ai/Player.h` | GetPlayerPos | Хендл не проверяется | end() разыменовывается |
| `game/ai/Player.h` | PickSpawnCandidate | Пустая очередь спавна не проверяется | Деление на ноль |
| `game/ai/PlayerData.h` | GetPlayerData (PlayerData::mTrailerColorId) | Без SVEH поле не пишется, дефолта нет (у mTractorColorId есть) | В снимке остаётся мусор со стека вызывателя |
| `game/ai/Present.cpp` | SpawnPresentTrashModule | strncpy(0x1F) без инициализации хвоста буферов имён TrashVrRecord | Имя от 31 символа без завершающего нуля, в запись уходит мусор |
| `game/ai/PresentLife.cpp` | DestroyPresentSilently | Из реестра удаляется только узел, сам Present (с VehicleOrders/TownOrder) не освобождается | Утечка памяти на каждом снятом презенте |
| `game/ai/RacePlayerEvents.cpp` | RacePlayerEventHandler | После лога "can not find saved params" запись реестра разыменовывается без проверки | Обращение по nullptr, если LogError не завершает игру |
| `game/ai/TrashBoxRecord.cpp` | ParseTrashBoxRecord | Тег поля варианта окраски не проверяется | Не-число читается как число |
| `game/ai/TrashBoxRecord.cpp` | ParseTrashBoxRecord | Тег поля имени узла не проверяется | Не-строка читается как строка |

## Эффекты

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/effects/AEffects.cpp` | AEffectsShutdown | Указатели задач зануляются без разрушения объектов, gThatSortNodeAlias не зануляется | висячий указатель gThatSortNodeAlias после выгрузки уровня |
| `game/effects/AEffects.cpp` | EmitTreeShadowBlock | Блок тени, отвергнутый BlockShadow::Init (нет родителя или материала), не освобождается | утечка памяти |
| `game/effects/EffectMaterials.cpp` | InitEffectShadowMaterials | После логирования ошибки оба материала тени разыменовываются безусловно | нет "effect_Shadow" или "shadtree0" - разыменование NULL, падение |
| `game/effects/EffectMaterials.cpp` | InitMsmokeMaterials и др. наполнители | Ёмкость таблицы материалов (25) не проверяется, цикл идёт до первого ненайденного имени | 25+ подряд идущих материалов в .res пишут за границу таблицы (соседние глобалы) |
| `game/effects/EffectMaterials.cpp` | InitNoiseMaterial | После ветки ошибки (только лог) материал разыменовывается безусловно | ненайденный материал огней тягача - разыменование NULL, падение |
| `game/effects/TaskMotion.cpp` | TaskMotion::Process | При NaN в mElapsed/mLifeTime задача никогда не снимается | бессмертная задача анимации |
| `game/effects/WeldingSparkles.cpp` | EmitSparks (SparksPacket) | Байты выравнивания сетевого пакета искр не инициализируются | в сеть уходит мусор стека (утечка содержимого памяти, недетерминированные пакеты) |
| `game/effects/blasts/TaskBlowProcessTank.cpp` | TaskBlowProcessTank::Process | Скорость очагов огня берётся в осях цистерны без поворота в мировые оси | дым пожара цистерны летит в направлении, не зависящем от поворота машины |
| `game/effects/drops/DropEmitter.cpp` | DropEmitter::Update | Нулевой период спавна не проверяется | бесконечный цикл (в текущих данных периоды ненулевые) |
| `game/effects/drops/DropEmitter.cpp` | DropEmitter::Update | При исчерпанном пуле частиц цикл спавна продолжает прокручивать остаток времени вхолостую | лишняя работа CPU при полном пуле |
| `game/effects/drops/DropEmitter.cpp` | DropEmitter::UpdateColorFromPalette | Каналы ARGB упаковываются без маскирования | при выходе HslToRgb за [0,1] биты одного канала портят соседний |
| `game/effects/drops/DropEmitterSnow.cpp` | DropEmitterSnow::Publish | Каналы цвета упаковываются без маскирования | при выходе тинта за диапазон биты лезут в соседний канал |
| `game/effects/drops/DropEmitterSurface.h` | DropEmitterSurface::Spawn / PrepareFrame | Зона mZoneStatic никогда не наполняется (пустой Refill), а Spawn обращается к ней примерно в 5% случаев | отказ Spawn гасит весь остаток спавна брызг за кадр - брызг меньше, чем задумано |
| `game/effects/drops/DropZoneSea.cpp` | DropZoneSea::Sample | Y точки запроса волны берётся от p.x вместо p.y | высота капли берётся из другой точки волны - капли висят над водой или тонут |
| `game/effects/drops/DropZoneTraceList.cpp` | DropZoneTraceList::Sample | Для формы неизвестного типа функция возвращает 1, не заполнив выходные векторы | эмиттер берёт неинициализированные позицию и нормаль |
| `game/effects/drops/DropZoneTraceList.cpp` | DropZoneTraceList::Sample | Индекс треугольника веера граней берётся из 1..count-3 | на последнем треугольнике веера капли не появляются |
| `game/effects/glow/GlowNode.cpp` | DynamicGlowResourceCallback | Аккумулятор результата эмиссии OR'ится с единицей | варнинг "Problem with glow in module %s" недостижим, переполнение пула не диагностируется |
| `game/effects/glow/GlowNode.cpp` | GlowNode::PoolAdd / PoolAddEx | Материал свечения не проверяется на null, Render разыменовывает его без проверки | свечение без найденного материала - разыменование NULL при отрисовке |
| `game/effects/glow/GlowNode.cpp` | ResolveGlowMaterial | После сообщения об отсутствии материала указатель разыменовывается | ненайденный материал $$DynamicGlow - разыменование NULL, падение |
| `game/effects/glow/GlowNode.h` | GlowNode::Render | При mKind >= 2 расчёт квада пропускается | рисуется вырожденный квад (наполнители шлют только 0 и 1) |
| `game/effects/glow/TaskLightOnGlass.cpp` | TaskLightOnGlass::Process | Доля i-го спрайта шлейфа считается как (i+1)/count при i от 1 | шлейф смещён: последний спрайт выходит за конец вектора к центру экрана |
| `game/effects/glow/TaskLightOnGlass.cpp` | TaskLightOnGlass::Process | Цикл приведения угла в (-PI, PI] не завершается на NaN | зависание при NaN в углах камеры или солнца |
| `game/effects/glow/TaskLightOnGlass.cpp` | TaskLightOnGlass::TaskLightOnGlass | Отсутствие блоков "<p>g0"/"<p>g1" только логируется, указатель разыменовывается | нет блока блика в данных - разыменование NULL, падение |
| `game/effects/glow/TaskTwinsCollector.h` | AEffectsGame_Clear | gTaskTwinsCollector не зануляется при teardown, задача не удаляется этой функцией | висячий указатель на задачу двойников после выгрузки |
| `game/effects/particles/BlastDebrisParticle.cpp` | BlastDebrisParticle::EmitTrail | При шлейфе из одного звена размер считается как 0 / 0 | NaN-размер звена дымового шлейфа |
| `game/effects/particles/BlastDebrisParticle.cpp` | EmitBlastSmoke | Боковой снос считается суммой двух случайных выборок вместо симметричного разброса | обломки взрыва систематически сносит в одну сторону |
| `game/effects/particles/BlastDebrisParticle.cpp` | EmitBlastSmoke | При пустой таблице crPart выбирается NULL-терминатор как материал кадра | осколок с нулевым материалом |
| `game/effects/particles/CrashDebrisParticle.cpp` | EmitCrashDebris | Касательный базис для нормали вдоль -X вырождается в ноль | осколки при такой нормали не разлетаются по плоскости |
| `game/effects/particles/CrashDebrisParticle.cpp` | EmitCrashDebris | Отрицательный count превращается в беззнаковый счётчик | ~2^32 итераций спавна (фактическое зависание) |
| `game/effects/particles/CrashDebrisParticle.cpp` | EmitCrashDebris (CrashDebrisPacket) | Байты выравнивания сетевого пакета осколков не инициализируются | в сеть и запись заезда уходит мусор стека |
| `game/effects/particles/LightNoiseParticle.cpp` | LightNoiseParticle::ClipQuad | Четвёртый угол квада вычисляется так же, как третий | левый верхний угол пылинки обрезается по доле правого верхнего, квад искажается |
| `game/effects/particles/NodePool.cpp` | NodePool::PushFree | При node == NULL ошибка только логируется, затем указатель разыменовывается | падение на NULL |
| `game/effects/particles/NodePool.cpp` | PoolAlloc | При pool == NULL ошибка только логируется, затем PopFree разыменовывает NULL | падение, если пул не создан |
| `game/effects/particles/NodePool.cpp` | PoolFree | node не проверяется на NULL до разыменования node->mPool | падение на NULL |
| `game/effects/particles/ParticleCloud.cpp` | ParticleCloud::ApplyPalette | Канал цвета, умноженный на яркость, не клампится | при brightness > 1 канал переливается в соседний, цвет комьев искажается |
| `game/effects/particles/ParticlePools.cpp` | ParticlePool::Preallocate | При неудачном выделении буфера ошибка только логируется, затем цепочки строятся по NULL | падение (с бросающим new практически недостижимо) |
| `game/effects/particles/TaskParticles.cpp` | TaskParticles::Emit | Третий знаковый кламп первого бурста применён ко второй проекции вместо третьей | вертикальная составляющая скорости искр не приводится к +-1, разлёт по оси up шире задуманного |
| `game/effects/particles/TaskParticles.cpp` | TaskParticles::Process | После удаления умершего узла следующий узел становится prev и пропускается в этом кадре | узел, идущий за умершим, не обновляется один кадр (дёрганье искр) |
| `game/effects/particles/WheelSprayParticle.cpp` | EmitWheelSpray | Индекс кадра gMvaporMaterialsCount - 1 не проверяется на пустую таблицу | при отсутствии материалов mvapor читается память перед таблицей (чужой глобал как материал) |
| `game/effects/particles/WindLeafParticle.cpp` | EmitWindDebris | Индекс кадра пыли count - 2 не проверяется | при менее чем двух материалах dust читается память перед таблицей |
| `game/effects/particles/WindLeafParticle.cpp` | WindLeafParticle::Update | Смещение спирали прибавляется к позиции целиком каждый кадр вместо приращения | траектория листа уползает, амплитуда порхания зависит от частоты кадров |
| `game/effects/shadows/BlockReflection.cpp` | BlockReflection::AddReflection | Уровень тесселяции по дистанции немонотонен: дальше 90 м снова самая подробная сетка | лишняя геометрия для далёких бликов |
| `game/effects/shadows/BlockReflection.cpp` | BlockReflection::BlockReflection | После лога об отсутствии материалов отражения флаги правятся безусловно | нет "effect_Refl3"/"effect_Refl32"/"effect_ReflNoise" в trucks - разыменование NULL, падение |
| `game/effects/shadows/BlockReflection.cpp` | DrawWetRoadLightReflection | Привязка hint разыменовывается без проверки на null | при записи очереди без привязки - чтение по адресу около нуля, падение |
| `game/effects/shadows/BlockShadowObj.cpp` | BlockShadowObj::RenderShadow | Качество сетки тени по дальности немонотонно: дальше 150 снова kShadowCoarse | лишняя геометрия для далёких теней |
| `game/effects/shadows/ContactShadow.cpp` | RecordShadowContacts | Комната вида не проверяется на null перед чтением mModule | падение при отсутствии комнаты вида |
| `game/effects/shadows/ShadowHeightSampling.cpp` | ReflNearestColPointHeight | При пустом массиве ColPoint читается records[0] | чтение неинициализированной или чужой записи |
| `game/effects/shadows/ShadowHeightSampling.cpp` | ReflPlaneHeight | В формуле высоты плоскости прибавляется n.y вместо n.y*y | высота отражений и теней на наклонной плоскости считается неверно |
| `game/effects/traces/TraceGround.cpp` | PointInTriangle2D | Тест точки в треугольнике принимает NaN, только одну намотку и вырожденные проекции | грань с обратной намоткой никогда не даёт высоту следа; при вырожденной проекции берётся первый треугольник веера |
| `game/effects/traces/TraceManager.cpp` | TraceManager::AddPoint | В состоянии "полоса идёт" порог длины шага сравнивается с абсолютной позицией, а не с дельтой | фильтра по минимальной длине сегмента нет - сегменты выпускаются каждый кадр |
| `game/effects/traces/TraceManager.cpp` | TraceManager::AddPoint | Граница слота проверяется как slot > mCapacity (off-by-one) | slot == mCapacity пишет за конец трёх массивов (вызыватели такой номер не шлют) |
| `game/effects/traces/TraceManager.cpp` | TraceManager::EmitQuad | Боковые векторы квада не нормализуются; деление на mWidth1 без проверки на ноль | на склонах след сужается; при нулевой ширине - деление на ноль (NaN/inf в V) |
| `game/effects/traces/TraceManager.cpp` | TraceManager::EmitQuad | Фолбэк высоты дальней кромки берёт среднее двух привязок вместо свежей | кромка следа висит над землёй или уходит в неё на перепадах |
| `game/effects/traces/TraceManager.cpp` | TraceManager::TraceManager | Материалы следов не проверяются на null перед взведением флага | нет "trace0"/"shadow0" в модуле "common" - разыменование NULL, падение |
| `game/effects/traces/TraceManager.h` | TraceManager (mNodeIndex) | Индекс кольца узлов никогда не растёт: используется один узел из 10 | бюджет следов в 10 раз меньше задуманного: после 200 квадов на слой старые сегменты затираются |
| `game/effects/traces/TraceManager.h` | gTraceMinDirDot | Порог разрыва следа считается как cos(5.0) в радианах вместо градусов | след рвётся только при повороте больше ~73.5 градуса между сегментами |

## Предметы и физика

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/items/ItemBase.cpp` | ItemBase::Init | у BlockAnmObj без пространства блок-модель mModel разыменовывается без проверки на nullptr | падение у AnmObj без модели |
| `game/items/ItemBase.cpp` | ItemBase::ItemBase | Init вызывается до обнуления mGeometrySpace/mPosPtr, результат Init затирается | при создании через сам ItemBase поля всегда пусты (сейчас безвредно: attachBlock у вызывателя nullptr, значения кладёт повторный Init из ItemNode) |
| `game/items/ItemBase.cpp` | ParentChainRoot | аргумент разыменовывается без проверки на nullptr, а вызыватель передаёт mAttachBlock, который у блока неизвестного типа обнулён | падение при Init блока неизвестного типа |
| `game/items/ItemNode.cpp` | ItemNode::ItemNode | block->mModel не проверяется на nullptr перед чтением mModule | падение при узле без модели |
| `game/items/ItemNode.cpp` | ItemNode::ItemNode | в режиме mode == 1 anmObj->mSpace не проверяется на nullptr (тип AnmObj проверяется только логом) | падение при привязке "по объекту" к узлу без пространства |
| `game/items/ItemNode.cpp` | ItemNode::~ItemNode | mAttachBlock->Remove() без проверки на nullptr | падение, если блок предмета был неизвестного типа (AttachBlock обнулил привязку) |
| `game/items/ItemWallCollision.cpp` | MovingItem::ProcessAnchorCollision | имена из mAnchorNames и имя родителя "e_..." копируются strcpy в буферы по 40 байт без проверки длины | переполнение стека при имени от 40 символов |
| `game/items/ItemWallCollision.cpp` | MovingItem::ProcessAnchorCollision | у якоря-радара результат ModuleRegistry::GetById разыменовывается без проверки на nullptr | падение при ударе о радар без записи в реестре |
| `game/items/ItemWallCollision.cpp` | PerformItemWallSmoothCollision | impulse = (abs(d)*m*2)/m без сокращения и проверки массы | при массе 0 импульс NaN, скорость предмета становится NaN |
| `game/items/ItemWallCollision.cpp` | ProbeBoxPointsAgainstPlane | граница массива точек (20) проверяется только после выхода из цикла NextBoxPoint | бокс с более чем 20 точками пишет 21-ю в соседний массив world[0] и дальше |
| `game/items/MovingBox.cpp` | MovingBox::Move3 | квадрат дистанции точки сравнивается с mRadius, а не с его квадратом | порог отбора точек затухания неверного масштаба |
| `game/items/MovingBox.cpp` | MovingBox::ResolveContact | первый sprintf диагностики получает имя комнаты, а в формате нет спецификатора | имя комнаты не попадает в лог (ветка и так не исполняется: gMovingNetMsgCounter всегда 0) |
| `game/items/MovingBox.cpp` | MovingBoxResolveContactFull | mColPointKinds[20] индексируется cc.mKindIndex[best] без проверки границы | чтение за массивом при неверном индексе сборщика |
| `game/items/MovingBox.cpp` | MovingBoxResolveContactFull | если ни одна запись не прошла порог со-направленности 0.9999, сумма весов 0 и точка делится на ноль | в ColPoint::mHitPoint уходят inf/NaN |
| `game/items/MovingBox.cpp` | MovingItem::MovingItem (0x57CAF0 / 0x57CFE0) | узлы кладутся в mRegNodes[mRegNodeCount++] без проверки границы массива | переполнение mRegNodes при лишних регистрациях |
| `game/items/MovingBox.h` | MovingBox::MarkAllRayCorners | цикл до mRayCornerCount без проверки ёмкости mRayCornerFlags[4] | при mRayCornerCount > 4 запись за границей массива (сейчас AddBoxPoint держит кап 4) |
| `game/items/MovingBox.h` | MovingBox::SetBoxFlag | switch знает режимы 1, 2 и 8, режима 4 нет (ClearBoxFlag его снимает) | бит режима 4 через SetBoxFlag не ставится |
| `game/items/MovingItem.cpp` | MovingItem::GetAttachSpaceMatrix | BlockAnmObj::mSpace не проверяется на nullptr | падение у блока без пространства |
| `game/items/MovingItem.cpp` | MovingItem::MoveItem23 | в формате диагностики два спецификатора на пять аргументов | компоненты mPrevPosMatrix.pos не попадают в лог |
| `game/items/MovingItem.cpp` | MovingItem::MoveItem23 | кольца mSubStepAngularVelocities[5] / mSubStepContacts[5] индексируются mSubStepIndex без проверки | при бюджете под-шагов больше 4 затираются соседние поля |
| `game/items/MovingItem.cpp` | MovingItem::ProbeGroundBelow | квадрат расстояния до кэшированной точки сравнивается с 1.5 * mRadius, а не с его квадратом | кэш пробы земли живёт на неверной дистанции |
| `game/items/MovingItem.cpp` | MovingItem::SetV и соседи | при context == nullptr разделителем передаётся gPoolFreeLists вместо строки | печатается мусор, если голова freelist класса 0 станет ненулевой |
| `game/items/MovingItem.cpp` | MovingItem::TestAM, MovingItem::Process | mAttachBlock и его mSpace разыменовываются без проверки на nullptr | падение, если привязка блока отменена (блок неизвестного типа) |
| `game/items/MovingItem.cpp` | ProcessMovingItemNetMessage | data разыменовывается без проверки | падение на пустом payload |
| `game/items/MovingItem.cpp` | QueryItemSegmentContact | room не проверяется на nullptr (у QuerySegmentOnBlock проверка есть) | падение при пустой комнате |
| `game/items/MovingItem.cpp` | ResetDrawStats | перенос "прошлого кадра" выполняется до memset обеих ячеек | gFrameDrawTimePrev всегда 0, порог под-шагов по прошлому кадру не работает |
| `game/items/MovingItem.cpp` | SharpContactUsesBlockTree, QueryItemBoxSweep | mBoxCollisionDetail (0xF88) читается у предмета без проверки, что это бокс | чтение за концом объекта у придорожных предметов без бокса (0xE48 байт) |
| `game/items/MovingItem.h` | FindRoomForSegment / MovingItem::PrepareStep | имя перехода копируется strcpy из ColPoint::mRoomTransition (char[0x44]) в приёмник 32 байта | длинное имя перехода затирает mGroundProbePoint |
| `game/items/MovingItem.h` | MovingItem::SendNetNotify | блок собирается как {2, kind, netId, param}, а приёмник ищет предмет по payload[+0] | уведомление по сети до предмета не доходит (OnNetNotify недостижим) |
| `game/items/MovingItem.h` | MovingItem::SetIW | в формате лога два %s, а sprintf получает три аргумента | строка позы в сообщение не попадает |
| `game/items/TBCluster.cpp` | TBCluster::TBCluster | цикл поиска LOD читает mObj[0]/mRefs[0] вместо [i] | mLod всегда 0, LOD 1..4 недостижимы |
| `game/items/TBCluster.cpp` | TBCluster::~TBCluster | диагностика отрицательного счётчика ссылок форматируется в локальный буфер и никуда не выводится | ошибка учёта ссылок не видна |
| `game/items/TaskTouch.cpp` | TaskTouch::AttachBlock | mAttachBlock пишется до switch, ветка default затирает его нулём | у блока неизвестного типа привязки нет; дальше nullptr уходит в ParentChainRoot и ~ItemNode |
| `game/items/TrashBox.cpp` | TrashBox::ReceiveNetMessage | несовпадение netId сообщения только пишется в лог, обработка продолжается | чужое сообщение меняет LOD объекта |
| `game/items/TrashBox.cpp` | TrashBox::TrashBox | хозяйский ctor "@матрице" передаёт базе имя mClassName, остальные - mNodeName | имя объекта зависит от способа создания |
| `game/items/TrashFactory.cpp` | TrashBoxLoadTB | результат CreateHostTrash/CreateGuestTrash не проверяется на nullptr, сразу пишется mVrIndex и зовутся SetV/SetIW | падение, если фабрика не нашла класс техники или new вернул nullptr |
| `game/items/TrashFactory.h` | ~TrashItem / TrashBoxLoadTB | деструктор ветки без бокса пишет в mNetId 0, а загрузчик передаёт это поле гостевой фабрике как netId | гостевой предмет без бокса после перезагрузки района получает netId 0 |
| `game/items/TrashFactory.h` | ~TrashItem / ~TrashBox | имя комнаты копируется strncpy на 31 байт, хвост буфера не инициализирован | в VR-запись попадает мусор стека (на поведение не влияет, пока имя с терминатором) |
| `game/items/TrashItem.cpp` | TrashItem::InitFromTechData | mSlideCollisionCoeff берётся из mRubberCollisionCoeff | коэффициент скольжения придорожного предмета равен коэффициенту отскока |
| `game/items/TrashItemAnm.cpp` | TrashItemAnm::ReceiveNetMessage | несовпадение netId сообщения только пишется в лог, обработка продолжается | чужое сообщение о сносе применяется к предмету |
| `game/items/TreeBox.cpp` | BreakTreeGenerator | в ветке отказа центр сферы блока остаётся обнулённым | блок возвращается в дерево с потерянной позицией |
| `game/items/TreeBox.cpp` | TreeBendRatioExceeded | делитель b не проверяется на ноль | при b == 0 получается inf (слом) или NaN (0/0, без слома) |

## Интерфейс

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `ui/Font.cpp` | Font::GetGlyphWidth | индекс ch - mStartChar не проверяется на [mStartChar, mNumChars] | чтение за пределами mCharWidths для символов вне шрифта |
| `ui/Font.cpp` | Font::LoadFontFon | копия пикселей атласа в маску одним memcpy без учёта шага строки поверхности; размер считается по глубине текущего режима, а не текстуры | искажённая маска при pitch != ширина*bpp; чтение за буфером текстуры, если её глубина меньше режима |
| `ui/Font.cpp` | Font::LoadFromFile | на пути без расширения возвращает nullptr, не закрыв файл | утечка хендла; на поставляемых данных не встречается |
| `ui/hud/HudDraw.cpp` | DrawMapAndEtc (панель F1) | В таблице подсказок клавиш пропущена F7 (F1..F6, затем F8) | Подсказка для F7 не показывается |
| `ui/hud/HudDraw.cpp` | DrawMapAndEtc (панель F3) | MerchandiseProperties обнуляется только первым полем | Остальные 0x24 байта не инициализированы до первого getMerchandiseProperties |
| `ui/hud/HudDraw.cpp` | DrawMapAndEtc (панель F3) | Заказ 0 читается дважды в один объект OrderInfo | Безопасно, пока getOrderInfo переприсваивает строки |
| `ui/hud/HudDraw.cpp` | DrawMapAndEtc (панель F3) | Звук пустого бака стоит в блоке первой итерации цикла заказов | Без заказов звук пустого бака в панели F3 не звучит никогда |
| `ui/hud/HudDraw.cpp` | DrawMapAndEtc (панель F3) | Знаменатель шкалы заказа не проверяется на ноль | Пустой заказ даёт INF -> 0x80000000, правая кромка полосы уезжает в минус |
| `ui/hud/HudDraw.cpp` | DrawTheHud | Деление на ширину tip1_middMsk без проверки нуля | Деление на ноль, если маска не загрузилась или её ширина 0 |
| `ui/hud/HudDraw.cpp` | DrawTheHud | Ранний выход идёт мимо блока сброса тултипа | gTooltipVisible остаётся 1 при обнулённом gTooltipSprite |
| `ui/hud/HudDraw.cpp` | DrawTheHud | Спрайт с id 1 уходит на выход мимо блока сброса | Тултип не рисуется и не гаснет, gTooltipSprite висит навсегда |
| `ui/hud/Map.cpp` | Map::Build | Первый отрезок дороги пишется без проверки segment < mCount | Возможная запись за конец массива отрезков |
| `ui/hud/Map.cpp` | Map::Draw | Пустое имя узла с флагом 8 передаётся в strncmp как nullptr | Разыменование нуля |
| `ui/hud/VehicleStatusHud.cpp` | DrawVehicleStatusHud | Цикл ламп идёт до 20 при таблице из 19 | Лишняя пустая итерация, на поведение не влияет |
| `ui/menu/MainMenu.cpp` | StopFrameFromForeignThread | при вызове не из потока кадра, когда поток кадра не в простое, цикл ожидания пустой и флаг не перечитывается | вечное зависание вызывающего потока |
| `ui/menu/MenuControls.cpp` | MenuControls::RenderMenu | имя устройства длиннее 29 символов обрезается до 27 + "...", затем name[28] = 0 отрезает две точки из трёх | в имени длинного устройства вместо многоточия одна точка (косметика) |
| `ui/menu/MenuGameStart.cpp` | InitLoadingBar | при глубине ресурсов не 15 и не 16 бит текстуры полосы загрузки не грузятся, но loadpixTxr/loadrunnerTxr разыменовываются | при первом входе - разыменование nullptr, позже - текстуры прошлой сессии |
| `ui/menu/MenuNode.cpp` | MenuNode::RenderMenu | ширина колонки ников 300 / ((mCount + 1) / 2) считается до проверки mCount > 0 | при пустом списке игроков (mCount == 0) - целочисленное деление на ноль |
| `ui/menu/PlayerProfile.cpp` | SyncVehiclesToStateObjects | результат registry.GetById(mVrIndex) для машин классов 100/101 не проверяется на nullptr | если у машины нет записи в реестре - разыменование nullptr при сохранении/удалении сохранёнки |
| `ui/menu/ingame/InGameMenu.cpp` | ResetPagerFlag | gTaskPager разыменовывается без проверки на nullptr | падение, если меню отпускает управление, когда задачи-пейджера нет |
| `ui/menu/ingame/MenuInGameGas.cpp` | DrawGaugeNumber | "%04d.%01d" пишется sprintf в char[8] | при значении >= 10000 (дорогая заправка, большой бак) - переполнение стекового буфера |
| `ui/menu/ingame/MenuInGameLoad.cpp` | MenuInGameLoad::SpriteClicked | при пустом списке GetActiveRowText() == nullptr уходит в strcpy | падение при нажатии load без выбранной строки (кнопка обычно погашена) |
| `ui/menu/ingame/MenuInGameMy.cpp` | MenuInGameMy::RenderMenu | активный текст списка не проверяется на nullptr перед strcmp | падение при пустой активной строке и непустой бригаде |
| `ui/menu/ingame/MenuInGameMy.cpp` | MenuInGameMy::SpriteClicked | veh не проверяется на nullptr перед AttachVehicle | падение, если машина выбранного водителя не нашлась |
| `ui/menu/ingame/MenuInGameMy.cpp` | MenuInGameMy::SpriteClicked | контекст фонового загрузчика в CompletePending не проверяется на пустоту | возможное разыменование пустого контекста при смене машины |
| `ui/menu/ingame/MenuInGameMy.h` | MenuInGameMy::GetEscPhotoByPhotoId | индекс фото однобазовый и не проверяется: mEscPhoto[photoId - 1] | photoId -1 ("фото нет") и 0 читают за пределами массива - в блит уходит mBtnChan или чужой элемент |
| `ui/menu/ingame/MenuInGameRadio.cpp` | MenuInGameRadio::RenderMenu | mCurrentVoice и mVoice[] разыменовываются без проверки | падение, если звук реплики не загрузился |
| `ui/menu/ingame/MenuInGameRadio.cpp` | SetBackdrop / MenuInGameRadio::MenuInGameRadio | корень центрируется по последней маске в gDefaultStateDataTmp4, у mode 1/3 это маска экрана выбора грузовика, а не подложки | меню мафии и соседа центрируется по размеру не той маски (смещение на экране) |
| `ui/menu/ingame/MenuInGameSave.cpp` | SaveGameMetadata | машина игрока не проверяется на nullptr | падение при сохранении без машины игрока |
| `ui/menu/ingame/MenuInGameService.cpp` | MenuInGameService::Preload | бит kStateActive снимается только у доступной строки расходника | у недоступной строки может остаться отметка с прошлого открытия |
| `ui/menu/ingame/MenuInGameService.cpp` | MenuInGameService::RenderMenu | имя тягача из снимка игрока не проверяется: без PVEH это nullptr | nullptr уходит в отрисовку текста |
| `ui/menu/ingame/MenuInGameService.cpp` | MenuInGameService::SpriteClicked | "выбрать всё" обнуляет остаток группы A безусловно, хотя вариант 10 системы 9 не отмечается | цена неотмеченного варианта шин пропадает из табло остатка |
| `ui/menu/ingame/MenuInGameService.cpp` | MenuInGameService::SpriteClicked | оплата СТО списывает деньги только в одиночной игре | в мультиплеере обслуживание бесплатное |
| `ui/menu/ingame/MenuRecordHud.cpp` | MenuRecordHud::SpriteClicked | при выходе из реплея gTheGame->mReplayFile закрывается, но не обнуляется | висячий FILE*; повторное закрытие или запись по нему - неопределённое поведение |
| `ui/sprite/SpriteContainer.cpp` | SpriteContainer::AddChild | Вставка после хвостового узла разыменовывает mNext == null | падение при вставке после последнего ребёнка (в меню не встречается) |
| `ui/sprite/SpriteList.cpp` | SpriteList::UpdateScroller | Сдвиг mRowsRect на mRowsIndentX накапливается при каждом вызове | повторный вызов уводит область строк вправо |
| `ui/sprite/SpriteScroll.cpp` | SpriteScroll::RebuildLayout | mContentTopOffset накапливается при каждом вызове | повторная перестройка раздувает скроллер вниз |

## Ядро игры

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/core/CabChan.cpp` | CabChan::InitCabSpaces | Cab->mModule читается без проверки на null | падение, если блок кабины не найден ни по имени, ни фолбэком |
| `game/core/CabChan.cpp` | CabChan::InitCabSpaces | gRootRoom->SetRoom получает BlockAnmObj*, приведённый к BlockRoom* | нарушение типов: любое обращение к полям BlockRoom через это поле читает чужую память |
| `game/core/CabChan.cpp` | CabChan::InitCabSpaces | в той же ветке, где снимается матрица RuleSpace, вызывается WriteLogError с адресами блоков (требует проверки: WriteLogError не возвращается) | если ветка достижима, первый вход в кабину завершает игру фатальной ошибкой |
| `game/core/CabChan.cpp` | CabChan::ReinitCabCluster | имя кластера строится по m_dwTechId, аргумент cabClassSlot влияет только на ключ кэша | при смене класса кабины перезагружается тот же кластер |
| `game/core/CabChan.cpp` | CabChan::UpdateCabState | ветки "нет наблюдателя" и "нет машины" проваливаются в общий путь, который разыменовывает viewer | падение при пустом gViewerInstance или без привязанной машины |
| `game/core/CabChan.cpp` | CabChan::UpdateCabView | в поле отметки времени и в разность уходят два разных снимка GetGameTickCount | небольшой рассинхрон времени переключения бокового обзора |
| `game/core/CabChan.cpp` | CabChan::UpdateCabView | кламп крена: верх +0.08 (double), низ -0.1309 (float) | крен камеры в одну сторону ограничен сильнее |
| `game/core/CabChan.cpp` | CabChan::UpdateCabView | множители k1/k2 несимметричны (большой минус: k1 -0.8, k2 +0.5) | асимметричная реакция камеры на тангаж/крен |
| `game/core/CabChan.cpp` | CabChan::UpdateCabView | ход сиденья по Y клампуется до и после фильтра, по Z - только до | несимметричная обработка двух осей хода сиденья |
| `game/core/GameBase.cpp` | GameBase::ProcessKeyEvent | комната или её блок не проверяются на null | падение отладочной клавиши без текущей комнаты |
| `game/core/GameBase.cpp` | GameBase::ProcessKeyEvent | по kKeyAdd комната не проверяется на null | падение отладочной клавиши без текущей комнаты |
| `game/core/GameBase.cpp` | GameBase::RenderBackground | блок комнаты не проверяется на null | падение при пустой комнате |
| `game/core/GameBase.cpp` | GameBase::UpdateFreeCamera | при скорости свободной камеры выше 205 аргумент sqrt отрицателен | NaN в рыскании свободной камеры (отладочный режим) |
| `game/core/GameBase.cpp` | GameBase::UpdateView | узел наблюдателя перевешивается в mCurrentRoom->GetRoom() без проверки на null | падение при пустой комнате |
| `game/core/Ran3.h` | Ran3State::SeedCommon | посев не пишет слот 34 таблицы, а мировой экземпляр предзануляет только mTable[0] | последовательность мирового ran3 зависит от содержимого прошлой сессии |
| `game/core/SceneElement.cpp` | OpenAndLoadModuleRes | если ни один файл ресурса не найден, LoadRes и fclose вызываются с f == nullptr | fclose(nullptr) - неопределённое поведение (в MSVC CRT - invalid parameter) |
| `game/core/SceneElement.cpp` | SceneElement::LoadModuleAndSetRoom | после неудачной загрузки модуля nullptr разыменовывается | падение при отсутствующем модуле |
| `game/core/SceneElement.cpp` | SceneElement::PushEvent | при переполнении кольца событие выбрасывается без диагностики | потеря событий рендера |
| `game/core/ScreenElement.cpp` | ScreenElement::InitGraphicsRect | pGraphicsData->mFlags читается до проверки pGraphicsData на nullptr | разыменование нуля у элемента без поверхности |
| `game/core/SyncGame.cpp` | BlendReplayAngle | при переносе разности углов через +-pi меняется её знак, результат строится от target | рывки угла позы при смешивании через границу +-pi (реплей, сеть) |
| `game/core/SyncGame.cpp` | SyncGame::LoadGameModuleFromCurrentDir | результат GetFullPath передаётся в слот 47, который снова пишет в тот же статический буфер GetFullPath | аргумент и результат перекрываются: путь может испортиться |
| `game/core/SyncGame.cpp` | SyncGame::LoadGameModuleFromFolder | второй токен строки таблицы синхронизации не проверяется на nullptr | падение на неполной строке net.cfg |
| `game/core/SyncGame.cpp` | SyncGame::ReplayPlayFrame | номер кадра метки старого формата сводится к 0/1 вместо маски kPackedFrameMask | в старых записях номер кадра теряется |
| `game/core/SyncGame.h` | SyncGame::AddInetMessage | при 999 пакетах в очереди новый пакет разрушается; последний слот массива не используется | потеря исходящего пакета при переполнении очереди |
| `game/core/TheGame.cpp` | ApplyReplayVehicleSwitch | без машины при пустом имени модуля или комнаты strcpy получает nullptr | падение на битом сообщении реплея 0x3BE |
| `game/core/TheGame.cpp` | CurrentRoomModuleName | при mCurrentRoom == nullptr блок берётся нулевым и разыменовывается | падение без текущей комнаты |
| `game/core/TheGame.cpp` | DestroyVehicle | после delete указатель mSpawned на предмет не обнуляется (классы 1..4) | висячий указатель в записи реестра |
| `game/core/TheGame.cpp` | InitHudAndSpawnTasks | null-гейт стоит на голове списка машин, но результат разыменовывается безусловно | падение при пустом списке машин |
| `game/core/TheGame.cpp` | InitHudAndSpawnTasks | у двух первых иконок каталог "m15\\"/"m16\\" вместо "m_15\\"/"m_16\\" | иконки флагов не находятся, если файлов нет в каталоге без подчёркивания |
| `game/core/TheGame.cpp` | InitHudAndSpawnTasks | цепочка viewer -> машина -> Car_V не проверяется | падение без привязанной машины |
| `game/core/TheGame.cpp` | LoadSavedGameState | результат OpenStream не проверяется перед Read | падение на сохранении без потока "env"/"stat" |
| `game/core/TheGame.cpp` | ProcessReplayGameMessage | для бита "сгорела" номер колонки вычисляется как p + 1 | в реплее помечается не та колонка |
| `game/core/TheGame.cpp` | ResetDrawStats | сброс 12 dword накрывает только что перенесённый double "прошлого кадра" | читатель dbl_6F65E0 всегда видит 0 |
| `game/core/TheGame.cpp` | SpawnWorldObjectByIdClass | результат GetById не проверяется | разыменование нуля при отсутствующей записи |
| `game/core/TheGame.cpp` | SpawnWorldObjectByName | при ненайденном узле индекс = gTechDataCount, чтение gVehicleNodes за концом таблицы | мусорный кластер машины для неизвестного имени узла |
| `game/core/TheGame.cpp` | TheGame::EndLevel | gCabChan->EndLevel() без проверки на null | падение, если кабина не создана |
| `game/core/TheGame.cpp` | TheGame::PreLoadGame | ini-настройки wstart и timetemp читаются и сразу затираются | ключи EFFECTS/wstart и timetemp в truck.ini не действуют |
| `game/core/TheGame.cpp` | TheGame::PreLoadGame | путь к terrainN.raw передаётся в LogError первым аргументом, то есть как форматная строка | format-string: '%' в пути портит сообщение или чтение стека |
| `game/core/TheGame.cpp` | TheGame::ReleaseNetItemId | нет нижней границы: netId < mNetItemIdBase даёт отрицательный индекс | запись до начала mNetItemIdUsed (в игре id приходят только из AllocNetItemId) |
| `game/core/TheGame.h` | TheGame::ProcessNetMessage | data и size входящего сообщения не проверяются | разбор битого пакета (сеть, файл реплея) читает за границей буфера |

## Море

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/marine/MarineFoam.cpp` | MarineFoam::MarineFoam | результат malloc не проверяется перед memset | падение при нехватке памяти |
| `game/marine/MarineFoam.h` | MarineFoam::InitParticle / SpawnParticle | mExpiryTime считается из mLifespan до того, как SpawnParticle запишет новый mLifespan | первый спавн слота получает прежний срок (0 у нового пула - частица гаснет сразу), mLifetime действует со следующего спавна |
| `game/marine/MarineGlobals.h` | MarineRoam::SplitCell, стек gSplitStack | вершина gSplitStackTop не сверяется с размером gSplitStack[57] | длинная цепочка mBaseNeighbor при засеве пишет за массив (затирание соседних глобалов) |
| `game/marine/MarineLut.h` | MarineCosLut / MarineSinLut | обработка знака аргумента перепутана: cos получает sign(x)*cos( | x |
| `game/marine/MarineNode.cpp` | MarineNode::ArmWaterDraw | mMesh не проверяется | падение при вызове после teardown меша |
| `game/marine/MarineNode.cpp` | MarineNode::GetSeaView | нормировка уплощённого взгляда без проверки нулевой длины | при взгляде строго вертикально в горизонт и меш уходят inf/NaN |
| `game/marine/MarineNode.cpp` | MarineNode::MarineNode | при отсутствии "rain_node" после ассерта rainNode разыменовывается | падение на уровне без "rain_node" в модуле common |
| `game/marine/MarineNode.cpp` | MarineNode::Process | после прогрева задача не останавливается и перепланирует себя каждый тик | лишняя нагрузка на планировщик; влияет на порядок TaskNode |
| `game/marine/MarineNode.cpp` | TaskTvCameraMonitor::Process (морская фаза) -> ArmHorizonDraw | ячейка поиска "mat_horizon" не обнуляется после поиска "mat_sea0" | без материала горизонта полоса горизонта рисуется материалом воды |
| `game/marine/MarineRoam.cpp` | MarineRoam::Build | при отказе new корневой ячейки выход без освобождения surface и созданных ячеек; отказ malloc временных массивов только логируется | утечка; при отказе malloc - падение |
| `game/marine/MarineRoam.cpp` | MarineRoam::DestroyCarvedTriangle | непрошедшая проверка взаимности соседей только логируется, поле зануляется всё равно; корневая ячейка не удаляется | возможная порча связей соседей; утечка корневой ячейки |
| `game/marine/MarineRoam.cpp` | MarineRoam::DestroyCarvedTriangle | после RemoveEdge поле tri->mEdge перечитывается (уже null), delete ребра не выполняется | утечка ребра при каждом вырезании треугольника с ребром |
| `game/marine/MarineRoam.cpp` | MarineRoam::GcNodes | буфер пометок malloc не освобождается ни на одном пути | утечка 4 * mNodeCount байт за вызов (вызовы - при загрузке уровня) |
| `game/marine/MarineRoam.cpp` | MarineRoam::MergePair | четвёртый блок обратных ссылок правит t1->mLeftNeighbor, хотя новый треугольник на него не ссылается | возможна неверная связь соседей на границе меша (ребро с одной ячейкой) |
| `game/marine/MarineRoam.cpp` | MarineRoam::ProcessCellTree | опустевшие после карвинга внутренние ячейки не удаляются (возврат r0 & r1 никем не читается) | лишние пустые ячейки в дереве (неэффективность) |
| `game/marine/MarineRoam.cpp` | MarineRoam::RefineStep | результат mTriList->FirstTri() не проверяется на null (IsEmpty страхует только список рёбер) | падение на пустом списке треугольников |
| `game/marine/MarineRoam.cpp` | MarineRoam::RemoveEdge, DetachEdgeFromTriangles | mCellA и его дети разыменовываются без проверки на null (mCellB - с проверкой) | падение на ребре без mCellA; по построению mCellA всегда есть |
| `game/marine/MarineRoam.cpp` | MarineRoam::SplitCell | cell->mTriangle не проверяется на null в фазе Ф1 | падение при дроблении ячейки без нагрузки |
| `game/marine/MarineRoam.h` | MarineRoam::MergeDiamond | уровень второго нового треугольника берётся из t0, а не из t2 | неверный LOD при разных уровнях половин ромба; обычно уровни равны |
| `game/marine/MarineRoamEdge.cpp` | MarineRoamEdge::Setup | mKey считается из mPriority фасетов, которые всегда 0 | без последствий: CreateEdge перезаписывает mKey; мёртвый расчёт |
| `game/marine/MarineSurface.cpp` | MarineSurface::GetSubdivLevel | в дистанцию прибавляется mViewZ дважды вместо dz*dz | без последствий: результат не зависит от дистанции (LodRatioStub всегда 1.0) |
| `game/marine/MarineSurface.cpp` | MarineSurface::Init | результат malloc для mIndexBuffer2 не проверяется (VB и IB#1 проверяются) | падение при нехватке памяти на третьем буфере |
| `game/marine/MarineSurface.cpp` | MarineSurface::SetView | порог строки при отрицательном смещении берёт mCellSizeX вместо mCellSizeY | незаметно при квадратных ячейках (3.90625 x 3.90625) |
| `game/marine/MaterialSequence.cpp` | MaterialSequence::MaterialSequence | count не сверяется с вместимостью mMaterials | переполнение массива объекта при большом count |
| `game/marine/MaterialSequence.h` | MaterialSequence::MaterialSequence | то же со стороны объявления: count > 10 не проверяется | затирание памяти за объектом |

## Дерево блоков

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/blocks/BlockContainer.cpp` | BlockContainer::LoadChildren | корень дерева приводится к BlockRoom без проверки типа | при корне не-Room запись mRoads портит чужой объект |
| `game/blocks/BlockContainer.cpp` | BlockContainer::TraverseTree | id списка от callback не проверяется на границы mChildren | выход за границы массива детей при неверном id |
| `game/blocks/BlockContainer.cpp` | FindBlockByNameCallback | визитор всегда возвращает -1, обход не прерывается | при нескольких блоках с одним именем находится последний, а не первый |
| `game/blocks/BlockEnv.cpp` | BlockEnv::CreateFromFile | буфер 64 байта, из файла читается 32, без гарантированного терминатора | токенайзер может читать неинициализированный хвост буфера |
| `game/blocks/BlockGlow.h` | BlockGlow::SetElements | прежний массив элементов не освобождается | утечка, если массив уже был |
| `game/blocks/BlockLoad.cpp` | LoadBlock | при ошибке ReadFromFile созданный блок не удаляется | утечка блока на битом .b3d |
| `game/blocks/BlockLodFade.cpp` | BlockLodFade::Render | при level == 0 кроссфейд читает mLodDistances[-1] | чтение за началом массива (значение потом отбрасывается клампом) |
| `game/blocks/BlockPeople.cpp` | BlockPeople::AddQuad | проверка переполнения на == 100, а не >= 100 | счётчик, перескочивший 100, писал бы за границу массива квадов |
| `game/blocks/BlockPeople.cpp` | BlockPeople::Create | при parent == nullptr блок создаётся и parent разыменовывается | падение; вызыватель всегда передаёт живой контейнер |
| `game/blocks/BlockRef.h` | BlockRef::GetEffectiveList | номер списка клампится до числа списков, а не до последнего индекса | индекс == mChildrenCount выходит за массив списков |
| `game/blocks/BlockRoom.cpp` | BlockRoom::~BlockRoom | удаляется только RoadList, сами RoomRoad и их массивы - нигде | утечка дорог комнаты при выгрузке |
| `game/blocks/BlockSortedContainer.cpp` | BlockSortedContainer::Render | при переносе головы списка 0 mChildren[0] не обновляется | слот указывает не на голову списка: часть детей выпадает из обхода |
| `game/blocks/BlockSpace.cpp` | BlockSpace::GetMatrix | mParentBlock без проверки типа приводится к BlockSpace | неверная матрица или чтение чужого объекта, если родитель не пространство |
| `game/blocks/BlockStaticContainer.cpp` | BlockStaticContainer::GetPos | mAttachSpace не проверяется на null | разыменование нуля у контейнера без пространства |
| `game/blocks/BlockStaticContainer.cpp` | BlockStaticContainer::ProcessColPoint | матрица пространства стартует нулевой, при режиме >= 3 такой и остаётся | вырожденная матрица запроса коллизии |
| `game/blocks/collision/BlockTraceGroup.h` | BlockTraceGroup | из 11 батчей на слой заполняется не больше одного | ёмкость не используется, мёртвая логика публикатора |
| `game/blocks/collision/ShapeData.cpp` | TestFaceEdgesVerts | нормаль ребра считается как normalize(hit - edgeDir*s) без вычитания опорной вершины | неверная нормаль контакта при sweep по ребру выпуклой грани |
| `game/blocks/collision/ShapeData.cpp` | TestPolylineSegment | смещение плоскости считается по исходному P.z, а edge-fallback возвращает точку с z = 0 | z точки контакта у торцов стены-полилинии равен 0 |
| `game/blocks/model/BlockModel6.cpp` | BlockModel6::GetPos | mSpace не проверяется на null | разыменование нуля у меша без пространства |
| `game/blocks/model/BlockModel6.cpp` | BlockModel6::Render | при раннем выходе gCurrentRenderingBlockContainer не сбрасывается | висящий глобал контекста меша до следующего Render |
| `game/blocks/model/BlockModel7.cpp` | BlockModel7::Render | при ранних выходах gCurrentRenderingBlockContainer не сбрасывается | висящий глобал контекста меша до следующего Render |
| `game/blocks/model/MeshData.h` | PackD3DColor | компоненты не клампятся и байты не маскируются | компонента вне [0..1] портит соседние каналы цвета |

## Экономика

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/economy/AiCompany.cpp` | AllocateCompanyLogo | Запасной перебор свободного слота логотипа недостижим (после случайного поиска промахов всегда 100) и проверяет только слот 0 | Фирма может остаться без логотипа при свободных слотах, "Can not allocate a logo" |
| `game/economy/AiCompany.cpp` | CountAiCompanies | Считает и одиночку-наёмника чужой фирмы: считаются записи, а не фирмы | Квота фирм сравнивается с завышенным числом, AI-фирм создаётся меньше |
| `game/economy/AiCompany.cpp` | FindPoorestCompany | Под роспуск попадает запись любого рода, кроме главного игрока, а не только AI-фирма (род 2) | Может распуститься бригада не AI-фирмы |
| `game/economy/AiCompany.cpp` | GetAiCompanyCap | GetMainPlayer вызывается повторно без нужды | Лишний вызов, на поведение не влияет |
| `game/economy/AiCompany.cpp` | updateCompanies | mEmployer разыменовывается после FirePlayer, который записал туда end() пула | Разыменование end() std::list (UB), сообщение EMPLOYEE_QUIT показывается по мусору |
| `game/economy/AiCompany.cpp` | updateCompanies | Ветка увольнения наёмника не откатывает деньги и не уменьшает счётчик фирм | Асимметрия с веткой роспуска фирмы |
| `game/economy/AiCompany.cpp` | updateCompanies | Деньги фирмы откатываются на снимок после всех увольнений | Приход фирмы от FirePlayer теряется, у уволенных деньги изменены - деньги не сохраняются |
| `game/economy/AiTown.cpp` | LoadTownFromScheme | Отображаемое имя и id города ([2], [3]) читаются без проверки тега Scheme-значения | Неверный тип в mod_*.sch даёт чтение мусора или падение |
| `game/economy/Ambush.cpp` | activateAmbush | Объекты уровня засады выставляются в состояние 0 и при взводе, не только при гашении | Припаркованные машины засады гаснут при её включении |
| `game/economy/Ambush.cpp` | isMainPlayerRatingHigh | Узел главного игрока разыменовывается без проверки на end() | Без главного игрока - чтение из end() std::list (UB) |
| `game/economy/Ambush.cpp` | markAmbushes | Главный игрок не проверяется на end() перед чтением полей вины | Без главного игрока - чтение из end() std::list (UB) |
| `game/economy/DeliveryOrder.h` | GetPlayerCargoCapacity | Грузоподъёмность второй техники пишется в локальную переменную и наружу не идёт | Груз второй машины игрока не учитывается в грузоподъёмности |
| `game/economy/DeliveryOrder.h` | Waypoint / ReadWaypoints | После загрузки у точек маршрута mPlayer = end(), а писатель берёт имя по хендлу | Повторное сохранение загруженной игры теряет имена участников соревнования |
| `game/economy/Merchandise.cpp` | HeadAsDouble (ParseMerchandiseRecord) | Числа записи груза читаются без проверки типа и null | nil в merchandise.sch роняет игру, не-число даёт мусор |
| `game/economy/Merchandise.cpp` | ParseMerchandiseRecord | Отображаемое имя груза читается как строка без проверки тега | Не-строка в конфиге - чтение мусора или падение |
| `game/economy/Obstacle.cpp` | LoadObstacleFromScheme | Позиция завала в конце разбора переписывается в цикле по узлам дорожных работ | Позиция по узлам завалов теряется: на карте препятствие стоит у последнего узла работ |
| `game/economy/OrderInfo.h` | OrderInfo::mMoney (панель заказа) | Деньги заказа - знаменатель шкалы выполнения без проверки на ноль | Заказ с нулевой суммой даёт деление на ноль (inf/NaN в шкале) |
| `game/economy/Parking.cpp` | LoadParkingFromScheme | Отображаемое имя и id парковки читаются без проверки тега | Неверный тип в mod_*.sch даёт чтение мусора или падение |
| `game/economy/People.cpp` | LoadPeopleFromScheme | Модуль уровня и вероятность группы читаются без проверки тега | Неверный тип в mod_*.sch даёт чтение мусора или падение |
| `game/ai/AiWorldStart.cpp` | onModuleLoadX | Видимость групп людей разыгрывается при загрузке модуля, а модули стартовой точки (новый заезд, загрузка сохранения) грузятся раньше задачи погоды: условия DAYONLY и DAYGW без неё ложны | Люди и столики кафе (билборды `$$People` групп `people`) в модулях вокруг точки старта не появляются до повторной загрузки модуля; в `king_debug.log` - строка "people: group ... is off - no weather task at module load" |
| `game/economy/Service.cpp` | GetServiceInfo | Индекс serviceId не проверяется на границы gServices | Неверный id - выход за границы вектора |
| `game/economy/Service.cpp` | LoadServiceFromScheme | Имя, число и имя узла записи `service` читаются без проверки тега | Неверный тип в mod_*.sch даёт чтение мусора или падение |
| `game/economy/TownInfo.cpp` | GetTownInfo | Не найденный город даёт позицию за концом gTowns, которая сразу индексирует реестр | Выход за границы вектора при неверном VR-индексе города |

## Задачи

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/tasks/TaskDrop.cpp` | TaskDrop::Process | При смерти капли `--mCounterPtr` уменьшает указатель, а не значение `*mCounterPtr` | owner.mActiveDropCount только растёт; условие `kWipersDeactivate && mActiveDropCount == 0` в TaskWipersBase после первой капли не выполняется |
| `game/tasks/TaskMess.cpp` | TaskMess::ShowMessage | Текст сообщения пишется через глобал gTaskMess, а состояние и время - через this; gTaskMess не проверяется на ноль | На экземпляре, отличном от gTaskMess, текст уходит не в тот объект; при gTaskMess == nullptr - разыменование нуля |
| `game/tasks/TaskMessDraw.cpp` | TaskMess::DrawHudLine | Баннер с kind > kBannerMafiaDebtPaid: строка текста не рисуется | Неизвестный вид баннера показывается без текста |
| `game/tasks/TaskPagerDraw.cpp` | PickNavGlyph | `target.z = pose.pos.z - pose.pos.z` (дважды): z цели вычитается из самого себя | Вектор до путевой точки всегда плоский по Z; стрелка не учитывает перепад высот |
| `game/tasks/TaskPagerDraw.cpp` | TaskPager::Draw | Копирование напечатанной части строки в textBuf без верхней границы | Безопасно, пока mCurrentMessage NUL-терминирована в своих 0x80 байтах |
| `game/tasks/TaskPagerDraw.cpp` | TaskPager::UpdateInstruments | `gHudRoadSign = veh->mPlayerId->mNavSign` читается и у машины без игрока (mPlayerId == end()) | Чтение поля sentinel-головы списка игроков, значение мусорное |
| `game/tasks/TaskPagerDraw.cpp` | TaskPager::UpdateInstruments | При пустом списке дедлайнов gHudTimeToLastDeadline не обновляется | HUD держит устаревшее значение времени до последнего дедлайна |
| `game/tasks/TaskTrafficLight.cpp` | TaskTrafficLight::LoadBlockKeys | Оба зелёных слота mLightBlocks[1] и [2] получают один блок "GreenSvetKey", жёлтой лампы нет | SetLightState(kLightYellow) зажигает и тут же гасит зелёный: жёлтая фаза без света, только зуммер |
| `game/tasks/TaskTvCameraMonitor.cpp` | ProcessLightKeys | Машина камеры не проверяется на null | Падение при нажатии клавиши фар без привязанной машины |
| `game/tasks/TaskTvCameraMonitor.cpp` | ProcessMessageKeys | gTaskPager не проверяется на null перед RecallLastMessage | Разыменование нуля, если пейджер не создан |
| `game/tasks/TaskTvCameraMonitor.cpp` | ProcessSeaSegment | Не нашёлся "mat_sea0" - вода армится массивом из одного нулевого указателя | ArmWaterDraw получает nullptr-материал |
| `game/tasks/TaskTvCameraMonitor.cpp` | ProcessSeaSegment | Цепочка gTheGame->mCurrentRoom->mRoom->mModule без проверок на null | Разыменование нуля без текущей комнаты |
| `game/tasks/TaskTvCameraMonitor.cpp` | ProcessSeaSegment / FindMaterialInto | Горизонт ищется в ту же необнулённую ячейку, что и вода | Нет "mat_horizon" - горизонт рисуется материалом воды |
| `game/tasks/TaskTvCameraMonitor.cpp` | RoomModuleName | При room == nullptr блок берётся нулевым и разыменовывается | Разыменование нуля |
| `game/tasks/viewer/OrbitCamera.cpp` | OrbitCamera (нормализация mYaw) | `while (!(mYaw >= -pi))` с NaN-углом не завершается | Зависание при NaN в mYaw |
| `game/tasks/viewer/Viewer.cpp` | Viewer::GetCabCameraLocal | Матрица только с yaw и её обратная считаются, но не читаются; наружу всегда mCabViewBasis | Лишние вычисления; задуманная поправка камеры кабины по углам не применяется |
| `game/tasks/viewer/Viewer.cpp` | Viewer::Process (фаза B) | Трёхступенчатый каскад порога автоповтора: вторая и третья ступени в обоих исходах дают 0 | Порог фактически `dt < 0.06 ? 1 : 0`, промежуточные значения не работают |
| `game/tasks/viewer/Viewer.cpp` | Viewer::UpdateDeadUpVector | Путь P3 считает и нормирует ускорение машины в системе кузова, но результат выбрасывается | "Up"-вектор не учитывает ускорение (сам gDeadUpVector никто не читает) |
| `game/tasks/viewer/ViewerSounds.cpp` | ViewerSounds::Init | Фолбэк mPss1 перевёрнут: подмена на "pss2Sound" при удачном поиске "pssSound" | mPss1 = pss2Sound, когда pssSound есть, и nullptr, когда его нет |

## Ядро приложения

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `core/DoubleLinkedNode.cpp` | DoubleLinkedNode::ReadChainFromFile | ReadShortFromFile расширяет знак, маркер 0xFFFE приходит как -2 и не совпадает с kChainMarker | чтение цепочки из файла от WriteChainToFile всегда кончается "Illegal format" и exit(0) |
| `core/GameApp.cpp` | DrawDebugInfo | съёмка последовательности (F7DIR) не проверяет mRootScreen | разыменование нуля без корневого экрана |
| `core/GameApp.cpp` | GameApp::OnIdle | в ветке выхода mFrameEnabled не восстанавливается | безобидно: следующий OnIdle только выставляет gAppIsIdle |
| `core/GameApp.cpp` | GameApp::ProcessInputEvents | двойной щелчок левой кнопкой обрабатывается клавиатурной веткой | двойной щелчок не доходит до экрана как мышиное событие |
| `core/GameApp.cpp` | GameApp::ProcessInputEvents | если mSuppressInputPump взвести внутри обработки события, ringEmpty остаётся 0 | бесконечный цикл на одном и том же событии |
| `core/GameApp.cpp` | GameApp::ProcessInputEvents | сглаженная координата мыши усекается до int16 без клампа | переполнение координаты при больших значениях |
| `core/GameApp.cpp` | GameApp::QueuePendingRemove | при переполнении кольца из 10 элементов запись пропускается | объект не удаляется (утечка) |
| `core/GameApp.cpp` | GameApp::RemoveSprite | при удалении хвоста списка mScreenListTail = mNext удаляемого (nullptr), а не mPrev | хвост списка теряется, GetElementOnCoords перестаёт видеть оставшиеся элементы |
| `core/GameApp.cpp` | GameApp::RenderScreenElements | unkTime меряется между двумя соседними вызовами таймера | поле статистики всегда около нуля, бесполезно |
| `core/InstallType.cpp` | IsHardTruckExe | для htruck2.exe открывается htruck.map | символы берутся не из того .map (отладочный путь, в поставке мёртв) |
| `core/InstallType.cpp` | IsHardTruckExe | при несвежем .map файл не закрывается, обнуляются только два из трёх IP_BEGIN | утечка FILE (отладочный путь, в поставке мёртв) |
| `core/Log.cpp` | GetTime | при month вне 1..12 строка mon не инициализируется | мусор в строке времени лога |
| `core/Log.cpp` | WriteLogError | после delete[] gLogErrorText указатель не обнуляется | висячий указатель; безвредно, дальше выход из игры |

## Погода

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/weather/BlockParticleBatch.h` | BlockParticleBatch::PushVertex | При mVertexCount == mMaxVertices вершина молча отбрасывается | Последний треугольник кадра может остаться недоделанным (мусор в отрисовке) |
| `game/weather/TaskRain.cpp` | TaskRain::TaskRain | Материал дождя не проверяется на null | Падение при отсутствии материала |
| `game/weather/TaskSnow.cpp` | TaskSnow::Process | AddNodeToManager(1) зовётся дважды за тик | В расписание ставятся два узла на кадр (лишняя работа планировщика; узлы дедуплицируются по task+tick+mode) |
| `game/weather/TaskSnow.cpp` | TaskSnow::TaskSnow | mColumnHeight меняется 15 -> 30 после того, как эмиттер посчитал базисы, без пересчёта | Базисы снегопада от прежнего масштаба колонны |
| `game/weather/TaskSnow.cpp` | TaskSnow::TaskSnow | Материал на null проверяется только логом, затем всё равно разыменовывается | Падение при отсутствии материала |
| `game/weather/TaskSnow.h` | TaskSnow::mEnabled | Поле пишется конструктором и никем не читается | Выключатель снегопада не работает |
| `game/weather/TaskWeatherAndTime.cpp` | FindKeyBlock (составное имя) | Имя "<префикс><суффикс>" собирается в буфер 32 байта без проверки длины | Длинный префикс переполняет стековый буфер |
| `game/weather/TaskWeatherAndTime.cpp` | SetIllumColorAndWind | Старшие биты gray не маскируются | При яркости > 1 серый перетекает в соседние каналы ARGB |
| `game/weather/TaskWeatherAndTime.cpp` | TaskWeatherAndTime::Process | Включение дождя без проверки mRainKey на null (выключение - с проверкой) | Падение, если ключа дождя нет в модуле |
| `game/weather/TaskWeatherAndTime.cpp` | TaskWeatherAndTime::SetEnv | mThunders разыменовывается без проверки | Падение без задачи грозы |
| `game/weather/TaskWeatherAndTime.cpp` | TaskWeatherAndTime::SetEnv | Лампы солнца и луны разыменовываются без проверки | Падение, если в модуле нет ламп |
| `game/weather/TaskWeatherAndTime.cpp` | TaskWeatherAndTime::TaskWeatherAndTime | Аргумент fon не читается | Фон из аргумента игнорируется |
| `game/weather/TaskWeatherAndTime.cpp` | TaskWeatherAndTime::TaskWeatherAndTime | Имя звука дождя собирается вторым strcpy в смещение 4 вместо strcat | При префиксе дождя не из четырёх букв имя звука неверное |
| `game/weather/WeatherGlobals.h` | TheGame::PreLoadGame | ini EFFECTS/wstart и EFFECTS/timetemp читаются и тут же затираются вычисленными значениями | Ключи wstart и timetemp в ini не действуют |
| `game/weather/WeatherProfiles.cpp` | ParseWeatherRgb | При нехватке токенов GameStrtok отдаёт nullptr, atoi его разыменовывает | Падение на битом weather.ini (меньше трёх чисел в цвете) |

## Scheme

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/scheme/SchemeBigInt.cpp` | SchemeBigInt_ComputeQuotRem | при многолимбовом знаменателе со старшим битом 0x8000 в старшем лимбе остаток получает знак плюс вместо знака числителя | SchemeBigInt_RatioToDouble для отрицательной дроби с таким знаменателем прибавляет дробную часть с неверным знаком |
| `game/scheme/SchemeFilePort.cpp` | SchemeFilePort::SchemeFilePort | при flags == 3 (чтение и запись) оба fopen пишут mFile, дескриптор "wb" перезаписывается | утечка FILE* (на практике порты открываются только на чтение) |
| `game/scheme/SchemeFilePort.cpp` | SchemeFilePort::WriteChar | mFile не проверяется на nullptr | fputc(nullptr) - падение при записи в неоткрывшийся порт (запись зовёт только эвалуатор, в игре не исполняется) |
| `game/scheme/SchemeNumberReader.cpp` | SchemeReader_ParseDecimalDigits | цифра-плейсхолдер '#' (R4RS) съедается без умножения накопителя на радикс | "1##" читается как 1, а не 100 |
| `game/scheme/SchemeNumberReader.cpp` | SchemeReader_ParseNumberTower | в ветке "real - imag i" второй peek берёт индекс 0 вместо 1, а '-' ещё не съеден | короткая форма "real-i" не распознаётся (уходит в ParseReal) |
| `game/scheme/SchemeNumberReader.cpp` | SchemeReader_ParseRadixDigits | буквенная цифра даёт c - 'A' вместо c - 'A' + 10 | #xA читается как 0, #xAB как 1 вместо 171 |
| `game/scheme/SchemePair.h` | SchemePair_Car / SchemePair_Cdr | pair.mObj не проверяется на null | car/cdr от nil - разыменование nullptr (разборщики конфигов используют Checked-варианты) |
| `game/scheme/SchemeReader.cpp` | ReadAtomOrReport | после ошибки разбора символ не съедается, главный цикл перезапускается на нём же | если сообщение об ошибке не завершает процесс - вечный цикл |
| `game/scheme/SchemeReader.cpp` | ScanBlockCommentEnd | закрывающие "&#124;#" не съедаются, хвост уходит в атом-путь | после блок-комментария "&#124;#..." читается как идентификатор (в игровых .sch блок-комментариев нет) |
| `game/scheme/SchemeReader.cpp` | SchemeReader_ReadChar | при несовпадении имени ("#\nope") ридер выходит без consume и без ошибки; EOF внутри имени не проверяется | зависание разбора на битом символьном литерале |
| `game/scheme/SchemeReader.cpp` | SchemeReader_ReadString | EOF внутри строкового литерала не проверяется | незакрытая строка в конфиге - бесконечный цикл с ростом строки |
| `game/scheme/SchemeReader.cpp` | SchemeReader_ReadVector | EOF внутри #(...) не проверяется | незакрытый вектор - бесконечный цикл |
| `game/scheme/SchemeSymbol.cpp` | SchemeSymbol_NameEquals | имя пустого символа (nullptr) передаётся в CompareNoCase | разыменование nullptr; в конфигах символы всегда именованные |

## Графика

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `graphics/GfxSurface.cpp` | GfxSurface::ClientToParent | Вычитание mClipRect.left/top 16-битное без клампа | Координаты за пределами int16 оборачиваются |
| `graphics/GfxSurface.cpp` | GfxSurface::GfxSurface(Texture*) | mPitch считается 16-битным умножением с усечением, размер буфера - 32-битным | На текстурах шире 32К шаг строки расходится с буфером |
| `graphics/GfxSurface.cpp` | GfxSurface::SetupViewport | Ширина и высота viewport'а берутся у поверхности, клип уменьшает их только при отрицательном левом/верхнем крае | Viewport окна, выходящего за правый/нижний край родителя, шире видимой области |
| `graphics/Mask.cpp` | Mask::UsePalette | В EXTERNAL-ветке временный буфер конвертации не освобождается | Утечка памяти на каждую конвертацию внешней маски |
| `graphics/MemoryCanvas.cpp` | MemoryCanvas::Line | Буфер поверхности не проверяется на null | Падение при рисовании отрезка в поверхность без буфера |
| `graphics/Renderer.cpp` | Renderer::BlitMask | Маска по id разыменовывается сразу после LogError о неверном id | Падение при неверном id маски |
| `graphics/Screenshot.cpp` | WriteReplayPreviewMvp | Результат CompoundFile::Create не проверяется | Падение, если файл превью не создался |
| `graphics/Texture.cpp` | AdjustBrightness | В ветке brightness >= 0 результат маскируется 0xF000 без сдвига на 12 | Старший ниббл (альфа) 4444-пикселя обнуляется при 0 <= brightness <= 0.99 |
| `graphics/TreeRender.cpp` | DrawGeneratedTree | Для типов дерева 7..15 масштаб и база кроны берутся из шага спайна ствола (остаток стековых слотов оригинала) | Типы 7..15 в данных не встречаются; при появлении крона будет случайного размера |

## Сеть

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `net/InetDataRead.cpp` | InetProcessReceivedGLBL | из сохранения восстанавливается только таблица ГСЧ AI, индексы mInext/mInextp - нет (писатель кладёт вместо mInext ноль) | после загрузки поток gAiRan3 расходится с сохранённым; детерминизм AI после загрузки не сохраняется |
| `net/InetDataRead.cpp` | InetProcessReceivedPLRS | имя новой записи игрока - gPoolFreeListsText (массив голов пулового free-list), а не пустая строка | имя читается пустым, только пока первый байт массива ноль; иначе запись получает мусорное имя до ProcessVehData |
| `net/InetDataRead.cpp` | InetProcessReceivedPRSS | цикл под-блоков записи презента идёт до `body + size - *data != 0`, а не до `>=` | на испорченном сохранении курсор перепрыгивает конец блока и загрузка зависает навсегда |
| `net/InetDataRead.cpp` | InetReadCount, PrintAimsLog в загрузчике | 7-й и 8-й аргументы лога - gPoolFreeListsText вместо пустой строки | мусор в aimsg.log, если пуловый free-list непуст |
| `net/InetDataRead.cpp` | перепривязка игрока по имени | не найденное имя даёт только предупреждение и end() | ссылка на игрока (работник, наниматель, точка маршрута, пойманный засадой) молча теряется |
| `net/InetDataRead.cpp` | разбор записи города | при занятых обоих слотах доски точки заказ молча записывается во второй слот | утечка и потеря предыдущего заказа второго слота |
| `net/MpPlayersData.h` | MpPlayersData::AddPlayer | не проверяет предел в 8 игроков (mNicknames[8], mLoadedFlags[8]) | выход за массивы при 9-м игроке; сейчас защищает только проверка в вызывающем TryToAddPlayerMp |
| `net/NetSyncNode.cpp` | NetSyncNode::Deliver | неизвестный род и индекс переключателя вне границ возвращают 1 (успех) без записи | вызывающий считает доставку успешной; ошибка данных теряется молча |
| `net/NetSyncRegistry.cpp` | NetSyncRegistry::Find и FindTarget | при отрицательном id индекс бакета отрицателен | чтение до начала массива mBuckets |
| `net/NetSyncRegistry.cpp` | NetSyncRegistry::Insert | бакет считается как uint32 % 10, а в Find/FindTarget - как int32 % 10 | узел с отрицательным id кладётся в один бакет, ищется в другом - не находится |
| `net/NetSyncSendList.cpp` | AppendNodeToPacket | callback рода 5 пишет в стековый буфер 0x80 байт без проверки размера | переполнение стека при данных длиннее 0x80 байт |

## Террейн

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/terrain/Terrain.h` | Terrain::SetViewBBox | нижняя граница бокса по Y сравнивается с половиной sizeX вместо sizeY | неверный bbox-гейт при неквадратном патче; на поставляемых данных 3000x3000 не проявляется |
| `game/terrain/TerrainDetailGridLayer.cpp` | TerrainDetailGridLayer::BindMarkers | при отсутствии комнаты room_aa_000/room_tr_000 после ассерта вызывается room->AddBlock по нулевому указателю | падение, если в мире нет комнаты маркеров |
| `game/terrain/TerrainDetailGridLayer.cpp` | TerrainDetailGridLayer::Driver | цикл скрытия маркеров зовёт CreateMarkers, а тот обнуляет mMarkerCount - цикл выходит после первого создания | часть маркеров крутых склонов с прошлого кадра остаётся видимой (коллизия "sharpTerrainTree" висит не там) |
| `game/terrain/TerrainRoam.cpp` | TerrainRoam::Build | при отказе new корневой ячейки выход без освобождения surface и уже созданных ячеек | утечка на пути нехватки памяти |
| `game/terrain/TerrainRoam.cpp` | TerrainRoam::DestroyTriangle | ячейка-лист без родителя не удаляется | утечка ячейки при вырезании корневого треугольника |
| `game/terrain/TerrainRoam.cpp` | TerrainRoam::SplitCell | вершина стека gTerrainSplitStack[70] не сверяется с размером | длинная цепочка base-соседей пишет за массив |
| `game/terrain/TerrainRoam.h` | TerrainRoam::DestroyMeshData | mVertexDataArray, оба SortList и кольцо VertexRec не освобождаются | утечка памяти при каждом сносе террейна (смена уровня) |
| `game/terrain/TerrainRoam.h` | TerrainRoam::RemoveEdge | mCellA не проверяется на null (mCellB проверяется) | падение на ребре без mCellA; по построению mCellA всегда есть |
| `game/terrain/TerrainRoam.h` | TerrainRoam::RemoveUnusedNodes | mark-буфер выделяется malloc и не освобождается | утечка при каждом вызове (SetViewBBox при загрузке модуля) |
| `game/terrain/TerrainSurface.h` | TerrainSurface::EmitTriangle | счётчики mIndexCountA/B не сверяются с ёмкостью буферов 9999 | переполнение индекс-буфера при слишком большом числе треугольников; бюджет 3000 треугольников (9000 индексов) удерживает в пределах |

## Мир

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/world/CollisionQuery.cpp` | FindRoomForSegment | Имя перехода между комнатами копируется без учёта размера приёмника MovingItem::mRoomTransitionName (32 байта) | сейчас ветка не исполняется; при живом переходе - переполнение буфера |
| `game/world/GameModule.cpp` | GameModule::LoadPaletteFromFile | Число цветов чанка PALT не ограничено размером mColors (256) | .plm с PALT длиннее 768 байт пишет за конец палитры |
| `game/world/RoomRoad.cpp` | RoadList::FindNearestRoad | Кодировка "за концом" сравнивается с -1 - mPointCount вместо -1 - (mPointCount - 2) | для дорог из 3+ точек переход на стыкующуюся дорогу у конца не происходит |
| `game/world/RoomRoad.cpp` | RoadList::FindNearestRoad | Фолбэк на первую дорогу без проверки на пустой список | комната без дорог - разыменование NULL |
| `game/world/RoomRoad.h` | RoomRoad / BlockRoom | Дороги комнаты не удаляются: ~BlockRoom освобождает только голову списка | утечка памяти при каждой выгрузке комнат |
| `game/world/RoomRoad.h` | RoomRoad::LinkEndpoints | Число стыковок конца не ограничено размером mStartLinks/mEndLinks (10) | больше 10 стыкующихся дорог - запись за массивы |
| `game/world/WorldLoad.h` | gRacePlayerCallback | Callback создания объекта мира вызывается без проверки на null | падение, если загрузчик получил пустой callback |

## Дороги

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/road/Road.cpp` | FindClosestOnHops | Дорога средних hop'ов не проверяется на nullptr | Hop без дороги - разыменование nullptr |
| `game/road/Road.cpp` | FindClosestOnHops | Одно-hop'овый путь пишет outP безусловно, даже если ranged-поиск ничего не нашёл | Позиция игрока сбрасывается в t=0, vec=0, seg=0 вместо прежней |
| `game/road/Road.cpp` | GetOrientationSmoothedD | Цикл разворачивания угла к опоре не завершается при NaN | Зависание игры при NaN в касательной |
| `game/road/Road.h` | CompareObjectName | text не проверяется на nullptr | nullptr роняет strcmp |
| `game/road/RoadGlobals.h` | FindRoadNodeByName | name не проверяется на nullptr | nullptr роняет strcmp |
| `game/road/dNode.cpp` | dNode::~dNode | mRouteTables не освобождаются в деструкторе | Утечка таблиц маршрутов при каждой выгрузке дорожной сети |
| `game/road/dRoadVecPoly.h` | dRoadVecPoly::AppendVec | push_back в фиксированный массив mCoeffs[24] без проверки ёмкости | Больше 24 коэффициентов - запись за границу массива |

## Файлы и настройки

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `io/FfbEffectInternal.h` | AbsDiff | модуль разности без защиты от INT_MIN | переполнение при крайних значениях параметра эффекта |
| `io/GameFile.h` | ReadShortFromFile / DoubleLinkedNode::ReadChainFromFile | знаковое расширение 16-битного слова, на котором держится проверка маркера | маркер 0xFFFE читается как -2, проверка маркера в ReadChainFromFile опирается на это |
| `io/GameFile.h` | ReadShortFromFile и соседи | при неудачном fread возвращается значение указателя FILE*, а не ошибка | после EOF читается мусор (ловится только проверками маркеров выше) |

## Ввод

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `input/JoyProfile.cpp` | JoyProfile::ReadAll | проверка "nums пуст" читает nums[4] - слот за пределами прочитанных значений | проверка смотрит неинициализированный элемент массива |
| `input/JoyProfile.cpp` | JoyProfile::ReadAll | с kUnset сверяется список секций, а не список ключей | проверка всегда проходит, пустая секция kmjin.ini не отсекается |

## Звук

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `audio/Sound.cpp` | DeinitSoundFiles | после delete[] gSoundFiles указатель не зануляется | висячий указатель при обращении к gSoundFiles после сноса звука |
| `audio/Sound.cpp` | UpdateSkidSound2D | панорама, выставленная SoundPlay2D, сразу перезаписывается UpdateSoundVoice(v, v, 0) | звук заноса всегда моно, панорама не слышна |

## Игровые данные

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/config/GameCnfLoad.cpp` | LoadGameCnf / ParseAiPopulationEntry | Секция `(dumb N)` game.cnf не читается; слот dumb в gAiTypeCounts берётся из gDumbPlayerCount, который никто не пишет | Численность dumb-машин из конфига игнорируется |

## Математика

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `math/BoundSphere.h` | BoundSphere::MergeBoundingSphere | объединение по двум крайним точкам вдоль линии центров не учитывает вложенность и совпадающие центры | если other внутри this, сфера сжимается и смещается (часть объёма выпадает); при совпадающих центрах радиус теряется - возможен ложный culling |

## Реестр объектов

| Файл | Функция | Что не так | Последствие |
|---|---|---|---|
| `game/vrstate/ModuleRegistry.cpp` | ModuleRegistry::GetById | Граница класса проверяется как > 400 вместо >= 400 | id 400xxx читает mClassBlocks[400] - первое слово mBuckets, трактуемое как блок класса |
