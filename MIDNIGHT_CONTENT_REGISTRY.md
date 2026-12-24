# Реестр контента Midnight (12.x)

Цель: собирать и переносить контент Midnight полностью — NPC, спавны, AI/скрипты, SQL/DB2, механики, триггеры, боевые способности, поведение, фазы, ролики/кинематики — и закрывать пункты по одному с проверкой сборки, БД и игры.

Статусы:
- `[ ]` — не реализовано
- `[~]` — реализовано частично
- `[x]` — реализовано и проверено

## Источники

- Wowhead: https://www.wowhead.com/ru/zones/midnight/scenarios
- Wowhead: https://www.wowhead.com/zones/midnight/scenarios
- Wowhead: https://www.wowhead.com/ru/zones/instances/scenarios
- Репозитории 43–51: Belitharian/TrinityCore, ketsmen/TrinityCore, aquadeus/TrinityCore, coreretail6/TrinityCore, yulee1982/TrinityCore, KamiliaBlow/RoleplayCore, thomasjteachey/TrinityCore112, stevebone/StefalWoW, Naddley/TrinityCore
- TrinityCore/TrinityCore, TrinityCore Wiki, warcraftdb.info

## Сценарии Midnight (Wowhead, 33 записи)

| Статус | ID | Название | Уровень | Тип |
|---|---|---|---|---|
| [~] | 16913 | Лабиринт Киндо'джана | 80–90 | Сценарий |
| [~] | 16542 | Площадь Паргелия | 80–90 | Сценарий |
| [ ] | 16987 | Ядоносные глубины | 80–90 | Сценарий |
| [ ] | 16545 | Общая Беда | 80–90 | Сценарий |
| [ ] | 16595 | Залив воспоминаний | 80–90 | Сценарий |
| [ ] | 16642 | Катакомбы тьмы | 80–90 | Сценарий |
| [ ] | 16594 | Анклав Теней | 80–90 | Сценарий |
| [ ] | 16981 | Арена Славы | 80–90 | Сценарий |
| [ ] | 16548 | Грызальня | 80–90 | Сценарий |
| [ ] | 16980 | Остров Дряздор | 80–90 | Сценарий |
| [ ] | 16549 | Форпост Темной Стражи | 80–90 | Сценарий |
| [ ] | 16918 | Вершина Хиджала | — | Сценарий |
| [ ] | 16592 | Святилище Солнцеубийцы | 80–90 | Сценарий |
| [ ] | 16927 | Остров Терамор | — | Сценарий |
| [ ] | 16557 | Сумеречные склепы | 80–90 | Сценарий |
| [ ] | 16596 | Пик мучений | 80–90 | Сценарий |
| [ ] | 16796 | Место проведения ритуала | 80–90 | Сценарий |
| [ ] | 16556 | Атал'Аман | 80–90 | Сценарий |
| [ ] | 16939 | Место проведения ритуала | 80–90 | Сценарий |
| [ ] | 16938 | Руины Терамора | — | Сценарий |
| [ ] | 16770 | Зул'Аман | 80–90 | Сценарий |
| [ ] | 16989 | Проклятая вещица | — | Сценарий |
| [ ] | 16311 | Луносвет | 90 | Сценарий |
| [ ] | 16773 | Луносвет | — | Сценарий |
| [ ] | 16312 | Леса Вечной Песни | 90 | Сценарий |
| [ ] | 16917 | Великое море | — | Сценарий |
| [ ] | 16948 | Луносвет | 1–90 | Сценарий |
| [ ] | 16949 | Леса Вечной Песни | 80–83 | Сценарий |
| [ ] | 16947 | Великое море | 80–83 | Сценарий |
| [ ] | 16686 | Луносвет, охота за объектами | 1–90 | Сценарий |
| [ ] | 16310 | Остров Кель'Данас | 90 | Сценарий |
| [ ] | 16748 | Окраины ритуального капища | 90 | Сценарий |
| [ ] | 16944 | Луносвет | 90 | Сценарий |

## Зоны, подземелья и рейды Midnight

Индексация репозиториев 43–51 (локальные `pullforks`-ветки и удалённые ветки):

