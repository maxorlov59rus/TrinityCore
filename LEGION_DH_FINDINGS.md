## ПРАВИЛО: проверять ВСЕ локации

Из каждого стороннего пака исследовать не только Legion, но и все остальные локации:
Shadowlands, KulTiras, Zandalar, Kalimdor, Northrend, Draenor, DragonIsles, Argus,
Scenarios, AlliedRaces, Custom. Найденное, что лучше нашего (полнее по размеру и уже
совместимо с API 12.x), ставить в Todo как отдельную задачу на реализацию.

### Результат разведки по fuzion-shadowland-test-source (main)

Помимо пустого Legion-набора, репозиторий содержит:

| Локация | Что есть | Статус |
|---|---|---|
| Shadowlands | Ardenweald (DeOtherSide, MistsOfTirnaScithe, zone_ardenweald), Maldraxxus (Plaguefall, TheaterOfPain, zone_maldraxxus), Revendreth (CastleNathria, HallsOfAttonement, SanguineDepths, zone_revendreth), Bastion (NecroticWake, SpiresOfAscension, zone_bastion), TheMaw (Torghast, zone_the_maw), Oribos, ShadowlandsIntro | У нас только SanctumOfDomination, SepulcherOfTheFirstOnes, spell_torghast, spell_covenant. **Инсты Shadowlands отсутствуют — кандидат на перенос** |
| KulTiras | CrucibleOfStorms, FreeHold, Operation Mechagon (11 файлов), ShrineOfTheStorm, SiegeOfBoralus, TolDagor, WaycrestManor, zone_drustvar, zone_stormsong_valley, zone_tiragarde_sound | У нас только ShrineOfTheStorm, WaycrestManor, zone_boralus, zone_drustvar. **Mechagon, TolDagor, FreeHold, SiegeOfBoralus, CrucibleOfStorms — кандидаты** |
| Zandalar | AtalDazar, BattleOfDazarAlor, King's Rest, TempleOfSethraliss, TheEternalPalace, TheMotherlode, TheUnderrot, **Uldir (11 файлов)**, WorldBosses, zone_nazjatar, zone_nazmir, zone_voldun, zone_zuldazar | У нас только AtalDazar, KingsRest, Underrot. **Uldir, BoD, Motherlode, TempleOfSethraliss, EternalPalace, зоны — кандидаты** |
| Scenarios | PursuingTheBlackHarvest, ScenarioSnowblossomVillage, TheStormwindExtraction, UnchartedIsland, WhisperingReef, ZandalarForever | у нас нет |

Проверка совместимости с API 12.x на образцах:
- `Zandalar/Uldir/boss_ghuun.cpp` (38 696) — **11 RegisterCreatureAI, 0 обёрток, 0 AddDelayedEvent** → годится почти как есть.
- `KulTiras/Operation Mechagon/instance_mechagon.cpp` — `RegisterInstanceScript(instance_operation_mechagon, 2097)`, современная модель.
- `Shadowlands/TheMaw/zone_the_maw.cpp` (10 387) — требует проверки.
- `Shadowlands/Ardenweald/zone_ardenweald.cpp` — 717 байт, пустая заглушка.

# Legion (7.x) контент для TrinityCore2 — карта найденного

Ветка: `legion_dh` (от `upstream/master`, база `2ce3ec2216`)
Коммит-фиксация: `4931c46695` — «Scripts/BrokenIsles: import Legion world bosses and zones from MagicStormTEAM»
Правило проекта: реализуемый контент должен соответствовать **Midnight 12.0.1+**.

---

## 1. Источники, которые проверены

### Пригодные (есть Legion-контент)

