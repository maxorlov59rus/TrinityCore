# ![logo](https://community.trinitycore.org/public/style_images/1_trinitycore.png) TrinityCore (master)

[![Average time to resolve an issue](https://isitmaintained.com/badge/resolution/TrinityCore/TrinityCore.svg)](https://isitmaintained.com/project/TrinityCore/TrinityCore "Average time to resolve an issue") [![Percentage of issues still open](https://isitmaintained.com/badge/open/TrinityCore/TrinityCore.svg)](https://isitmaintained.com/project/TrinityCore/TrinityCore "Percentage of issues still open")

--------------


* [Build Status](#build-status)
* [Introduction](#introduction)
* [Requirements](#requirements)
* [Install](#install)
* [Reporting issues](#reporting-issues)
* [Submitting fixes](#submitting-fixes)
* [Copyright](#copyright)
* [Authors &amp; Contributors](#authors--contributors)
* [Links](#links)



## Build Status

master | 3.3.5 | cata_classic
:------------: | :------------: | :------------:
[![master Build Status](https://circleci.com/gh/TrinityCore/TrinityCore/tree/master.svg?style=shield)](https://circleci.com/gh/TrinityCore/TrinityCore/tree/master) | [![3.3.5 Build Status](https://circleci.com/gh/TrinityCore/TrinityCore/tree/3.3.5.svg?style=shield)](https://circleci.com/gh/TrinityCore/TrinityCore/tree/3.3.5) | [![cata_classic Build Status](https://circleci.com/gh/TrinityCore/TrinityCore/tree/cata_classic.svg?style=shield)](https://circleci.com/gh/TrinityCore/TrinityCore/tree/cata_classic)
[![master Build status](https://ci.appveyor.com/api/projects/status/54d0u1fxe50ad80o/branch/master?svg=true)](https://ci.appveyor.com/project/DDuarte/trinitycore/branch/master) | [![Build status](https://ci.appveyor.com/api/projects/status/54d0u1fxe50ad80o/branch/3.3.5?svg=true)](https://ci.appveyor.com/project/DDuarte/trinitycore/branch/3.3.5) | [![Build status](https://ci.appveyor.com/api/projects/status/54d0u1fxe50ad80o/branch/cata_classic?svg=true)](https://ci.appveyor.com/project/DDuarte/trinitycore/branch/cata_classic)
[![master Windows Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/win-x64-build.yml/badge.svg?branch=master&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3A%22Windows%20x64%22+branch%3Amaster+event%3Apush) | [![3.3.5 Windows Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/win-x64-build.yml/badge.svg?branch=3.3.5&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3A%22Windows%20x64%22+branch%3A3.3.5+event%3Apush) | [![cata_classic GCC Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/gcc-build.yml/badge.svg?branch=cata_classic&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3AGCC+branch%3Acata_classic+event%3Apush)
[![master Ubuntu Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/linux-build.yml/badge.svg?branch=master&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3A%22Ubuntu%20x64%22+branch%3Amaster+event%3Apush) | [![3.3.5 Ubuntu Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/linux-build.yml/badge.svg?branch=3.3.5&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3A%22Ubuntu%20x64%22+branch%3A3.3.5+event%3Apush) | [![cata_classic GCC Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/gcc-build.yml/badge.svg?branch=cata_classic&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3AGCC+branch%3Acata_classic+event%3Apush)
[![master macOS arm64 Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/macos-arm-build.yml/badge.svg?branch=master&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3A%22macOS%20arm64%22+branch%3Amaster+event%3Apush) | [![3.3.5 macOS arm64 Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/macos-arm-build.yml/badge.svg?branch=3.3.5&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3A%22macOS%20arm64%22+branch%3A3.3.5+event%3Apush) | [![cata_classic macOS arm64 Build status](https://github.com/TrinityCore/TrinityCore/actions/workflows/macos-arm-build.yml/badge.svg?branch=cata_classic&event=push)](https://github.com/TrinityCore/TrinityCore/actions?query=workflow%3A%22macOS%20arm64%22+branch%3Acata_classic+event%3Apush)
[![Coverity Scan Build Status](https://scan.coverity.com/projects/435/badge.svg)](https://scan.coverity.com/projects/435) | [![Coverity Scan Build Status](https://scan.coverity.com/projects/4656/badge.svg)](https://scan.coverity.com/projects/4656) |

## Introduction

TrinityCore is a *MMORPG* Framework based mostly in C++.

It is derived from *MaNGOS*, the *Massive Network Game Object Server*, and is
based on the code of that project with extensive changes over time to optimize,
improve and cleanup the codebase at the same time as improving the in-game
mechanics and functionality.

It is completely open source; community involvement is highly encouraged.

If you wish to contribute ideas or code, please visit our site linked below or
make pull requests to our [Github repository](https://github.com/TrinityCore/TrinityCore/pulls).

For further information on the TrinityCore project, please visit our project
website at [TrinityCore.org](https://www.trinitycore.org).

## Requirements


Software requirements are available in the [wiki](https://trinitycore.info/en/install/requirements) for
Windows, Linux and macOS.


## Install

Detailed installation guides are available in the [wiki](https://trinitycore.info/en/home) for
Windows, Linux and macOS.


## Reporting issues

Issues can be reported via the [Github issue tracker](https://github.com/TrinityCore/TrinityCore/labels/Branch-master).

Please take the time to review existing issues before submitting your own to
prevent duplicates.

In addition, thoroughly read through the [issue tracker guide](https://community.trinitycore.org/topic/37-the-trinitycore-issuetracker-and-you/) to ensure
your report contains the required information. Incorrect or poorly formed
reports are wasteful and are subject to deletion.


## Submitting fixes

C++ fixes are submitted as pull requests via Github. For more information on how to
properly submit a pull request, read the [how-to: maintain a remote fork](https://community.trinitycore.org/topic/9002-howto-maintain-a-remote-fork-for-pull-requests-tortoisegit/).
For SQL only fixes, open a ticket; if a bug report exists for the bug, post on an existing ticket.


## Copyright

License: GPL 2.0

Read file [COPYING](COPYING).


## Authors &amp; Contributors

Read file [AUTHORS](AUTHORS).


## Links

* [Website](https://www.trinitycore.org)
* [Wiki](https://www.trinitycore.info)
* [Forums](https://talk.trinitycore.org/)
* [Discord](https://discord.trinitycore.org/)

---

# Прогресс реализации (форк, ветка prs_impl)

> Журнал: что реализовано / в работе / запланировано.

## Синхронизация с upstream
- [x] Влит upstream/master 12.1.7 (71423): merge — `fb0c8220e6`, фиксы сборки — `87ee5659f3`
- [x] Миграции БД 12.1.7 (auth/characters/world/hotfixes), `realmlist.gamebuild = 71423`
- [x] DBC 12.1.7.71423 развёрнуты (резервная копия 12.1.5 — `dbc_12.1.5_backup`)
- [x] Клиент обновлён до 12.1.7.71423
- [x] 17.12.2026: влит свежий upstream/master (`7016951b76 Core/LFG: Fix ui not opening`: GameRule PremadeGroupFinderStyle/GroupFinderCapabilities/AutoLearnPetSpells) — merge `102bb48bae`, сборка worldserver успешна, запушено в `origin/prs_impl`
- [x] 19.12.2026: влит upstream/master до `c6b2451dda` (`Core: Updated allowed build to 12.1.7.71586`; также #32137, #32144 ResetChargesUponEndingEncounter, #32148 AreaFlags::NoPlayerSummoning, #32142 ITEM_FLAG2_NO_DURABILITY и др.) — merge `a42a27c422`, конфликты в `Unit.cpp` (взята реализация upstream `ResetCharges`) и `sql/base/auth_database.sql` (объединён список updates) разрешены; worldserver собран и перезапущен
- [x] В `worldserver.conf.dist` и deployed `worldserver.conf` добавлена документированная опция `ProfanityFilter.ServeURL = ""` (предупреждение о missing name устранено)
- [x] 20–21.12.2026: влиты `upstream/master` и `roleplay/master` (`e83b0bcc5b`) — merge `2f80056a59`, `50074b963a`, фиксы `fedf0f2a01`, `567ad6ffad`, `75f4433652`, `3b70dd741e`; восстановлены потерянные при merge правки Endeavor/Griftah из `89048e6385` (`8a746c3f26`); `worldserver.exe` успешно собран и слинкован

## Housing — в работе
- [x] Карта жилья, зеркала, чертежи, декор, инициативы
- [x] Найдена и исправлена причина ACCESS_VIOLATION при входе на карту жилья: в `BaseEntity::BuildMovementUpdate` блок `flags.MeshObject` (AttachParentGUID, локальная позиция, поворот, масштаб, AttachmentFlags) был закомментирован в upstream — клиент читал несуществующие данные
- [x] Бисекция: ROOM identity + component MeshObject (DATA = Geobox + `FHousingRoomComponentMesh_C`, LINK = MeshObjects комнаты) + внешний корень дома (ROOT) — без вылетов; телепорт на участок из открытого мира работает; карта комнат/бюджеты в UI отображаются
- [~] `BISECT_MESHES = true` (внешние MeshObjects/двери дома) — собрано (`worldserver.exe` 17.12 18:03), не проверено в игре: строка «FAILED to spawn house» в логе — следствие выключенного MESHES (дверной GO создаётся внутри SpawnFullHouseMeshObjects)
- [ ] Проверить дом снаружи с MESHES, затем включить `BISECT_MIRRORS` (зеркала внешних фикстур)
- [ ] Жилищный UI без аддона `HousingUnlock` недоступен: `C_Housing.IsHousingServiceEnabled` не включается нашими `SMSG_HOUSING_SVCS_GET_PLAYER_HOUSES_INFO_RESPONSE` и `SMSG_INITIATIVE_SERVICE_STATUS(true)` — надо выяснить, какой пакет/поле его переключает
- [ ] 19.12.2026: `IsInsideOwnedHouse=false` и `GetMaxPlacementBudget=0` в клиенте сохраняются, хотя сервер отдаёт дом и бюджеты (910/200/19/1000); проверены DB2 (1167 файлов совпадают с 12.1.7.71423), БД и зеркало района в self-CREATE (`haveAtClient=true`), порт `PlayerInitiativeComponentData` и `OwnerPlayerGuid = plot.OwnerGuid` — причина всё ещё в клиентских вычислениях/пакетах, диагностика продолжается
- [x] 19.12.2026: сверка с актуальным roleplay: в `HousingHouseStatusResponse` для собственного дома `OwnerPlayerGuid` должен быть пустым (именуется только хост для гостя). Исправлено в `HandleHousingHouseStatus` и отложенном пакете `HouseInteriorMap` (плюс `House.OwnerGUID` для гостя = владелец); worldserver пересобран и перезапущен (pid 6116)
- [x] 19.12.2026: вход в интерьер приведён к эталону roleplay: убраны наш добавочный `SetCurrentHouse` при входе и преждевременные пакеты `HousingGetCurrentHouseInfo/HousingHouseStatus/HousingGetPlayerPermissions/LevelFavor` из `HouseInteriorMap` (клиент сам запрашивает их через CMSG); worldserver пересобран и перезапущен (pid 1620)
- [x] 19.12.2026: по дампу 21:53 клиент получил список домов (`PLAYER_HOUSE_LIST_UPDATED`: `{1={houseGUID="Opaque-1", ownerName="Азали", plotID=0}}`), `IsInsideOwnedHouse` остаётся `false`. Возвращён `SetCurrentHouse(preloadHousing->GetHouseGuid())` перед self-CREATE при входе в интерьер (сохраняя пустой `OwnerPlayerGuid` ответа HouseStatus); сборка с `-j 2`, worldserver запущен (pid 11520)
- [x] 19.12.2026: после обновления клиента до 12.1.7.71586 снят свежий лог входа: `SELF CREATE HouseEntity/PlayerHouseInfoComponent/PlayerInitiativeComponent/NeighborhoodMirror`, `SendPlayerHousesInfo count=1`, `SEND HousingGetCurrentHouseInfoResponse/ HousingHouseStatusResponse/ HousingGetPlayerPermissionsResponse(254)` уходят; дамп аддона 13:08:32 всё ещё `IsInsideOwnedHouse=false`, `IsPlotOwnedByPlayer=false`, `GetAllMaxPlacementBudgets=[1]=nil [2]=nil`
- [x] 19.12.2026: из свежего roleplay (`fe481f76cf`, 14.12) перенесён фикс пакетов декора: `HousingDecorPlace`/`HousingDecorMove` больше не читают лишнее поле `TaggedPosition Rotation`, поворот берётся из готового `Quaternion` с нормализацией (`DecorRotationFromPacket`) — требует пересборки worldserver и перезапуска
- [ ] Убрать BISECT-флаги, закоммитить финальные правки housing
- [ ] Замечание: `SpawnRoomForPlot` для roomWmoDataID=172 — нет door data (fixture hookpoints «None»), нужна таблица дверей

## Кампании
- [ ] Midnight
- [ ] The War Within
- [~] Dragonflight: перенесены данные кампаний из ветки `origin/new-content` — Zaralek/Tyr campaign quest data, scene templates (campaign/Zaralek/Aberrus), Dragon Isles storyline quest links, Dracthyr Evoker follow-up и Dracthyr Alliance quest links (SQL `2026_12_19_01..07`, применены в world и записаны в `updates`)
- [ ] Shadowlands

## Внешние PR / issues TrinityCore (master)
Проанализированы 30 открытых PR master (на 17.12.2026) и 14 новых issues (с 01.12.2026):
- [x] Уже портированы ранее: #32137 (RECOVERY_RATE_BY_SPELL_LABEL), #32222 (revive NoGhostOnRelease), #32224 (trait points), #32225 (paladin initial SP), #32226 (vehicle facing on transports), #32229, #32230, #32231, #32232, #32233, #32178, #32185, #32186, #32192, #32194, #32199, #32206, #32210, #32215, #32219, #32220, #32201, #32207, #32209 (SQL/DB-часть); новые issues 32174–32197 закрыты портами `db_exiles_reach`
- [x] Портирован #32117 (`0aa3122b46`, `e6cf3136d7`): опкоды `CMSG_REQUEST_MYTHIC_PLUS_SEASON_DATA`/`SMSG_MYTHIC_PLUS_SEASON_DATA`, `GameEventMgr::LoadSeasonInfo/UpdateSeasons`, `game_event_season_info`, конфиг `MythicPlus.Enabled/DisplaySeasonID/MilestoneSeasonID`; SQL `2026_12_17_00_world_season_info.sql` (применён, записан в updates)
- [x] Портирован #32214 (`1c72edf9a4`, `31aa9a1fe8`, `d34d7d441c`): Battle.net authenticator (`bnetserver/login/authenticator`), `battlenet_accounts.totp_secret`, `.bnetaccount set 2fa`, `HandleFailedLogin`; SQL `2026_12_17_01_auth.sql` (auth) и `2026_12_17_01_world_bnetaccount_2fa.sql` (world: команда) — применены, записаны в updates
- [x] Собрать worldserver и bnetserver с портами #32117/#32214: worldserver собран 19.12.2026 (после merge `a42a27c422`), bnetserver.exe от 17.12.2026 19:59 (позже коммита `1c72edf9a4`)
- [x] Портирован #32237 (aquadeus, Instances/DeOtherSide: Dealer Xy'exa): `Shadowlands/DeOtherSide/{boss_dealer_xyexa.cpp, de_other_side.h, instance_de_other_side.cpp}`, загрузчик `shadowlands_script_loader.cpp`, SQL `2026_12_19_00_world_dealer_xyexa.sql` (применён в world, записан в updates); worldserver собран и запущен без ошибок
- [x] Открытые PR master, обновлённые после 17.12.2026: #32146 (`SpellShapeshiftFormFlags::StanceCancelsAtFlightmaster`) и #32147 (`ChrRacesFlag::ExaltedWithAllVendors`) уже реализованы в ветке (`Player.cpp` `ActivateTaxiPathTo` и `GetReputationPriceDiscount`) — повторный порт не требуется
- [x] Новых открытых issues master с 16.12.2026 нет
- [x] #32218 (TempSummon visible template override), #32217 (mechanical pets), #32221 (Lindie splines), #32223 (A Cry For Help escort) — проверены, в ветке есть (коммит `ce6b8df7c6`)
- [ ] Прогнать старые issues master (более старые, чем 01.12.2026) на актуальность
- [ ] Принято решeние: GitHub-токена для создания issues/PR в нашем репозитории нет — issues/PR оформляю в виде отметок в этом файле

## Порты из форков
- [x] 21.12.2026: `kolyanok/feat/quest-item-usability` (`96b35da8e1`, `2579a12a81`) — портирован `HandleQueryQuestItemUsability` (`CMSG_QUERY_QUEST_ITEM_USABILITY` / `SMSG_QUEST_ITEM_USABILITY_RESPONSE`); условия `Source17` для 297415/305716/325346 уже были в `2026_12_09_exilesreach_first_aid_part1.sql` и в world; `worldserver` собран (`4eb760b4ff`)
- [x] 21.12.2026: `kolyanok/publish/stolen-supplies-r24` (`a1c02e2cb3`, `5cacf0b6df`) — портирован `go_exiles_reach_treasure` (сундуки 329918/329919/339770, квесты 56579/56581/58380), SQL `2026_12_21_01_world_exiles_reach_treasures.sql` применён в world и записан в `updates`; `worldserver` собран (`998de26887`)
- [x] 21.12.2026: `kolyanok/publish/harpy-roost-r24` (`ad2870dfef`, `49fdfada5e`, `c8b62cfcef`, `db5bbbde33`, `ac678296c5`) — портирован Harpy Roost (квесты 55196/55763/55764/55881, rescue/culling/return, SmartAI-речь), `CreatureTextMgr::SendChat` получил `playSound`; SQL `2026_12_21_02_world_exiles_reach_harpy_roost.sql` и `2026_12_21_03_world_exiles_reach_harpy_speech.sql` применены в world и записаны в `updates`; `worldserver` собран (`079aa147b4`, `329fc243d7`)

- [x] 21.12.2026: `itwyceo/TrinityCore-12.1.5` (`master`, `26f900b452`) — в `WorldSession.cpp` `SMSG_TALENTS_INVOLUNTARILY_RESET` при `STATUS_UNHANDLED` логируется в DEBUG вместо ERROR
- [x] 21.12.2026: `itwyceo/TrinityCore-12.1.5` (`My-TrinityCore-12.1.5`, `4c88f106dd`) — портированы совместимые исправления: `InitTalentForLevel` (сброс талантов только при их наличии), `QUEST_SPECIAL_FLAGS_REPEATABLE_BLUE_ICON`, Gilneas-исключения guard/worgen (map 654), `UpdateInventorySlotCount`, `ServiceBase::LogUnimplementedServerMethod` DEBUG; `worldserver` собран (`exit 0`)

## План портирования
- [PORTING_PLAN.md](PORTING_PLAN.md) — план портирования форков, PR и issues TrinityCore (цель — Midnight 12.1.7, правило C++↔SQL); составлен 21.12.2026.
- [ ] Выполнять очередь аудита форков и PR/issues согласно `PORTING_PLAN.md`.

