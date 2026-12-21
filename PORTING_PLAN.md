# План портирования TrinityCore2 (ветка `prs_impl`, цель — Midnight 12.1.7)

Составлен 21.12.2026 по результатам анализа:
- списка форков `https://github.com/TrinityCore/TrinityCore/forks?include=active&page=1&period=6mo&sort_by=last_updated` — просмотрены все страницы (`active_forks_6mo.txt`: 207 форков, `active_forks_diff.txt`: 187 веток);
- кандидатов с коммитами впереди нашего merge-base (`fork_candidates.txt`: 31, `fork_report.txt`: 30);
- открытых PR и issues `TrinityCore/TrinityCore` (master) — срез на 17–20.12.2026;
- текущего состояния `README.md`, коммитов `prs_impl` и SQL-баз.

## 0. Правила работы

1. **Правило C++ ↔ SQL**: если для C++-порта не хватает SQL — создаём его; если SQL-порту не хватает C++ — реализуем C++. Порт считается завершённым только при наличии обеих частей.
2. SQL размещать в `sql/updates/<db>/master/YYYY_MM_DD_<NN>_<описание>.sql` (для auth/characters/world/hotfixes — соответствующий каталог), имя по дате и смыслу, без шаблонов `9999_99_99_*`. Порядок: проверить схему, применить к БД, убедиться, что имя попало в таблицу `updates` (или применить штатным DB-апдейтером).
3. Перед сборкой останавливать `worldserver`/`bnetserver`, после — перезапускать и проверять `Server.log` до `ready...`; сборка на этой машине идёт с `-j 2` из-за ограничения памяти.
4. Каждый порт: отдельный коммит с указанием источника (форк/PR/issue), после сборки — отметить результат в `README.md` и в этом плане.
5. GitHub API имеет лимиты; issues/PR при необходимости проверять через HTML-страницы, Wowhead — в Яндекс.Браузере (встроенный получает капчу).

## 1. Подготовительный этап (синхронизация)

- [x] Влить `upstream/master` (`2f80056a59`, `fedf0f2a01`) и `roleplay/master` `e83b0bcc5b` (`50074b963a`).
- [x] Восстановить потерянные при merge правки и довести сборку `worldserver` до успеха: `75f4433652`, `3b70dd741e`, `8a746c3f26`.
- [ ] Поддерживать актуальность: при каждом обновлении форка/PR повторять merge `upstream/master` + `roleplay/master`, сборку и проверку SQL.
- [ ] Перед следующим merge проверить `sql/updates/world/master`: два файла roleplay-мержа (`2026_09_27_01_world_housing.sql`, `2026_09_27_02_world_housing_charter.sql`) не записаны в `world.updates`, хотя данные в БД уже присутствуют; не применять вслепую, сначала подтвердить эквивалентность.

## 2. Форки TrinityCore: что уже взято и что проверять дальше

Уже влиты/портированы:
- `KamiliaBlow/RoleplayCore` (`e83b0bcc5b`) — влит в `prs_impl`;
- `kolyanok/TrinityCore` (ветки `kolyanok/*`, `db_exiles_reach`) — портированы Exiles Reach (коммит `ce6b8df7c6`), исправлены хуки `GameObjectAI::OnQuestObjectiveCredit` / `ModifyUseSpellCast` (`3b70dd741e`); 21.12.2026 портирована ветка `kolyanok/feat/quest-item-usability` (`4eb760b4ff`: обработчик `CMSG_QUERY_QUEST_ITEM_USABILITY`; SQL-условия уже были в `2026_12_09_exilesreach_first_aid_part1.sql`); 21.12.2026 портирована `kolyanok/publish/stolen-supplies-r24` (`998de26887`: `go_exiles_reach_treasure`, SQL `2026_12_21_01_world_exiles_reach_treasures.sql`); 21.12.2026 портирована `kolyanok/publish/harpy-roost-r24` (`079aa147b4`, `329fc243d7`: Harpy Roost, SmartAI-речь, SQL `2026_12_21_02_world_exiles_reach_harpy_roost.sql` и `2026_12_21_03_world_exiles_reach_harpy_speech.sql`); проверить оставшиеся ветки `kolyanok/fix/*`, `kolyanok/review/*` на предмет новых коммитов.