| Репозиторий | Ветка/коммит | Найдено Midnight-файлов | Новых относительно HEAD |
|---|---|---|---|
| Belitharian/TrinityCore | `6585c6719b` (16.12.2026) | 18 | 0 |
| KamiliaBlow/RoleplayCore | `e83b0bcc5b` (19.12.2026) | 18 | 0 |
| Naddley/TrinityCore | `c6b2451dda` (19.12.2026) | 18 | 0 |
| aquadeus/TrinityCore | `861b2dd9ae` (07.11.2026) | 18 | 0 |
| stevebone/StefalWoW | `a73ecf85f8` (14.12.2026) | 23 | 5 SQL |
| thomasjteachey/TrinityCore112 | `e8fb028e4e` (31.03.2026) | 9 | 2 (не Midnight, AzerothCore WotLK) |
| yulee1982/TrinityCore | `88d3e9a9f2` (17.12.2026) | 18 | 0 |
| ketsmen/TrinityCore, coreretail6/TrinityCore | удалённый `master` `e9ad13b342` | — | новых Midnight-веток нет |

Новые файлы `stevebone/StefalWoW`:
- `sql/custom/world/World/EasternKingdoms/EversongWoodsBC/EversongWoodsBC_Main.sql`
- `sql/custom/world/World/EasternKingdoms/EversongWoodsMid/EversongWoodsMid_Main.sql`
- `sql/custom/world/World/Midnight/EversongWoods/EversongWoods_ChildrensWeek1.sql`
- `sql/custom/world/World/Midnight/Midnight_PhaseNames.sql`
- `sql/custom/world/World/Midnight/Silvermoon/SilvermoonMidnight_Main.sql`

Удалённые ветки с Midnight-тематикой: только `aquadeus/TrinityCore` — `dh_void_ray`, `dh_voidblade`, `dh_voidglare_boon` (способности Demon Hunter, не новые зоны/инстансы).

Вывод: репозитории 43–51 не добавляют новых скриптов зон, подземелий или рейдов Midnight; в текущем `HEAD` уже присутствуют 18 Midnight-файлов (`QuelThalas`: Harandar, Murder Row, Silvermoon City; `Karesh`: EcoDome Aldani). Единственный новый материал — 5 custom SQL из `stevebone/StefalWoW` по Eversong Woods и Silvermoon Midnight; их нужно отдельно сверить перед переносом.

## Текущий фокус

Первый пункт: сценарий `16913` — Лабиринт Киндо'джана (80–90) — частично реализован.

### Лабиринт Киндо'джана (16913 / Map 3043)