| Репозиторий | Ветка | Что взято |
|---|---|---|
| `LegionCore-7.3.5V2` | — | 56 файлов: VaultOfTheWardens (9), VioletHold (12), ReturnToKarazhan (14), MawOfSouls (5), EyeOfAzshara (7), TrialOfValor (7), SeatOfTriumvirate (9), DH-сценарий (2) |
| `vSLDB` | — | 12 сценариев артефактов, 5 лучших версий Violet Hold, `vault_of_the_wardens.h` |
| `KyrianCORE` | — | Darkmaul Citadel (6 файлов, 25 626) |
| `Legion-Progect` | — | 13 инстансов, 9 зон Legion, `class_hall_dh.cpp`, `legion_portal_at_scripts.cpp` |
| `NightholdCore` | — | Анторус (17 файлов), TheNighthold (+6 боссов), TrialOfValor (+2), NeltharionsLair (+3), TheArcway (+1) |
| `MagicStormTEAM-BFA` | `master` | 8 ворлд-боссов, 8 зон, `class_hall_dh` (15 116) |
| `AshamaneCore` | `master` | `zone_mardum.cpp` 108 457, `class_hall_dh.cpp` 24 013 |
| `shadowlands-database` | — | KarazhanLegion (9 боссов, на 13–50 % полнее), `boss_opera_karazhan_legion.cpp` 64 270 |
| `ShalamayneCore` | — | `zone_mardum.cpp` 110 574 — **но брать не нужно:** размер больше только за счёт 21 `CreatureScript` + 11 `GameObjectScript` + 4 `SpellScriptLoader` обёрток. Наша версия 83 712 уже портирована (11 `RegisterCreatureAI`, 0 обёрток). Зоны хуже наших. |
| `Legends-BFA` | — | `class_hall_dh.cpp` 23 203 |

### Непригодные (проверено, Legion-контента нет)

`PandaCore`, `WarheadCore_Reworked`, `5centsCore`, `DestinyCore`, `TrinityCoreOld`, `TrinityCore-LAST`, `Converted-Modules`, `DFF`, `Gloomy-Forest-SL`, `NVN_DF`, `CrossUCI`, `bypedroevil`, `Shadowmelt`, `LegacyCore`, `AzgathCore`, `WowHead-DB-parser`, `NeverlandWOW/DBC`, `BattleForAzeroth`, `AtalDazar_BFA`, `BFA-Frankenstein-Core`, `Legioncore_uwow`, `LegacyProjectArchive/TrinityCore`, `LegacyProjectArchive/LegionCore-7.3.5`.

**Отдельно проверены в этой сессии:**

