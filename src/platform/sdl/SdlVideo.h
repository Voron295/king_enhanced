#pragma once

namespace platform {

// Видеоподсистема SDL для окна и мониторов: поднимается при первом обращении
// и живёт до конца процесса. false - SDL отказал
bool EnsureSdlVideo();

} // namespace platform
