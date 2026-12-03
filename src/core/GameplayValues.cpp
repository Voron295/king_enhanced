#include "core/GameplayValues.h"

#include "audio/AudioSettings.h"
#include "game/ai/CareerSettings.h"
#include "game/effects/EffectsUserSettings.h"
#include "game/tasks/viewer/CameraSettings.h"
#include "game/vehicle/TrafficSettings.h"

#include <array>

namespace {

constexpr GameplayRow NumberRow(double GameplayValues::*number, double* (*live)(), float low, float high, const char* label, const char* tip, const char* labelEn, const char* tipEn) {
    return {number, nullptr, live, nullptr, label, tip, labelEn, tipEn, low, high};
}

constexpr GameplayRow FlagRow(bool GameplayValues::*flag, bool* (*live)(), const char* label, const char* tip, const char* labelEn, const char* tipEn) {
    return {nullptr, flag, nullptr, live, label, tip, labelEn, tipEn, 0.0f, 0.0f};
}

// Строки вкладки в порядке показа: сначала ползунки камеры, затем флажки, ползунок плотности трафика
// стоит среди флажков
constexpr auto kRows = std::to_array<GameplayRow>({
    NumberRow(&GameplayValues::chaseSmoothing, [] { return &gCameraSettings.chaseSmoothing; }, 0.0f, 0.95f, "Отставание камеры", "Насколько внешняя камера отстаёт от машины: 0 - жёстко за машиной, больше - плавнее и дальше. В оригинале 0.85", "Camera lag", "How far the chase camera lags behind the vehicle: 0 - rigidly behind, more - smoother and farther. Original: 0.85"),
    NumberRow(&GameplayValues::chaseRotateSpeed, [] { return &gCameraSettings.chaseRotateSpeed; }, 0.1f, 3.0f, "Поворот камеры", "Скорость поворота внешней камеры клавишами, радиан в секунду. В оригинале 1.05 (60 градусов в секунду)", "Camera turn", "Chase camera turn speed with keys, radians per second. Original: 1.05 (60 degrees per second)"),
    FlagRow(&GameplayValues::highCabinEye, [] { return &gCameraSettings.highCabinEye; }, "Глаз в высокой кабине на месте водителя", "У высоких кабин вид из кабины - с высоты водителя из техданных машины. Выключено - как в оригинале: глаз опущен до 1 м ниже, вид слишком низкий", "Driver eye height in tall cabs", "In tall cabs the cab view is at the driver eye height from vehicle data. Off - as in the original: the eye is lowered by up to 1 m"),
    FlagRow(&GameplayValues::cabZoom, [] { return &gCameraSettings.cabZoom; }, "Зум в кабине приближает и саму кабину", "Клавиши зума в кабине (Home и End) приближают и отдаляют кабину вместе с миром за стеклом, пределы шире. Выключено - как в оригинале: зум меняет только мир за стеклом", "Cab zoom also zooms the cab", "Zoom keys in the cab (Home and End) zoom the cab together with the world outside, with wider limits. Off - as in the original: zoom changes only the world outside"),
    FlagRow(&GameplayValues::earlyTraffic, [] { return &gTrafficSettings.earlyDetail; }, "Трафик переходит на полную физику с 150 м", "Машины трафика переходят на полную физику в 150 м от игрока, а не в 80 м, как в оригинале: переход не виден, машины меньше дёргаются и реже едут задом", "Traffic switches to full physics at 150 m", "Traffic vehicles switch to full physics 150 m from the player instead of 80 m as in the original: the switch is out of sight, less jerking and reversing"),
    FlagRow(&GameplayValues::trailerFraming, [] { return &gCameraSettings.trailerFraming; }, "Камера охватывает автопоезд", "С полуприцепом внешняя камера отходит за его конец и поднимается над крышей: дорогу впереди видно поверх прицепа. Выключено - как в оригинале: камера над серединой прицепа", "Chase camera frames the whole rig", "With a semitrailer the chase camera moves back past its end and rises over its roof: the road ahead shows over the trailer. Off - as in the original: the camera sits over the middle of the trailer"),
    NumberRow(&GameplayValues::trafficDensity, [] { return &gTrafficSettings.density; }, TrafficSettings::kMinDensity, TrafficSettings::kMaxDensity, "Плотность трафика", "Во сколько раз больше попутных машин может ездить вокруг игрока и во сколько раз чаще они появляются. 1 - как в оригинале. Частота появления меняется со следующей загрузки игры", "Traffic density", "How many times more traffic vehicles may drive around the player and how many times more often they appear. 1 - as in the original. The spawn rate changes from the next game load"),
    FlagRow(&GameplayValues::licenceMovieOnce, [] { return &gCareerSettings.licenceMovieOnce; }, "Ролик о лицензиях один раз", "Ролик, который идёт, когда за победу в соревновании выдают лицензии, показывается только в первый раз за прохождение. Выключено - как в оригинале: при каждой выдаче, с паузой на перезагрузку сцены после него", "Licence movie only once", "The movie played when a competition win grants licences is shown only the first time in a playthrough. Off - as in the original: at every grant, with a pause to reload the scene after it"),
    FlagRow(&GameplayValues::tyreSmoke, [] { return &gEffectsUserSettings.tyreSmoke; }, "Дым из-под шин при заносе и буксовании", "Шины дымят, когда колесо скользит по асфальту: в заносе, при развороте на месте, при пробуксовке и блокировке. Выключено - как в оригинале: дым только у передних колёс при нажатом на ходу тормозе, скользят они или нет", "Tyre smoke in slides and wheelspin", "Tyres smoke when a wheel slides on asphalt: in a slide, a donut, wheelspin or a locked wheel. Off - as in the original: smoke only at the front wheels while braking on the move, sliding or not"),
});

constexpr auto kAudioRows = std::to_array<GameplayRow>({
    FlagRow(&GameplayValues::softPan, [] { return &gAudioSettings.softPan; }, "Мягкая панорама", "Звук сбоку слышен обоими ушами, дальним - тише (на 10 дБ, когда звук ровно сбоку), и плавно переходит из стороны в сторону. Выключено - как в оригинале: всё, что дальше 45 градусов от направления взгляда, звучит только в одном ухе", "Soft panning", "A sound from the side is heard by both ears, the far one quieter (10 dB when the sound is straight to the side), and moves smoothly from side to side. Off - as in the original: anything more than 45 degrees off the view direction plays in one ear only"),
    FlagRow(&GameplayValues::doppler, [] { return &gAudioSettings.doppler; }, "Эффект Доплера", "Двигатели и гудки проезжающих машин звучат выше, пока машина приближается, и ниже, когда она удаляется. Выключено - как в оригинале: высота звука не меняется", "Doppler effect", "Engines and horns of passing vehicles sound higher while the vehicle approaches and lower as it moves away. Off - as in the original: the pitch does not change"),
    FlagRow(&GameplayValues::engineLoad, [] { return &gAudioSettings.engineLoad; }, "Двигатели чужих машин по нагрузке", "Чужая машина на холостых звучит тише и ниже, под нагрузкой - громче и выше. Выключено - как в оригинале: каждая чужая машина звучит на полной громкости и одной высоте, стоящая в пробке тоже", "Other cars' engines follow load", "A car idling sounds quieter and lower, under load louder and higher. Off - as in the original: every other car sounds at full volume and one pitch, even one standing in a jam"),
    FlagRow(&GameplayValues::sirenPerCar, [] { return &gAudioSettings.sirenPerCar; }, "Сирена у каждой полицейской машины", "Каждая полицейская машина с включённой сиреной слышна со своего места. Выключено - как в оригинале: у машин одной модели одна сирена на всех, и слышна только та машина, что нарисована последней", "A siren for every police car", "Every police car with its siren on is heard from where it is. Off - as in the original: cars of one model share one siren, and only the car drawn last is heard"),
    FlagRow(&GameplayValues::reverb, [] { return &gAudioSettings.reverb; }, "Эхо в тоннелях и на улицах", "В тоннеле двигатель, гудок и удары звучат с долгим эхом, на улице между домами, в выемке и под мостом - с коротким. Голоса по рации, приборы кабины и погода эха не дают. Выключено - как в оригинале: звук везде одинаковый", "Echo in tunnels and streets", "In a tunnel the engine, horn and crashes ring with a long echo; between houses, in a cutting and under a bridge with a short one. Radio voices, cab and weather sounds have no echo. Off - as in the original: everything sounds the same everywhere"),
    NumberRow(&GameplayValues::ambience, [] { return &gAudioSettings.ambience; }, 0.0f, 1.0f, "Гроза, дождь, ветер, море", "Доля громкости грома, дождя, ветра и прибоя: 0.5 - вдвое тише (на 6 дБ), двигатели в грозу и у моря слышны. 1 - как в оригинале: гром и прибой заглушают всё", "Storm, rain, wind, sea", "Share of the thunder, rain, wind and surf volume: 0.5 - half as loud (6 dB), engines can be heard in a storm and by the sea. 1 - as in the original: thunder and surf drown everything"),
    NumberRow(&GameplayValues::sirenFade, [] { return &gAudioSettings.sirenFade; }, 0.0f, static_cast<float>(AudioSettings::kMaxSirenFade), "Затихание сирены, с", "За сколько секунд затихает сирена, когда полицейская машина её выключает или пропадает из виду. 0 - как в оригинале: сирена обрывается сразу", "Siren fade, s", "How many seconds a siren takes to die away when the police car switches it off or drops out of view. 0 - as in the original: the siren stops at once"),
    NumberRow(&GameplayValues::hornTail, [] { return &gAudioSettings.hornTail; }, 0.0f, static_cast<float>(AudioSettings::kMaxHornTail), "Гудок после затора, с", "Сколько секунд чужая машина продолжает сигналить после того, как путь перед ней освободился; последние 0.2 с гудок затихает. 0 - как в оригинале: гудок обрывается в тот же миг", "Horn after a jam, s", "How many seconds another vehicle keeps honking after the way ahead of it has cleared; the last 0.2 s the horn dies away. 0 - as in the original: the horn stops at once"),
});

// Кнопки сброса камеры стоят под первыми двумя ползунками и сбрасывают именно их
static_assert(kRows[0].number == &GameplayValues::chaseSmoothing && kRows[1].number == &GameplayValues::chaseRotateSpeed && kRows[2].flag);

} // namespace

std::span<const GameplayRow> GameplayRows() {
    return kRows;
}

std::span<const GameplayRow> AudioRows() {
    return kAudioRows;
}

GameplayValues GameplayValues::Current() {
    GameplayValues values;
    for (const auto rows : {GameplayRows(), AudioRows()}) {
        for (const GameplayRow& row : rows) {
            if (row.number) {
                values.*row.number = *row.liveNumber();
            } else {
                values.*row.flag = *row.liveFlag();
            }
        }
    }
    return values;
}

void GameplayValues::Apply() const {
    for (const auto rows : {GameplayRows(), AudioRows()}) {
        for (const GameplayRow& row : rows) {
            if (row.number) {
                *row.liveNumber() = this->*row.number;
            } else {
                *row.liveFlag() = this->*row.flag;
            }
        }
    }
}
