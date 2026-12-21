# Матрица хуков AutoBalance (AC) → TrinityCore 12.x / Avrora AC Compatibility Layer

Дата: 21.12.2026. Источник AC: `azerothcore/mod-autobalance` (ветка master на 21.12.2026).
Цель: минимальный набор AC-совместимых хуков (ACL, `modules/compat/`) для переноса AutoBalance без переписывания исходников.

Обозначения решения:
- **Мост** — реализуется адаптером ACL поверх существующего хука TC 12.x (ядро не меняется).
- **Хук ядра** — прямого аналога в TC 12.x нет; добавляем вызов в Avrora Core (небольшой патч + ADR).

| # | AC-класс / хук | Что делает в AutoBalance | Аналог в TC 12.x (`ScriptMgr.h`) | Решение |
|---|---|---|---|---|
| 1 | `AllCreatureScript::OnCreatureAddWorld(Creature*, bool)` | инициализация состояния существа, добавление в список карты | нет виртуального хука | **Хук ядра**: вызов из `Creature::AddToWorld` (или ближайшей точки TC) |
| 2 | `AllCreatureScript::OnCreatureRemoveWorld(Creature*)` | очистка состояния/списков | нет | **Хук ядра**: вызов из `Creature::RemoveFromWorld` |
| 3 | `AllCreatureScript::OnBeforeCreatureSelectLevel(Creature*, uint8&, uint8)` | правка уровня до выбора | нет | **Хук ядра**: в `Creature::SelectLevel` (до применения) |
| 4 | `AllCreatureScript::OnCreatureSelectLevel(Creature*, uint8)` | пост-обработка выбранного уровня | нет (`OnLevelChanged` есть только у PlayerScript) | **Хук ядра**: там же после применения |
| 5 | `AllCreatureScript::OnAllCreatureUpdate(Creature*, uint32)` | периодическое обновление состояния | нет (есть `CreatureScript::OnUpdate`? в списке виртуальных `OnUpdate` есть, но у `WorldScript`/`CreatureScript` — проверить принадлежность) | **Мост** через `CreatureScript::OnUpdate` / **хук ядра**, если нужен вызов для всех существ без регистрации CreatureScript |
| 6 | `AllMapScript::OnPlayerEnterAll(Map*, Player*)` | пересчёт состава группы, включение карты | `PlayerScript::OnPlayerEnter`/`OnMapChanged`, `MapScript::OnPlayerEnter` | **Мост**: адаптер `PlayerScript` → вызов всех `AllMapScript` |
| 7 | `AllMapScript::OnPlayerLeaveAll(Map*, Player*)` | пересчёт при выходе | `PlayerScript::OnPlayerLeave`/`OnMapChanged` | **Мост** |
| 8 | `AllGameObjectScript::OnGameObjectModifyHealth(GameObject*, Unit*, int32&, bool)` | масштабирование урона по объектам | нет прямого виртуального хука | **Хук ядра** в `GameObject::ModifyHealth` |
| 9 | `GlobalScript::OnAfterUpdateEncounterState(InstanceMap*, Difficulty, EncounterState, BossBoundaryData*)` | реакция на смену состояния энкаунтера | нет (`InstanceScript`/`MapScript` — другие точки) | **Хук ядра** в `InstanceScript::UpdateEncounterState` / `Map::UpdateEncounterState` |
| 10 | `PlayerScript::OnPlayerBeforeLootMoney(Player*, Loot*, uint32&)` | модификация денег с добычи | нет | **Хук ядра** в `Player::SendLoot`/`Loot::GenerateMoneyLoot` (уточнить точку) |
| 11 | `PlayerScript::OnPlayerEnterCombat(Player*, Unit*)` | пересчёт множителей в бою | нет (`OnCastItemCombatSpell` не то) | **Хук ядра** в `Player::SetInCombatWith`/`Unit::SetInCombat` |
| 12 | `PlayerScript::OnPlayerLeaveCombat(Player*)` | пересчёт после боя | нет | **Хук ядра** в `Player::CombatStop` |
| 13 | `PlayerScript::OnPlayerGiveXP(Player*, uint32&, Unit*, uint8)` | модификатор опыта | `PlayerScript::OnGiveXP` (есть `OnGiveXP`) | **Мост** (сверить сигнатуру) |
| 14 | `PlayerScript::OnPlayerLevelChanged(Player*, uint8, uint8)` | пересчёт при смене уровня | `PlayerScript::OnLevelChanged` | **Мост** |
| 15 | `PlayerScript::OnPlayerLogin(Player*)` | инициализация при входе | `PlayerScript::OnLogin` | **Мост** |
| 16 | `UnitScript::OnAuraApply(Unit*, Aura*)` | контроль аур (CC, HP-спеллы) | нет (`OnSpellCast` — другая точка; проверить наличие `OnAuraApply` в `UnitScript`) | **Хук ядра** в `Unit::AddAura` (после применения ауры) |
| 17 | `WorldScript::OnBeforeConfigLoad(bool reload)` | чтение конфигурации | `WorldScript::OnConfigLoad(bool reload)` | **Мост** (учесть различие момента вызова) |
| 18 | `CommandScript` (`ChatCommand`: `.ab ...`) | GM-команды | `CommandScript` + `Trinity::ChatCommands` | **Порт синтаксиса** (таблица команд TC), без хука ядра |
| 19 | `ModuleScript` / `ABScriptMgr` (`OnAfterDefaultMultiplier`, `OnBeforeModifyAttributes`, `OnBeforeUpdateStats`) | внутренние хуки AutoBalance для других модулей | — (это API самого модуля, не TC) | **Порт как есть** внутри модуля (от `ScriptMgr` TC не зависит) |
| 20 | `DataMap::Base` / `CustomData` | хранение `AutoBalanceCreatureInfo` и `AutoBalanceMapInfo` | нет | **Решено**: внешний реестр `ABDataStore` (вариант 1); либо ACL-фасад `CustomData` поверх него |