- `itwyceo/TrinityCore-12.1.5` (`master` @ `26f900b452`, `My-TrinityCore-12.1.5` @ `4c88f106dd`) — портированы: `WorldSession.cpp` (DEBUG вместо ERROR для `SMSG_TALENTS_INVOLUNTARILY_RESET`), `Player::InitTalentForLevel` (сброс только при наличии талантов), `QUEST_SPECIAL_FLAGS_REPEATABLE_BLUE_ICON`, Gilneas-исключения 34916/34884 (map 654) в `Creature.cpp`/`Object.cpp`/`Unit.cpp`, `Player::UpdateInventorySlotCount` (сохранение loaded slots и `PLAYER_LOCAL_FLAG_ACCOUNT_SECURED`), `ServiceBase::LogUnimplementedServerMethod` (DEBUG). Не портированы: Eluna (`4c6fa5b6fb`), `CleanupPool`-сортировка сумок (в `HEAD` уже есть upstream-реализация `HandleSortBags`), `.modify bagslots`, `CMSG_NETEASE_SDK_TELEMETRY` (CN-специфичный), `.go`-fallback (уже был в `cs_go.cpp:65`).

Очередь аудита форков (по `fork_report.txt`, коммиты впереди merge-base):

| Приоритет | Форк | AHEAD | Что делать |
|---|---|---|---|
| 2 | `aquadeus/TrinityCore` | 63 | Продолжить разбор: PR #32237 (Dealer Xy'exa) уже портирован; вытащить остальные инстансы/механики Midnight и Shadowlands |
| 2 | `itwyceo/TrinityCore-12.1.5` | 42 | Проверено: совместимые core-правки портированы (`26f900b452`, `4c88f106dd`); остальное — Eluna/кастомные скрипты (см. выше) |
| 2 | `taylorfrey529-ai/TrinityCore-Rewire` | 32 | Проверить характер изменений (rewire/ядро), взять применимые исправления |
| 2 | `Oreocide/TrinityCore` | 214 | Просмотреть историю по Midnight (12.x), отобрать скрипты подземелий/рейдов и исправления ядра |
| 2 | `PSIFAK/TrinityCore_old` | 243 | Проверить, есть ли актуальные для 12.x скрипты/квесты; форк помечен `_old`, брать только проверяемое |
| 2 | `MagiDraconis/TrinityCore` | 108 | Проверить контент Midnight/DF/SL, опкоды и SQL |
| 3 | `AsuraCORE/AsuraCORE` | 20 | Проверить 20 коммитов на контент и ядро |
| 3 | `Ghostopheles/TrinityCore` | 20 | То же |
| 3 | `zdbook/TrinityCore` | 15 | То же |
| 3 | `opencnnet/TrinityCore` | 13 | То же |
| 3 | `funjoker/TrinityCore` | 8 | Малый объём — быстрый просмотр |
| 3 | `ReflexIdentity/TrinityCore` | 8 | То же |
| 3 | `xa8et67/TrinityCore` | 6 | То же |
| 3 | `g992/TrinityCore` | 5 | То же |
| 3 | `HenricHuntsman/TrinityCore` | 4 | То же |
| 3 | `thomasjteachey/TrinityCore112` | 3 | То же (проверить совместимость 12.1.x) |
| 3 | `whtiehack/TrinityCore` | 3 | То же |
| 3 | `alexeovf/TrinityCore` | 3 | То же |
| 3 | `curiosity-tests/TrinityCore` | 3 | То же |
| 3 | `Fatliner/TrinityCore` | 3 | То же |
| 4 | `ostan12/TrinityCore` | 2 | Быстрый просмотр |
| 4 | `coldRaven777/TrinityCore` | 2 | То же |
| 4 | `avocadolawl/TrinityCore` | 1 | То же |
| 4 | `Onisou/WiW-Midnuts` | 1 | То же |
| 4 | `Smerdokryl/TrinityCore` | 1 | То же |
| 4 | `Lexxisss/TrinityCore` | 1 | То же |
| 4 | `jeffsreynolds/acwow` | 1 | То же |
| 5 | `Belitharian/TrinityCore` | 13409 | Большое расхождение (вероятно, старый/переписанный форк) — анализировать выборочно, только по темам Midnight; не мержить вслепую |
| 5 | `stevebone/StefalWoW` | 1832 | Большой форк с собственными системами — выборочный поиск контента Midnight/SL/DF |
| 5 | `Eluna-Ports/ElunaTrinityCore` | FETCH_FAIL | Повторить fetch позже; проверить, есть ли актуальные скрипты Lua/Eluna, нужные для Midnight |