| Репозиторий | Результат |
|---|---|
| `Shadowlands_Dekk-Core` (`main`, `master`) | В `BrokenIsles` только `broken_isles_script_loader.cpp` и `zone_orderhall_warrior.cpp`. Брать нечего. |
| `UWoW_WoD` (ветка `UWoW_WoD`) | Warlords of Draenor 6.x. Каталогов `BrokenIsles`/`Argus` нет вообще. Невляется источником Legion. |
| `KyrianCORE-Benjamin` (`main`) | Анторус — только upstream-файлы (`boss_garothi_worldbreaker`, `instance_antorus_the_burning_throne`, header). `DemonHunterZones`: `zone_mardum.cpp` 52 406 (хуже нашего 83 712), `zone_vault_of_wardens.cpp` — пустышка. **Сырые зоны богаче наших:** `zone_dalaran_legion.cpp` **159 951** (у нас 10 405), `zone_azsuna.cpp` **67 146** (у нас 24 623), `zone_stormheim.cpp` **43 749** (у нас 4 072), `zone_highmountain.cpp` **37 775** (у нас 765), `zone_suramar.cpp` **9 903** (у нас 2 944), `zone_valsharah.cpp` **9 718** (у нас 7 906), `zone_argus.cpp` **36 272** (нового файла у нас нет), `zone_broken_shore.cpp` **3 899** (у нас нет), `zone_orderhall_warrior.cpp` **32 671** (у нас 31 453), `zone_argus_krokuun.cpp` 35 791 (у нас 35 628), `zone_argus_macaree.cpp` 1 766 (у нас 1 678), `zone_argus_antoran_wastes.cpp` 1 594 (у нас 1 757). |
| `KyrianCore-FREE` (`master`) | Доступен, содержимое не просматривалось. |
| `subsix-wow/WowSniffExplorer` (`master`) | **Проверен.** Не сервер и не скрипты, а C#-разборщик пакетов (sniff): `SniffExplorer.sln` + проекты `SniffExplorer`, `.Cataclysm` (`Opcodes/Opcodes.Cataclysm.db`, `UpdateFields/`, `Parsing/Handlers`: Aura, Cache, Character, Chat, Misc, Movement, Spell, Update), `.Parsing`, `.Shared`, `.Generators`, `.Benchmarks`, `.Tests`. Реализована **только ветка Cataclysm** — для 12.x/Midnight ни опкодов, ни UpdateFields. Скриптов, SQL и контента для нашей ветки не даёт. Брать нечего. |
| `subsix-wow/fuzion-shadowland-test-source` (`main`) | **Проверен.** 26 каталогов скриптов, но в `BrokenIsles` всего 3 элемента: `broken_isles_script_loader.cpp`, `DemonHunterZones/` (mardum + vault_of_wardens) и `zone_orderhall_warrior.cpp`. Ни Cathedral, ни Anthorus, ни Karazhan, ни TombOfSargeras, ни Nighthold, ни VaultOfTheWardens, ни VioletHold. Тот же пустой набор, что в Dekk-форках. Брать нечего. |
| `devovh/DF-10.0.2` (`main`) | **Проверен — лучший источник.** `BrokenIsles` 46 элементов: CathedralOfEternalNight (7), **Anthorus (16)**, **KarazhanLegion (12)**, TrialOfValor, ClassHalls, CourtOfStars, DarkheartThicket, DemonHunterZones, EmeraldNightmare, EyeOfAzshara, HallsOfValor, MawOfSouls, NeltharionsLair, Professions, Scenario, SeatOfTriumvirate, TheArcway, TheNighthold, TombOfSargeras, VaultOfTheWardens, VioletHold, 11 зон, 8 ворлд-боссов. **API:** `boss_agronox.cpp` (3 384) — 1 `RegisterCreatureAI`, 0 обёрток; `instance_cathedral` (5 279) — `LoadDoorData` подключён; `Anthorus/boss_aggramar.cpp` (14 507) — 3 `RegisterCreatureAI`, 0 `IsMythicRaid`, 0 `AddDelayedEvent`. Готовы к 12.x почти без правок. `KarazhanLegion/boss_opera_karazhan_legion.cpp` (64 270) — 13 `CreatureScript` + 8 `SpellScriptLoader`, 8 спектаклей, требует порта. |
| `devovh/Dragonflight-10.0.2` (`master`) | **Проверен.** 29 каталогов скриптов (Shadowlands, KulTiras, Zandalar, Nyalotha, Scenarios). Каталогов `BrokenIsles` и `Argus` нет — зон и инстов Legion нет. **Находка:** в `Scenarios/BrokenIslands` лежит полноценный сценарий Broken Isles: `broken_islands.cpp` **120 251**, `instance_broken_islands.cpp` **27 225**, `broken_islands.h` 1 686 — крупнее всего, что у нас есть (лучший наш сценарий — 45 509 из vSLDB), и отдельного instance-скрипта у нас нет. Также `Scenarios/Artifacts`, `AssaultBrokenShore`, `ArmyTraining`. Под 12.x не годится: 15 CreatureScript, 1 GameObjectScript, 3 SpellScriptLoader, 40 AddDelayedEvent. Требует полного порта. |
| `LegacyProjectArchive/Dragonflight_Dekk-Core` (`main`) | **Проверен.** Форк TrinityCore эпохи Dragonflight, есть `Shadowlands`, `Argus`, `DekkCore`, `Fluxurion`. В `BrokenIsles` всего 2 файла: `broken_isles_script_loader.cpp` и `zone_orderhall_warrior.cpp` — тот же пустой набор, что в `Shadowlands_Dekk-Core`. Закрытый форк (`DekkCore_Activation_Key.exe`). Брать нечего. |
| `LegacyProjectArchive/DraenorCore` (`master`) | **Проверен.** Полный форк TrinityCore эпохи WoD 6.x, не модуль. В `src/server/scripts` каталогов `BrokenIsles` и `Argus` нет вообще — Legion-контента не держится. `ScriptPCH.h` — устаревшая схема include, которую мы вычищали. Брать нечего (второй WoD-форк после `UWoW_WoD`). |
| `LegacyProjectArchive/Legion` (`master`) | **Проверен.** Не форк ядра, а тонкий модуль: только `scripts/legion.cpp` (1 996) + `legion_script_loader.cpp`. Зоны — заглушки по 725–731 байт (`void AddSC_azsuna() { }` и аналоги). Подкаталоги CourtOfStars, DarkheartThicket, EyeOfAzshara, HallsOfValor, NeltharionsLair, ReturnToKarazhan, TheArcway, VaultOfTheWardens, VioletHold — только `.gitkeep`. BlackRookHold — один `black_rook_hold.h`. MawOfSouls — `boss_harbaron_maw`/`boss_helya_maw`/`boss_ymiron_maw` (у нас полнее). `legion.cpp` — один `legion_instance_teleporter` (Maw of Souls ↔ Даларан). Брать нечего. |