## Итог инвентаризации

- Всего уникальных хуков AutoBalance: **17** + команды + внутренний `ABScriptMgr`.
- **Мостом через существующие хуки TC 12.x** закрываются: 6–7 (`OnPlayerEnterAll/LeaveAll`, `OnGiveXP`, `OnLevelChanged`, `OnLogin`, `OnBeforeConfigLoad`, частично `OnAllCreatureUpdate`).
- **Требуют точек вызова в ядре Avrora Core:** ~10 (`OnCreatureAddWorld`, `OnCreatureRemoveWorld`, `OnBeforeCreatureSelectLevel`, `OnCreatureSelectLevel`, `OnGameObjectModifyHealth`, `OnAfterUpdateEncounterState`, `OnPlayerBeforeLootMoney`, `OnPlayerEnterCombat`, `OnPlayerLeaveCombat`, `OnAuraApply`).
- **Порт без хуков ядра:** `CommandScript` (синтаксис команд), `ABScriptMgr` (внутренний API модуля), `DataMap` → `ABDataStore`.

## Следующий шаг

1. Реализовать в `modules/compat/` ACL-заголовок (`AvroraAcCompat.h`): AC-базовые классы (`AllCreatureScript`, `AllMapScript`, `AllGameObjectScript`, `GlobalScript`, `WorldScript`, `PlayerScript`, `UnitScript`, `CommandScript`) с адаптерами поверх TC-хуков (мосты из таблицы) и точками вызова для «хуков ядра».
2. Внести ~10 точек вызова хуков в ядро Avrora Core (отдельный коммит, с записью ADR-14 «ACL: точки вызова AC-хуков в ядре»).
3. После этого перенести `ABUtils.cpp` + файлы хуков AutoBalance с заменой `CustomData` на `ABDataStore` и регистрацией в `AB_loader.cpp`.
