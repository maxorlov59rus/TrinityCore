# mod-autobalance — план порта под Avrora Core (TrinityCore 12.x)

> Статус: **в работе (этап 1)**: `ABConfig.*` и вспомогательные заголовки перенесены, модуль подключён через `avrora_add_module(autobalance ...)`, цель `avrora-autobalance` собирается (21.12.2026). `ABUtils.cpp` (120 КБ) и хуки (`ABAllCreatureScript`/`ABUnitScript`/… ) — следующие итерации; загрузчик `src/AB_loader.cpp` пока пустой (хуки не зарегистрированы). AC-механизм `DataMap::Base` удалён из заголовков — нужен адаптер хранения для TC 12.x в рамках порта `ABUtils.cpp`.
> Источник: https://github.com/azerothcore/mod-autobalance (GPL — лицензия в репозитории не указана отдельным файлом, проверить перед включением в дистрибутив).

## Что делает модуль

Масштабирует здоровье, урон и количество NPC в подземельях/рейдах под фактический размер группы (соло/малая группа), с настраиваемыми коэффициентами, уровнями и правилами для отдельных карт/боссов.

## Состав исходника AC (для переноса)

| Файл AC | Размер | Назначение | Куда в Avrora Core |
|---|---|---|---|
| `ABUtils.cpp/.h` | ~120 КБ | ядро расчётов и применения множителей | `src/ABUtils.cpp` |
| `ABAllCreatureScript.cpp/.h` | ~74 КБ | хуки существ (OnCreatureAddWorld, урон, лут, опыт и т. п.) | `src/ABCreatureHooks.cpp` |
| `ABUnitScript.cpp/.h` | ~25 КБ | хуки урона/лечения/хила | `src/ABUnitHooks.cpp` |
| `ABPlayerScript.cpp/.h` | ~10 КБ | вход/выход из группы, обновление состояния | `src/ABPlayerHooks.cpp` |
| `ABAllMapScript.cpp/.h` | ~9 КБ | хуки карт/инстансов | `src/ABMapHooks.cpp` |
| `ABGameObjectScript.cpp/.h` | ~6 КБ | сундуки/лут-объекты | `src/ABGameObjectHooks.cpp` |
| `ABCommandScript.cpp/.h` | ~9 КБ | GM-команды | `src/ABCommands.cpp` |
| `ABConfig.cpp/.h` | ~36 КБ | конфиг (AutoBalance.conf.dist) | `src/ABConfig.cpp/.h` |
| `ABScriptMgr.cpp/.h`, `ABModuleScript.*`, `ABGlobalScript.*` | — | регистрация и запуск | `src/ABModule.cpp` |
| `conf/AutoBalance.conf.dist` | ~39 КБ | конфиг | `conf/AutoBalance.conf.dist` |

## Основные различия API AC 3.3.5a → TrinityCore 12.x

1. **Хуки скриптов.** В AC это `AllCreatureScript`, `UnitScript`, `PlayerScript`, `AllMapScript`, `GameObjectScript` с набором `On...` методов; в TC 12.x — `CreatureScript`, `UnitScript`, `PlayerScript`, `AllMapScript`, `GameObjectScript` из `ScriptMgr.h`; сигнатуры и наличие конкретных хуков сверить по `src/server/game/Scripting/ScriptMgr.h` текущей ветки.
2. **Конфигурация.** `sConfigMgr->GetOption<T>("AutoBalance.X", ...)` → TC `sConfigMgr->GetOption<T>("AutoBalance.X", ...)` (проверить заголовок `Config.h` и загрузку `conf/AutoBalance.conf.dist`).
3. **Сущности и формулы.** `Creature::GetHealth()/SetHealth()`, `Unit::GetMaxHealth()`, `CreatureTemplate`, `CreatureBaseStats` — в TC 12.x часть полей вынесена в DB2/hotfixes; перепроверить каждое обращение.
4. **Логирование.** `LOG_INFO("module.autobalance", ...)` → `TC_LOG_INFO("server.loading", ...)` / модульный логгер TC.
5. **Команды.** `ChatCommand`/`Acore::ChatCommands` → `Trinity::ChatCommands` (`Chat.h`, `ChatCommandTable`).
6. **Группы/инстансы.** `Map::GetPlayers()`, `InstanceMap`, `Difficulty` — проверить API 12.x.

## Порядок порта (после K-04)

1. `ABConfig` + `conf/AutoBalance.conf.dist` — компилируемая основа без хуков.
2. `ABUtils` — ядро расчётов (юнит-тесты на формулы без игрового сервера).
3. Хуки существ/юнитов/игроков/карт — по одному, с проверкой сигнатур в `ScriptMgr.h`.
4. Команды GM.
5. Сборка модулем Avrora Module API: `CMakeLists.txt` с `avrora_add_module(autobalance LOADER AddSC_avrora_autobalance SOURCES ...)`.
6. Проверка на подземелье 12.x (вход соло/группой), фиксация в README AvroraCore.

## Блокер этапа 2 (ABUtils.cpp + хуки): CustomData / DataMap

**Решение принято (21.12.2026): вариант 1 — внешний реестр в модуле** (ядро TC не меняем). Реализован `ABDataStore` (`src/ABDataStore.h/.cpp`): потокобезопасные реестры `ObjectGuid -> AutoBalanceCreatureInfo` и `MapId -> AutoBalanceMapInfo` (Get/Erase/Clear). При порте `ABUtils.cpp` и хуков обращения `obj->CustomData.GetDefault<T>(...)` / `Erase(...)` заменяются на `ABDataStore::Instance().GetXInfo(...)` / `EraseXInfo(...)`.

Исходник AutoBalance хранит состояние на объектах через AC-механизм `CustomData.GetDefault<T>("...")` / `CustomData.Erase("...")` (`creature->CustomData`, `map->CustomData`, …). В TrinityCore 12.x аналога нет: поля `CustomData` у `Object`/`Creature`/`Map` отсутствуют. Перед портом `ABUtils.cpp` и хуков нужно выбрать один из вариантов:

1. **Внешний реестр в модуле** (рекомендуется): `std::unordered_map<ObjectGuid, AutoBalanceCreatureInfo>`, `std::unordered_map<uint32 /*MapId*/, AutoBalanceMapInfo>` с очисткой в `OnCreatureRemoveFromMap`/`OnMapDestroy` — без изменений ядра, но требует аккуратной работы с потоками и временем жизни.
2. **Добавить `CustomData` в ядро TC** (`Object`, `Map`) — плюс: исходник AC переносится почти как есть; минус: инвазивное изменение ядра, конфликты при sync с upstream.

## Риски

- Размер модуля ~260 КБ C++ — порт итеративный, не однодневный.
- Лицензия не указана в исходном репозитории — юридическая проверка до публикации сборки.