| `LegacyProjectArchive/LegionCore` (`master`) | **Проверен.** Зоны — уже (не хуже 7 472 / 6 317 / ~760), брать нечего. **Ценные находки:** `CathedralOfEternalNight/` (3 файла: `cathedral_of_eternal_night.cpp` 1 425 заглушка + `instance_cathedral_of_eternal_night.cpp` 5 127 с полным DoorData на 5 дверей, `DOOR_TYPE_ROOM` без `BOUNDARY_NONE` — формат 12.x); `InvasionPoint/zone_invasion_point.cpp` 15 259 (**один файл, `instance_invasion_point`**, `npc_invasion_point_transport` — 1 `CreatureScript`); `Scenario/` 9 файлов (у нас 12 — уже); полный набор инстов: BlackRookHold (7), CathedralOfEternalNight (3), ClassHalls (12), CourtOfStars (6), DarkheartThicket (7), EyeOfAzshara (8), EmeraldNightmare (10), HallsOfValor (8), MawOfSouls (6: `boss_harbaron_maw`, `boss_helya_maw`, `boss_ymiron_maw` в одном файле), NeltharionsLair (7), Professions (2, включая `legion_profession_jewelcrafting.cpp` — у нас не было), SeatOfTriumvirate (7), TheNighthold (7), TombOfSargeras (12), VaultOfTheWardens (8), VioletHold (11). |

---

## 2. Что уже лежит в репозитории (ветка `legion_dh`)

### Готово и зарегистрировано (компилируется)

`src/server/scripts/BrokenIsles/`:
- `boss_nithogg.cpp`
- `boss_levantus.cpp`
- `boss_flotsam.cpp`
- `boss_drugon_the_frostblood.cpp`
- `boss_humongris.cpp`
- `boss_withered_jim.cpp`
- `boss_calamir.cpp`
- `boss_sharthos.cpp`

Все 8 — из MagicStormTEAM-BFA, шапки приведены к TrinityCore. Зарегистрированы в `broken_isles_script_loader.cpp` (блок `// Legion world bosses`).

### Перенесено, но НЕ адаптировано под API 12.x (сборка падает)

- `src/server/scripts/Argus/AntorusTheBurningThrone/` — `boss_aggramar`, `boss_antoran`, `boss_argus`, `boss_coven_shivarres`, `boss_eonar`, `boss_felhounds`, `boss_hasabel`, `boss_imonar`, `boss_kingaroth`, `boss_varimathras`, `boss_worldbreaker`, `instance_antorus`, `antorus.cpp/.h`. Откатаны в рабочем дереве, чтобы сборка проходила; лежат как `??` (не включены в индекс).
- `BrokenIsles/TheNighthold/`, `TombOfSargeras/`, `VaultOfTheWardens/`, `VioletHold/`, `SeatOfTriumvirate/`, `EmeraldNightmare/`, `CourtOfStars/`, `DarkheartThicket/`, `ClassHalls/`, `Scenario/`.
- `BrokenIsles/EyeOfAzshara/boss_lady_hatecoil.cpp`, `boss_serpentrix.cpp`, `boss_warlord_parjesh.cpp`, `boss_wrath_of_azshara.cpp`.
- `BrokenIsles/MawOfSouls/boss_harbaron.cpp`, `boss_helya.cpp`.
- `BrokenIsles/NeltharionsLair/boss_dargrul_the_underking.cpp`, `boss_naraxas.cpp`, `boss_ularogg_cragshaper.cpp`.
- `BrokenIsles/TrialOfValor/boss_tov_garm.cpp`, `boss_tov_helya.cpp`, `boss_tov_odyn.cpp`, `trial_of_valor.cpp`.
- `EasternKingdoms/ReturnToKarazhan/boss_attumen_the_huntsman.cpp`, `boss_maiden_of_virtue.cpp`, `boss_moroes.cpp`, `boss_nightbane.cpp`, `boss_opera_hall.cpp`, `boss_the_curator.cpp`, `boss_vizaduum_the_watcher.cpp`, `karazhan_chess.cpp`.
- `ExilesReach/DarkmaulCitadel/boss_gorgroth.cpp`, `boss_ravnyr.cpp`, `darkmaul_citadel.cpp`.
- `BrokenIsles/legion_portal_at_scripts.cpp`, `zone_argus_*`, `zone_azsuna`, `zone_highmountain`, `zone_stormheim`, `zone_suramar`, `zone_valsharah`.