Порядок работы по каждому форку:
1. `git fetch --filter=blob:none <fork-url> <branch>` (в `refs/remotes/pullforks/*`), вычислить merge-base.
2. Просмотреть `git log --no-merges --oneline merge-base..fork` и изменённые пути.
3. Отобрать коммиты по темам: Midnight (квесты, локации, подземелья/рейды 12.x, housing/endeavors, опкоды, DB2/hotfixes), Shadowlands/Dragonflight/TWW (контент, доступный в клиенте Midnight), общие исправления ядра.
4. Для каждого полезного коммита — порт с C++↔SQL-проверкой, сборка, тест, отметка в README.

## 3. PR и issues TrinityCore (master)

Срез на 17–20.12.2026:
- [x] Уже портированы: #32137, #32222, #32224, #32225, #32226, #32229–#32233, #32178, #32185, #32186, #32192, #32194, #32199, #32206, #32210, #32215, #32219, #32220, #32201, #32207, #32209; issues 32174–32197 закрыты портами `db_exiles_reach`.
- [x] Портированы: #32117 (Mythic+ сезон, коммиты `0aa3122b46`, `e6cf3136d7`), #32214 (Battle.net authenticator, коммиты `1c72edf9a4`, `31aa9a1fe8`, `d34d7d441c`), #32237 (Dealer Xy'exa).
- [x] #32146 и #32147 уже реализованы в ветке; #32218, #32217, #32221, #32223 проверены — есть в `ce6b8df7c6`.
- [ ] Обновить список открытых PR master после 20.12.2026 (через HTML или API с токеном).
- [ ] Просмотреть старые открытые issues master (до 01.12.2026) на актуальность для Midnight.
- [ ] По каждому новому PR/issues: воспроизвести проблему/проверить `Validate`, портировать C++ и SQL, собрать, отметить в README.

## 4. Контент других дополнений, актуальный для Midnight

- [ ] **Shadowlands**: продолжать порт подземелий/рейдов и систем (начато с Dealer Xy'exa, #32237); проверить ветки форков и открытые PR на скрипты Shadowlands.
- [~] **Dragonflight**: перенесены кампании Zaralek/Tyr, scene templates, Dragonscale Expedition и Dracthyr-квесты (`2026_12_19_01..07`); добить недостающие локации/подземелья/квесты.
- [ ] **The War Within**: проверить наличие данных и скриптов для Midnight-клиента; портировать недостающие подземелья/квесты/системы.
- [ ] **Midnight 12.x**: housing/endeavors (текущий приоритет), новые локации/квесты/подземелья/рейды, DB2/hotfixes, опкоды; искать в форках и PR.

## 5. Порядок и критерии готовности

1. Синхронизация с upstream/roleplay и зелёная сборка `worldserver` (+ `bnetserver` при изменениях auth/bnet).
2. Форки из таблицы выше — сверху вниз, с фиксацией результата в README.
3. PR/issues master — обновление среза и порт актуального.
4. Контент Shadowlands/Dragonflight/TWW/Midnight — по мере обнаружения в форках/PR.
5. Для каждого пункта: C++ и SQL согласованы, SQL применён и записан в `updates`, сборка успешна, сервер запускается, README обновлён.
