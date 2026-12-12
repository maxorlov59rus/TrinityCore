# Housing: перенос схем и ядра

Основа: RoleplayCore (housing), наш билд 12.1.5.70961.
Порядок: схемы → менеджеры → карты → сущности → пакеты → handler → скрипты.

## characters (19 таблиц)

- [ ] DDL аккаунта: `account_housing_blueprint`, `account_housing_room`, `account_housing_house_type`
- [ ] DDL персонажа: `character_housing`, `character_housing_catalog`, `character_housing_decor`
- [ ] DDL персонажа: `character_housing_fixtures`, `character_housing_rooms`, `character_housing_ignored_neighborhood`
- [ ] DDL района: `neighborhoods`, `neighborhood_members`, `neighborhood_invites`
- [ ] DDL района: `neighborhood_charters`, `neighborhood_charter_signatures`
- [ ] DDL инициатив: `neighborhood_initiatives`, `neighborhood_initiative_contributions`
- [ ] DDL инициатив: `neighborhood_initiative_milestones`, `_reward_claims`, `_task_progress`
- [ ] Индексы по `character_guid` / `neighborhood_id`
- [ ] Прогнать дефолтные INSERT-ы, сверить `COUNT(*)` по каждой таблице

## world

- [ ] Спавны районов 2735 / 2736 (GUID 50000000–59999999)
- [ ] Проверить коллизии GUID с `creature` / `gameobject`
- [ ] Применить точечные `UPDATE` из конца файла
- [ ] Участки видны: спавны + `worldstate`

## hotfixes (дополнить до 53)

- [ ] Dye: `dye_color`, `dye_color_locale`, `dye_color_category`, `dye_color_category_locale`
- [ ] Exterior: `exterior_component`, `_locale`, `_exit_point`, `_group`, `_group_x_hook`
- [ ] Exterior: `_hook`, `_type`, `_type_locale`, `_x_group`
- [ ] House/rooms: `house`, `room_component`, `room_component_option`, `room_component_option_texture`
- [ ] House/rooms: `room_component_texture`, `_locale`, `room_grid_line`, `room_wmo_data`
- [ ] Локали: `house_decor_locale`, `house_room_locale`, `house_theme_locale`
- [ ] Локали: `neighborhood_name_gen_locale`, `initiative_*_locale`
- [ ] Перезапуск: все таблицы читаются, `LoadStores` без ошибок

## auth

- [ ] RBAC 886–891 вставлены и привязаны к группе 192

## HousingMgr (72 КБ)

- [ ] `HousingDefines.h` — типы и enum'ы
- [ ] `HousingMgr.h/.cpp`
- [ ] `HousingBlueprintMgr`, `InitiativeManager`
- [ ] `Neighborhood` / `NeighborhoodMgr`
- [ ] Вырезать зависимости от `RoleplayDatabase` / Lua
- [ ] Инициализация в `World.cpp` после DB2 + конфиг-опции
- [ ] Проверка: старт, в логе «housing loaded N neighborhoods»

## HousingMap (139 КБ + HouseInteriorMap 85 КБ)

- [ ] Правки `Map` / `MapManager` для карт интерьеров
- [ ] Расширить `ObjectGuid` (дом, комната, декор)
- [ ] Расширить `UpdateFields` / `WowCSEntityDefinitions`
- [ ] Перенести `HousingMap`
- [ ] Перенести `HouseInteriorMap`
- [ ] Проверка: вход на карту 2735 без падений

## Сущности

- [ ] `HousingDecorEntity` (+ .h)
- [ ] `HousingMirrorEntity`, `HousingNeighborhoodMirrorEntity`
- [ ] `HousingPlayerHouseEntity`, `HousingRoomEntity`
- [ ] Проверка: один декор виден на участке

## HousingHandler (214 КБ)

- [ ] Перенести `HousingPackets`, `HousingBlueprintPackets`
- [ ] Блок 1: `CMSG_HOUSING_DECOR_*` (place / move / remove / storage)
- [ ] Блок 2: `CMSG_HOUSING_FIXTURE_*`, `CMSG_HOUSING_BLUEPRINT_*`
- [ ] Блок 3: `CMSG_NEIGHBORHOOD_*` (членство, чартеры, инвайты, инициативы)
- [ ] Опкоды: `STATUS_UNHANDLED` → `STATUS_LOGGEDIN` + обработчики
- [ ] `Player` / `Account`: сохранение и загрузка дома, account-wide каталог
- [ ] Проверка: поставить и снять декор, релог сохраняет состояние

## Финал

- [ ] Скрипты: `npc_housing_steward`, `at_housing_plot`, `go_housing_door`
- [ ] Команда `cs_housing` + проверка RBAC
- [ ] Сквозной прогон: чартер → участок → комната → декор → релог