### Откачено к upstream (наши правки были несовместимы с ядром 12.x)

`EyeOfAzshara`, `MawOfSouls`, `TrialOfValor`, `ReturnToKarazhan`, `DarkmaulCitadel`. Antorus — тоже к upstream (остался только Garothi Worldbreaker).

---

## 3. API 12.x: что надо заменить при порте

| Старый API | Замена в TrinityCore 12.x |
|---|---|
| `IsMythicRaid()` `IsHeroicRaid()` `IsNormalRaid()` `IsLfrRaid()` | `me->GetMap()->GetDifficultyID()` + `IsDifficulty(...)` |
| `ApplyOnEveryPlayer(...)` | `Map::DoForAllPlayers` / `Trinity::DoForAllPlayersInMap` |
| `Creature::AddDelayedEvent` | `events.ScheduleEvent` |
| `SetPower(POWER, val)` (1 арг) | `SetPower(PowerType, int32)` |
| `GetNearPosition(angle, dist, ...)` (3+ арг) | `GetNearPosition(dist, angle)` / `Position` |
| `Position::m_orientation` | `GetOrientation()` |
| `SpellHitTarget(Unit*, SpellInfo*)` | `SpellHit(WorldObject*, SpellInfo*)` |
| `OnRemoveAuraTarget` | `AuraScript::OnEffectRemove` |
| `IsSummonedBy(Unit*)` | `IsSummonedBy(WorldObject*)` |
| `SetReactState(1, ...)` (2 арг) | `SetReactState(single arg)` |
| `GetRandomNearPosition(n, ...)` (2 арг) | новый signature |
| `CreatureScript` обёртка | `struct ... : public BossAI/ScriptedAI` + `RegisterCreatureAI` |
| `SpellScriptLoader` обёртка | `SpellScript` + `RegisterSpellScript` |
| `AuraScriptLoader` обёртка | `AuraScript` + `RegisterAuraScript` |
| `AreaTriggerEntityScript` | `AreaTriggerAI` + `RegisterAreaTriggerAI` |
| `#include "PrecompiledHeaders/ScriptPCH.h"` | удалить строку |
| `do_cast_top_aggro` / `DoCastTopAggro` | каст на танке/главу threat |
| `DoActionSummon` / `DoCastTopAggro` | `AddDelayedEvent` → `events.ScheduleEvent` |

`EventMap::RescheduleEvent` в 12.x ждёт `Milliseconds` — старые int-ы дают C2665.

---

## 4. Состояние сборки

- Репозиторий: `C:\Users\Orel\Documents\GitHub\TrinityCore2`, ветка `legion_dh`, HEAD `4931c46695`, запушено.
- Компилируется после откатов; `worldserver.exe` падает не на ошибках компиляции, а на **`ninja: fatal: CreateProcess: The parameter is incorrect`** — слишком длинная командная строка (большое число новых `#include` + 26 каталогов `-I`). Эту проблему лечит либо порт, либо временное удаление новых файлов из `file(GLOB)`.
- CMake-макрос `CollectAndAddSourceFiles` (см. `cmake/macros/AutoCollect.cmake`) рекурсивно берёт все `*.cpp`/`*.h`, поэтому каждое новое `cmake .` в `build/`.

---

## 5. Приоритет дальнейших работ

1. Портировать зоны из KyrianCORE-Benjamin — там **самые богатые версии** `zone_dalaran_legion.cpp` (159 951), `zone_azsuna.cpp` (67 146), `zone_stormheim.cpp` (43 749), `zone_highmountain.cpp` (37 775). Сырые версии лежат в `C:\Users\Orel\AppData\Local\Temp\gigatool\benjamin\`.
2. ~~Портировать `zone_mardum.cpp` (110 574 из ShalamayneCore)~~ — **отменено:** наша версия 83 712 уже портирована, разница только в старых обёртках.
3. Портировать `class_hall_dh.cpp` (24 013 из AshamaneCore).
4. Портировать KarazhanLegion (12 файлов из `shadowlands-database`).
5. Портировать Antorus (11 боссов).
6. Портировать TombOfSargeras, TheNighthold, VaultOfTheWardens, VioletHold, SeatOfTriumvirate, EmeraldNightmare, CourtOfStars, ClassHalls.

Плясать надо маленькими блоками: один инстанс → собрать → закоммитить → следующий. Между блоками переконфигурировать CMake и проверять лимит длины команды.