- `16913` — это `AreaTable`-зона «Лабиринт Киндо'джана» (`121UlaTekLabyrinth`), карта `3043` (`InstanceType = 5`, `MapDifficulty ID 6219`, `DifficultyID 208`).
- Зарегистрированы: `instance_template` → `instance_labyrinth_of_kindojan`, `scenarios` → `map 3043 / difficulty 208 / scenario 3444` (A/H).
- Шаги DB2 (`ScenarioStep`): `3444` — «Сердце Лабиринта» (критерий 232909), «Враг Лабиринта» (232911, Ден'зара), «Душа Лабиринта» (228847, Киндо'джан); также ветки `3678` и `3706`.
- Критерии шагов — `AnyoneTriggerGameEventScenario` (тип 92), game event ID: `106633`, `106672`, `105425`, `106803`.
- В `instance_labyrinth_of_kindojan.cpp` реализованы: `OnUnitDeath` для Ден'зары (`266742`) → `GameEvents::TriggerForPlayer(106672)`, для Киндо'джана (`266500`) → `GameEvents::TriggerForPlayer(105425)` всем игрокам карты.
- В `boss_kindojan.cpp` добавлен `boss_kindojan`: `Mojo Eruption` (`1300491`), `Hash'ey Command` (`1298656`), `Whirling Axes` (`1301203`), `Crushing Blow` (`1299117`), интермиссия через 90 сек с лоа-способностями `1300374`, `1304837`, `1304641`, `1299201`. Сборка `worldserver.exe` с ним прошла успешно.
- В `boss_denzara.cpp` добавлен `boss_denzara`: `Call of Death` (`1292001`), `Ghoulish Globules` (`1292023`), `Storm of Torment` (`1292178`), смерть `1314757`. В `labyrinth_of_kindojan_trash.cpp` добавлены `npc_amani_headhunter` (`1298765`) и `npc_amani_juggernaut` (`1298834`, `1301380`). Скрипты зарегистрированы в `quel_thalas_script_loader.cpp`.
- `2026_12_22_01_world_labyrinth_of_kindojan_creatures.sql`: шаблоны `266500`, `266742`, `267443`, `267520` (фракция 1890, элита), модели `144865`, `131715`, `144041`, `145090`, `creature_template_difficulty` (ContentTuning 4898, difficulty 0/208) и 37 спавнов на карте 3043: Ден'зара — 5, Аманийский охотник за головами — 24, Аманийский исполин — 8. Координаты XY пересчитаны из Wowhead (`UiMap 2647`, `UiMapAssignment`), Z корректируется в `instance_labyrinth_of_kindojan::OnCreatureCreate` через `Map::GetHeight`. SQL применён к `world`.
- Спавн Киндо'джана событийный: `instance_labyrinth_of_kindojan::OnUnitDeath` при смерти Ден'зары вызывает `SpawnKindojan` и ставит `266500` в северную точку зала «Зал говорящего с лоа» (`527.639, 893.29`, ориентир по `UiMap 2647` — ориентир, а не подтверждённые точные XYZ; Z берётся `Map::GetHeight`). По гайдам (method.gg, wow.gg) Киндо'джан стационарно появляется в северной части зала после победы над Ден'зарой; подтверждённых XYZ в публичных базах нет.
- В `instance_labyrinth_of_kindojan.cpp` зарегистрированы 12 `DungeonEncounter` (3526–3556, 3622–3653) через `SetBossNumber`/`LoadDungeonEncounterData`; смерти NPC отмечают `SetBossState(..., DONE)`.
- `2026_12_22_02_world_labyrinth_of_kindojan_encounter_templates.sql`: шаблоны 10 NPC энкаунтеров (`264183`, `264203`, `262930`, `273713`, `272655`, `274331`, `274554`, `275050`, `269822`, `275274`), 20 строк `creature_template_difficulty`, модель `131715` для Джун'алы; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_03_world_labyrinth_of_kindojan_encounter_models.sql`: модель `144835` для Drill Driver `273713`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_04_world_labyrinth_of_kindojan_encounter_models.sql`: модель `146304` для The Undead Trollbunal `272655`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_05_world_labyrinth_of_kindojan_encounter_models.sql`: модель `147716` для Grukk `274331`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_06_world_labyrinth_of_kindojan_encounter_models.sql`: модель `147769` для Treasure Hunter Taltrois `274554`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_07_world_labyrinth_of_kindojan_encounter_models.sql`: модель `148039` для Shadowhunter Jo'din `275050`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_08_world_labyrinth_of_kindojan_encounter_models.sql`: модель `94812` для King of Souls `269822`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_09_world_labyrinth_of_kindojan_encounter_models.sql`: модель `148199` для Cynthra Buttonsmasher `275274`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_10_world_labyrinth_of_kindojan_encounter_models.sql`: модель `141211` для Sullied Revenant `264203`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_11_world_labyrinth_of_kindojan_encounter_models.sql`: модель `142687` для Sha'Kuro `262930`; SQL применён к `world`, запись добавлена в `world.updates`.
- Все 10 NPC энкаунтеров имеют `creature_template_model`.
- `2026_12_22_12_world_labyrinth_of_kindojan_content.sql`: 78 недостающих NPC (77 моделей), 97 шаблонов объектов, 16 416 спавнов NPC и 1 565 спавнов объектов на карте 3043; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_13_world_labyrinth_of_kindojan_loot.sql`: лут-таблицы с Wowhead (`modes: 208`, сложность Normal): `creature_loot_template` — 42 NPC, 1 859 строк; `gameobject_loot_template` — 72 контейнера, 5 044 строки (Entry = 7000000 + object entry); у 72 контейнеров `gameobject_template.type = 3`, `Data1 = chestLoot`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_14_world_labyrinth_of_kindojan_quest_npcs.sql`: 8 шаблонов квестовых/кредитных NPC (`268619`, `273571`, `274915`, `274919`, `274925`, `276206`, `276207`, `277031`) с моделями и difficulty; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_15_world_labyrinth_of_kindojan_quests.sql`: квесты `97241`, `98832`, `98833`, `98834`, `98836`, 9 строк `quest_objectives`, 5 квестов с `quest_poi` (10 строк) и `quest_poi_points`, награды, `creature_queststarter`/`creature_questender`; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_16_world_labyrinth_of_kindojan_abilities.sql`: `creature_template_spell` — 321 строка (329 исходных строк Wowhead `spell:abilities` для 81 NPC, 294 `cat -8` и 35 `cat 0`, после дедупликации и ограничения 8 слотов `MAX_CREATURE_SPELLS`), `smart_scripts` — 167 строк для 60 NPC, `AIName='SmartAI'` для 60 NPC; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_22_17_world_labyrinth_of_kindojan_scripts.sql`: `ScriptName='go_labyrinth_of_kindojan_loa_figurine'` и `Data1=97241` для 5 статуэток лоа (`649924`, `649937`, `649938`, `649939`, `649940`), `ScriptName='npc_labyrinth_of_kindojan_grasping_vine'` для `263722`, строка `game_weather` для зоны `16913`; SQL применён к `world`, запись добавлена в `world.updates`.
- `src/server/scripts/QuelThalas/LabyrinthOfKindojan/labyrinth_of_kindojan_content.cpp`: `go_labyrinth_of_kindojan_loa_figurine` (кредит `268619` по квесту `97241` при использовании каждой статуэтки), `npc_labyrinth_of_kindojan_grasping_vine` (`1289615` при агро, `1290485` при смерти); зарегистрирован в `quel_thalas_script_loader.cpp`; `worldserver.exe` пересобран.
- `2026_12_22_18_world_labyrinth_of_kindojan_graveyard.sql`: точка воскрешения у входа — `world_safe_locs` ID `100210` (MapID `3043`, `939.826, 813.184, 0`, Facing `0`, «12.x Dungeon - Labyrinth of Kindojan - Entrance»), привязка `graveyard_zone` ID `100210` → GhostZone `16913`; SQL применён к `world`, запись добавлена в `world.updates`; в `instance_labyrinth_of_kindojan` добавлен `SetEntranceLocation(100210)`. `worldserver.exe` пересобран.
- `2026_12_22_19_world_labyrinth_of_kindojan_loot_fix.sql`: включены лут-таблицы Лабиринта через `creature_template_difficulty.LootID = Entry` для 42 NPC из SQL 13 и добавлен дроп трёх отсутствовавших NPC (`274331` — 45 строк, `269822` — 4, `275274` — 27); SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_23_00_world_labyrinth_of_kindojan_lfg.sql`: вход через «Поиск подземелий» — `lfg_dungeon_template` dungeonId `3242` (MapID `3043`, DifficultyID `208`, координаты входа `939.826, 813.184, 0`, `requiredItemLevel 0`) и `lfg_dungeon_rewards` (`3242`, `maxLevel 90`, `firstQuestId 94808`, `otherQuestId 94809`); источник — клиентский `LFGDungeons.db2` (ID `3242`, TypeID `1` = LFG_TYPE_DUNGEON); SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_23_01_world_labyrinth_of_kindojan_campaign_start.sql`: `creature_template.npcflag = 2` для `274915`, `248567`, `265173`, `277031`; `creature_queststarter` `(274915, 98832)`; спавны `274915` в Лесах Вечной Песни (map `0`, `8407.012, -3358.474, 61.6949`) и `248567` (Валира) на map `3043` (`976, 811, 0`); клиентские `QuestLineXQuest` (6301 «В Лабиринт», 6221 «Былые грехи») и `CampaignXQuestLine` (кампания 349 «Обещание завтрашнего дня» → линия 6221) уже присутствуют в DB2; SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_23_02_world_labyrinth_of_kindojan_btext_map.sql`: вспомогательная таблица `_kindojan_btext_map` с 9 строками BroadcastText и уровнями достоверности (`confirmed` — 0, `guess` — 4: `303772`, `309236`, `304152`, `305115`; `probable_zone_content` — 5: `304160`, `305248`, `305259`, `305262`, `305271`); SQL применён к `world`, запись добавлена в `world.updates`.
- `2026_12_23_03_world_labyrinth_of_kindojan_btext_reconstructed.sql`: авторская реконструкция расстановки 9 реплик (НЕ подтверждено источниками): 9 строк `creature_text` (спикеры `248567` Валира, `268152` Тень Халаззи, `246409` Зул'джарра, `268237` Лик Акил'зон, `271397` Пламя Джан'алай; `305248`+`305259` — один монолог `GroupID=1`, `ID=0/1`, `Duration=4000`), 4 строки `smart_scripts` (`Talk` по aggro для `248567`, `268152`, `268237`, `271397`); все комментарии начинаются с `kindojan: reconstructed (author)`; `248567` переведён на `AIName='SmartAI'`; в конце файла блок `-- ROLLBACK`; для `246409` (`ScriptName='npc_zuljarra_den'`) вызов `Talk()` из C++ пока не добавлен; SQL применён к `world`, запись добавлена в `world.updates`.
- Не реализовано (нет достоверных данных в источниках): ролики (киноролики/сцены) для Лабиринта Киндо'джана; подтверждённые привязки спикеров/событий реплик.

## Площадь Паргелия (сценарий, map 2953)

- Статус: `[~]` базовый каркас сценария реализован; выбор Story-варианта `3075`/`3100`/`3298` реализован ядром и ожидает клиентской проверки; полный контент (квесты, все NPC/объекты, лут, полный список спавнов) ещё не перенесён.
- Источники и DB2 (12.1.7.71586): `Map` 2953 (`InstanceType 5`, expansion 11), `MapDifficulty` ID 5916 / difficulty `208` (`ContentTuningID 4898`, MaxPlayers 5), `LFGDungeons` ID 3018, `AreaTable` 16542 (`12DelvesDevouringHost01`), `UiMapAssignment` ID 69309 (UiMap 2545).
- Сценарии DB2: базовый `3074` (V01) выбран в `scenarios`; альтернативные Story-варианты `3075` (V02), `3100` (V03), `3298` (V04); `3103` — шаг поражения. `ScenarioStep` + `CriteriaTree` содержат цепочки V01–V04 (включая боссов «Гладий Слаурна» и «Плодящийся ядорожденный»).
- `DungeonEncounter` для map 2953: `3307` Гладий Слаурна, `3398` Эзурит, `3461` Плодящийся ядорожденный, `3537` Ученик Вашника, `3551` Ритуальная колонна.
- `sql/updates/world/master/2026_12_23_04_world_parhelion_plaza_base.sql`: `instance_template` (2953 → `instance_parhelion_plaza`), `scenarios` (2953/208 → 3074), `lfg_dungeon_template` (dungeonId 3018) и `lfg_dungeon_rewards`, модели/сложность для `270824` и `253452`, временная сложность для `246621`, 37 спавнов на map 2953 (`270824` — 15, `253452` — 19, `246621` — 3 в центральной зоне, так как Wowhead не даёт координат); SQL применён к `world`, запись добавлена в `world.updates` (SHA1 `d25ee5a24934916b0c60b19e7fc11cb22c2be699`).
- `src/server/scripts/QuelThalas/ParhelionPlaza/instance_parhelion_plaza.cpp`: `InstanceMapScript` для map 2953, 5 записей `DungeonEncounterData`, завершение состояний по смерти `246621` и `270824`, привязка земли для всех 20 NPC Паргелии (`248290`, `253344`, `253350`, `253452`, `253453`, `253472`, `256299`, `256405`, `259559`, `259561`, `259562`, `259586`, `265977`, `267005`, `267011`, `267044`, `270592`, `270788`, `246621`, `270824`); зарегистрирован в `quel_thalas_script_loader.cpp`; `worldserver.exe` пересобран успешно.
- `sql/updates/world/master/2026_12_23_05_world_parhelion_plaza_spawns.sql`: 19 дополнительных NPC из Wowhead zone 16542 (`parg_npcs.json`), сложность 208 для 20 NPC, 971 спавн на map 2953 (363 `259561`, 175 `259559`, 97 `259562`, 53 `267044`, 52 `270788`, 43 `265977`, 30 `259586`, 29 `248290`, 24 `267011`, 19 `253452`, 15 `270824`, 14 `256405`, 14 `270592`, 11 `267005`, 9 `253350`, 8 `253344`, 6 `253472`, 5 `253453`, 3 `246621`, 1 `256299`), координаты пересчитаны по UiMapAssignment 69309; SQL применён к `world`, запись добавлена в `world.updates` (SHA1 `dd172380eeddce30feca3e96570c5a4b65cbd79f`).
- `sql/updates/world/master/2026_12_23_06_world_parhelion_plaza_abilities_objects.sql`: `creature_template_spell` — 8 строк (207167 для `259559`, `259561`, `259586`, `267011`, `270592`, `270788`; 1289224 и 1303316 для `270824`), SmartAI для `270824` — 2 периодических Cast-строки (Удар гидры, Ядовитые брызги), `gameobject_template` для `561160` (Импровизированное чародейское устройство, displayId 103672) и `629064` (Пилон Бездны, displayId 116620), справочная таблица `_parhelion_plaza_scenarios` с вариантами `3074`/`3075`/`3100`/`3298`, LFG-позиция dungeonId `3018` уточнена до `10920, -4145, 0` (по кластеру NPC входа); SQL применён к `world`, запись добавлена в `world.updates` (SHA1 `457b78a4e03d989ca5b8c4c530887cca8e069998`).
- Проверены внешние источники: Wowhead (новость `381060`, достижения `61725`/`61893`/`61767`, зоны `16211`/`16542`, объекты сундуков `618113`/`618275`/`618287`), MMOBoom, FirinWowGuides, Noob-club. Подтверждено: вход в вылазку — `/way #2424 48.0 41.7` (уточнение в комментарии Wowhead `47.88 41.65`, верхний ярус площади, внешняя карта 2424); три Story-варианта — Bombing Run / Holding the Line / March of the Arcane Brigade; три Крепких сундука — `/way 9.6 50.4` (объект `618275`), `/way 22.4 61.0` (`618113`), `/way 41.11 86.83` (`618287`; координаты Wowhead `40.4..40.5 / 86.9..87.0`).
- `sql/updates/world/master/2026_12_23_07_world_parhelion_plaza_chests.sql` (исторический): ошибочно использовал `618292` для всех спавнов и координаты третьего сундука по `41.6 48.2`; исправлено SQL 09/10.
- `sql/updates/world/master/2026_12_23_08_world_parhelion_plaza_chest_loot.sql` (исторический): временно добавлял лут `1430001` из Лабиринта; отменено SQL 09.
- `sql/updates/world/master/2026_12_23_09_world_parhelion_plaza_chests_fix.sql`: удалены неверные спавны `618292` и лут `1430001`; добавлены реальные объекты: `618275` (`11020.350, -4502.816`), `618113` (`11062.750, -4426.016`), `618287` (`11166.550, -4317.716`); лут-таблицы: `1430002` — предмет `262964` «Загробная надежда» 100%; `1430003` — предметы `263515`, `263517`, `263519`, `263518`, `263516` (21.6471 / 21.0588 / 20.8235 / 20.1176 / 16.3529%); `1430004` — валюта `3316` «Мракозарный мергель», 2 шт., 0.3%; SQL применён, SQL 09/10 зафиксированы в `world.updates` (SHA1 `1515611412e266912a1faaafea556b271d0a2787`).
- `sql/updates/world/master/2026_12_23_10_world_parhelion_plaza_chest_templates.sql`: созданы отсутствовавшие `gameobject_template` `618113`/`618275`/`618287` копированием `618292` с `Data1` → `1430002`/`1430003`/`1430004`; применён, SHA1 `a95c1d7c722e2682e76d2b8339697e82e183db16`.
- `sql/updates/world/master/2026_12_23_11_world_voidstorm_abysslick.sql`: NPC `264213` Abysslick (Voidstorm, Stormarion Citadel): временный статичный спавн до события Stormarion Assault — map `2771`, zoneId/areaId `15458`, координаты `1076, 2119, -130` (из `quest_poi_points` квеста `91700`; ориентир Wowhead `[28.2, 66.0]`); первоначальные шансы лута 36.83%/5.0%. SQL применён, SHA1 `8f3c59cc86479d18f8d9282096ce02351ba27478`.
- `sql/updates/world/master/2026_12_23_12_world_voidstorm_abysslick_fix.sql`: подтверждённый kill-credit квеста `91700` — `creature_template.KillCredit1=248165` у `264213`; шансы уникальных дропов уточнены: `264596` «Вуаль из нитей Бездны» — 36.8%, `264634` «Шпиль текучей Бездны» — 39%. SQL применён, запись в `world.updates`, SHA1 `a53a9010327bcd68f9fac7ae9ff30990e47b8b32`.
- Кампания Паргелии сверена с `world`: `Gladius Slaurna` — `246621` (type 15, VerifiedBuild 69497; 3 БД-спавна на map 2953, guid `3531000000000969`–`3531000000000971` удалены SQL `2026_12_24_03_world_parhelion_plaza_gladius_spawns_cleanup.sql`; спавн только через `DelveMode_CanSpawnBoss`); `Replicating Venomborne` — `270956` (относится к событию Caustic Crush Паргелии, а не к The Darkway); `Shadowguard Phasehunter` в `creature_template` не найден, есть только `244101 Shadowguard Phasecutter`; `Champions of Quel'Danas` — квест `86770`.
- `Sacrificial Voidcaller` (`252330`) — шаблон в `creature_template` есть, спавнов `0`; в боёвке Гладиуса призыв кодом ×3, ожидает реализации боёвки.
- `Quel'Danas Sentinel` — две entry: `246247` (кампания `91274`, 5 активаций) и `246240` (дельвовый кандидат); обе без спавнов в БД; entry дельвового Стража сверяется таргетом в клиентской сессии.
- Квест `91274` Severing the Void — objectives сверены: `Sentinels activated` 5×`246247`, пять индивидуальных целей A–E по 1 и `Void-Breach Pylon destroyed` 1×`246317`; `Void-Breach Pylon` — creature-счётчик, не GO; это открытый мир, не дельва, а `MARCH_PYLONS_REQUIRED = 3` не меняется.
- Квестодатели/сдающие кампании в `creature_template` подтверждены: `241677` Image of Lady Liadrin (4 спавна, map 0/zone 1519), `236692`/`236693` Lady Liadrin, `236896` Lor'themar Theron, `236906`/`236954`/`236974`/`236978` High Exarch Turalyon, `236961` Lor'themar Theron, `237253`/`237277`/`237278`/`241068` Lady Liadrin, `244749` Xy'dax. Спавны остальных перечисленных квестодателей в `creature` отсутствуют (кроме `241677`) — для их реализации нужны координаты/привязка к сценам кампании. В `quest_objectives` для `86848` Light's Arsenal видны предметные цели `238807`, `238846`, `238845`, `238844`, `238842`, `238843`, `238864`, `238890`, `238891`; поля `quest_template.RequiredNpcOrGo*` в этой ветке нет.
- Новый XLSX `Кампания_Площадь_Паргелия (1).xlsx` сверен с `world`: подтверждены шаблоны (VerifiedBuild 69497) и отсутствие спавнов у `246568` Turalyon, `248632` Lor'themar Theron, `246130` Faerin Lothar, `240886` Alonsus Faol, `246121` Lothraxion, `247925` Aponi Brightmane, `238730` Tarenar Sunstrike, `236684` Voidwake Behemoth, `244088` Imperatus, `246692` Lady Liadrin, `242494`/`243903` Arator; `246621` Gladius Slaurna имел 3 спавна на map 2953, удалены SQL `2026_12_24_03_world_parhelion_plaza_gladius_spawns_cleanup.sql`. Все 15 квестов кампании, включая `86770`, есть в `quest_template`; в `quest_objectives` для `86852` есть цель `244088` Imperatus (Amount=1). SQL не менял — новых отсутствующих шаблонов не выявлено.
- `Кампания_Площадь_Паргелия (2).xlsx` сверен с `world`: `gameobject_template` `518640` Lightspire Spear (type 3, displayId 59951, Data0 43, VerifiedBuild 66192) и `553835` Infinity Blades (type 9, displayId 19468, Data0 10012, VerifiedBuild 66192) есть; шаблон `555424` Ballista Bolt отсутствует; спавнов `518640`/`555424`/`553835` в `gameobject` нет. Квест `93386` Delver's Call: Parhelion Plaza, `86780` и `86848` есть в `quest_template`, но поля `RewardChoiceItemID*` у `86780`/`86848` пустые. `244088` Imperatus есть в `creature_template` (VerifiedBuild 69497), спавнов нет. Названия квест-предметов `239151`, `248239`, `237140`, `238844`, `238843`, `238890`, `238846`, `238845`, `238842`, `238807`, `238864`, `238891` подтверждены через Wowhead API; в `quest_objectives` 86848 остаются 9 предметных целей, из них Shard of Naaru `238891` и Proclamation of Light `238864` — неиспользуемые/заглушки. `256683` Esuritus, `267970` Disciple of Vashnik и `240434` Ненасытникус по сверке Wowhead относятся к другим зонам, а не к Паргелии.
- Stormarion Assault сверен с `world`: квесты `90962` / `91464` Stormarion Assault и `97621` The Singularity Anchor есть в `quest_template`; `creature_template` подтверждает `247451` Singularity Anchor, `248114` Null-Theorist Selune, `252736` Stormarion Artificer, `257637` Stormarion Custodian, `250860` Stormarion Maintenance, `255357` Stormarion Voidwraith, `244800`/`260136` Shadowtrade Mercenary, `263532` Ren'dorei Riftwalker, `255788` `[DNT] Kill Credit: Stormarion Watch forces slain`, `244749` Xy'dax; спавнов у этих NPC в `creature` нет. По Лиадрин: в `world` и Wowhead API существует `236692` Lady Liadrin; `246692` отсутствует/API 404, поэтому в реестре оставлен `236692`.
- `sql/updates/world/master/2026_12_23_13_world_parhelion_plaza_quest_rewards.sql`: для `86780` Where Heroes Hold установлены награды выбора `RewardChoiceItemID1=251076` Sunwell Defender's Brooch и `RewardChoiceItemID2=251116` Clasp of the Voidslayer (по 1 шт.); SQL применён, SHA1 `17dbc8a549c46fc98a628ae4c219e57da049c2c6`. Для `86848` Light's Arsenal 11 наград (`251250`–`251260`) не применены: в этой ветке `quest_template` имеет только 6 слотов `RewardChoiceItemID1..6`/`RewardChoiceItemQuantity1..6`, готовый SQL с ID1..11 и колонкой `RewardChoiceItemCount` несовместим со схемой (нужно отдельное решение/расширение).
- `sql/updates/world/master/2026_12_23_14_world_voidstorm_abysslick_loot.sql`: в `creature_loot_template` для `264213` сохранены `264634` 39% и `264596` 36.8%; добавлены `219934` Spark of War 1.8%, `248905` Void Malgrease 35% и `248086` Void Essence 35% (явно помеченные реконструкции из-за динамического шанса), а также валюты `3316` Voidlight Marl и `3310` Coffer Key Shards по 1 шт. с 100% (ItemType=2). SQL применён, SHA1 `cac9f2dbf6e8d34a387fff3988f7b6bd42037756`.
- Сверка последних Wowhead-данных: `248905` Зложир Бездны, `248086` Сущность Бездны, `219934` Искра войны, `279573` Затихающий шёпот Бездны и `275134` Потусторонняя искра войны подтверждены как существующие предметы; `256683` Esuritus, `267970` Disciple of Vashnik и `271378` Ritual Pillar есть в `creature_template` без спавнов; `560299` и `561160` — два объекта Improvised Arcane Device в zone 16542, `629064` Пилон Бездны есть в `gameobject_template`; `3389` — валюта «Сингулярность». `246692` отсутствует в `world` и Wowhead API; Лиадрин остаётся `236692`.
- Реализовано ядром, ожидает клиентской проверки: выбор Story-варианта `3075`/`3100`/`3298` — `DelveMode` + PlayerChoice `86849` (`playerchoice_delve_variant`) + команды `.delve start <1..11>` и `.delve variant <1|2>`; меню отправляется лидеру группы в `DelveRes_OnDelveStarted`, ответ обрабатывается по `ResponseId` 1/2, claim спавна Гладиуса откатывается при `GLADIUS_POS_SET=false`. Сборка, полный линк и старт `worldserver` чистые; остаётся фактический клик в клиенте (`.delve start 5` → меню лидеру → выбор → работает только выбранный каркас).
- Не реализовано/требует уточнения: `279573` и `275134` не добавлены в лут NPC `264213` (квестовая природа/шанс не подтверждены); `248905` и `248086` занесены с реконструкцией 35%; звуки NPC `264213` не записаны (в схеме `world` нет полей SoundKit); ID `Shadowguard Phasehunter` не подтверждён; спавны квестодателей кампании (кроме `241677`), боссов `244088` Imperatus, `271378` Ritual Pillar, `236684`, спавны Stormarion Assault и их `creature_text`/`smart_scripts` не реализованы; не создан `gameobject_template` `555424` Ballista Bolt и отсутствуют спавны объектов `518640`/`555424`/`553835`; награды `86780` настроены, а 11 наград `86848` не помещаются в 6 слотов `quest_template`; у `quest_objectives` квеста `91700` уже есть цель `ObjectID=248165` (`[DNT] - Kill Credit`, Amount=2); точная Z и точка входа в map 2953, спавны объектов `561160`/`629064`, связка entry с `Ритуальная колонна`, проверка в клиенте.

- Уточнение от 23.12.2026: `561160` — `Improvised Arcane Device` (`type=10`, 4 спавна в map 2953), без `ScriptName`/`AIName`/`smart_scripts`; это не машина-Страж «Марша», привязывать к нему `mab_sentinel_machine` нельзя. `629064` (`Void Pylon`, `ScriptName='htl_void_pylon'`) в `gameobject` имеет 0 спавнов; Wowhead указывает «location unknown», нужны координаты из клиентской сессии. Камень чекпойнта и `Explorer's Supplies` в текущих `gameobject_template`/`gameobject` не найдены; актуален pending-шаблон `2026_12_24_00_world_delve_checkpoint.sql`, устаревший `2026_12_23_20_world_delve_checkpoint.sql` удалён. Crimson Blessing `1272710` подтверждён внешним источником; проверка ауры выполняется по всей группе, бонус начисляется один раз на старте дельвы.
- Исключены из контента Паргелии после сверки Wowhead: `256683` Esuritus — Святилище Солнцеубийцы; `267970` Disciple of Vashnik — Атал'Аман / вылазка Shadowguard Point; `240434` Ненасытникус — Шпиль Бездны, рейдовый босс. Их отсутствующие спавны не являются дырой Паргелии.

## Координаты NPC

### NPC 158653 — Принц Ренатал

- Статус: `[x]` координаты сверены по UiMap 1525/1700 (`UiMapAssignment` + `DB2Manager::GetUiMapPosition`).
- Спавн: `creature.guid 1050143`, `map 2222` («Тёмные Земли»), `zone 10413` «Ревендрет», `area 12917` `SinfallInterior` («Грехопад»).
- Мировые координаты: `x = -1891.5`, `y = 7650.27`, `z = 4193.98`, `spawntimesecs = 120`.
- Координаты на карте:
  - UiMap 1525 «Ревендрет»: `X = 31.39%`, `Y = 41.25%`;
  - UiMap 1700 «Грехопад»: `X = 90.39%`, `Y = 24.52%`.
- Карта: [Ревендрет (UiMap 1525)](http://127.0.0.1:5000/maps/worldmap.html?id=1525)
