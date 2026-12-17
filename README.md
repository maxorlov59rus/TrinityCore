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

## Housing — в работе
- [x] Карта жилья, зеркала, чертежи, декор, инициативы
- [x] Найдена и исправлена причина ACCESS_VIOLATION при входе на карту жилья: в `BaseEntity::BuildMovementUpdate` блок `flags.MeshObject` (AttachParentGUID, локальная позиция, поворот, масштаб, AttachmentFlags) был закомментирован в upstream — клиент читал несуществующие данные
- [x] Бисекция: ROOM identity + component MeshObject (DATA = Geobox + `FHousingRoomComponentMesh_C`, LINK = MeshObjects комнаты) + внешний корень дома (ROOT) — без вылетов; телепорт на участок из открытого мира работает; карта комнат/бюджеты в UI отображаются
- [~] `BISECT_MESHES = true` (внешние MeshObjects/двери дома) — собрано (`worldserver.exe` 17.12 18:03), не проверено в игре: строка «FAILED to spawn house» в логе — следствие выключенного MESHES (дверной GO создаётся внутри SpawnFullHouseMeshObjects)
- [ ] Проверить дом снаружи с MESHES, затем включить `BISECT_MIRRORS` (зеркала внешних фикстур)
- [ ] Жилищный UI без аддона `HousingUnlock` недоступен: `C_Housing.IsHousingServiceEnabled` не включается нашими `SMSG_HOUSING_SVCS_GET_PLAYER_HOUSES_INFO_RESPONSE` и `SMSG_INITIATIVE_SERVICE_STATUS(true)` — надо выяснить, какой пакет/поле его переключает
- [ ] Убрать BISECT-флаги, закоммитить финальные правки housing
- [ ] Замечание: `SpawnRoomForPlot` для roomWmoDataID=172 — нет door data (fixture hookpoints «None»), нужна таблица дверей

## Кампании
- [ ] Midnight
- [ ] The War Within
- [ ] Dragonflight
- [ ] Shadowlands

## Внешние PR / issues TrinityCore (master)
Проанализированы 30 открытых PR master (на 17.12.2026) и 14 новых issues (с 01.12.2026):
- [x] Уже портированы ранее: #32137 (RECOVERY_RATE_BY_SPELL_LABEL), #32222 (revive NoGhostOnRelease), #32224 (trait points), #32225 (paladin initial SP), #32226 (vehicle facing on transports), #32229, #32230, #32231, #32232, #32233, #32178, #32185, #32186, #32192, #32194, #32199, #32206, #32210, #32215, #32219, #32220, #32201, #32207, #32209 (SQL/DB-часть); новые issues 32174–32197 закрыты портами `db_exiles_reach`
- [x] Портирован #32117 (`0aa3122b46`, `e6cf3136d7`): опкоды `CMSG_REQUEST_MYTHIC_PLUS_SEASON_DATA`/`SMSG_MYTHIC_PLUS_SEASON_DATA`, `GameEventMgr::LoadSeasonInfo/UpdateSeasons`, `game_event_season_info`, конфиг `MythicPlus.Enabled/DisplaySeasonID/MilestoneSeasonID`; SQL `2026_12_17_00_world_season_info.sql` (применён, записан в updates)
- [x] Портирован #32214 (`1c72edf9a4`, `31aa9a1fe8`, `d34d7d441c`): Battle.net authenticator (`bnetserver/login/authenticator`), `battlenet_accounts.totp_secret`, `.bnetaccount set 2fa`, `HandleFailedLogin`; SQL `2026_12_17_01_auth.sql` (auth) и `2026_12_17_01_world_bnetaccount_2fa.sql` (world: команда) — применены, записаны в updates
- [ ] Собрать worldserver и bnetserver с портами #32117/#32214 (сборка невозможна, пока worldserver запущен с игроком) и перезапустить
- [ ] #32218/#32217/#32221/#32223 — проверены, в ветке есть (коммит `ce6b8df7c6`)
- [ ] Проверить остальные PR: #32218 (TempSummon visible template override), #32217 (mechanical pets), #32221 (Lindie splines), #32223 (A Cry For Help escort)
- [ ] Прогнать старые issues master (более старые, чем 01.12.2026) на актуальность
- [ ] Принято решeние: GitHub-токена для создания issues/PR в нашем репозитории нет — issues/PR оформляю в виде отметок в этом файле

