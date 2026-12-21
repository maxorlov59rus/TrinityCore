# AutoBalance — перенос модуля AzerothCore под Avrora Core (TrinityCore 12.x)
#
# Этап 1 (текущий): ABConfig + вспомогательные заголовки + каркас загрузчика.
# ABUtils.cpp (120 КБ) и хуки (ABAllCreatureScript/ABUnitScript/... ) — следующие итерации.
avrora_add_module(autobalance
  LOADER AddSC_avrora_autobalance
  SOURCES
    src/ABConfig.cpp
    src/ABDataStore.cpp
    src/AB_loader.cpp)
