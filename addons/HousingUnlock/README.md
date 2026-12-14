# Housing Unlock

Клиентский аддон для приватного сервера TrinityCore (ветка `prs_impl`, клиент 12.1.5).
Client-side addon for a TrinityCore private server (`prs_impl` branch, 12.1.5 client).

---

## Зачем / Why

**RU.** Клиент гасит кнопку жилья и панель `H`, потому что `C_Housing.IsHousingServiceEnabled()`
возвращает `false`. Сервер этот флаг поднять не может: событие
`HOUSING_SERVICES_AVAILABILITY_UPDATED` поднимает сама C-часть клиента, отдельного пакета под него
в протоколе нет. Аддон подменяет проверку в Lua и возвращает кнопке микроменю рабочее состояние.

**EN.** The client disables the housing button and the `H` panel because
`C_Housing.IsHousingServiceEnabled()` returns `false`. The server cannot raise that flag: the
`HOUSING_SERVICES_AVAILABILITY_UPDATED` event is fired by the client's C code and no packet maps to
it. This addon overrides the check in Lua and re-enables the micro menu button.

Проверки, которые обходятся / The guarded checks:
`Interface/AddOns/Blizzard_MicroMenu/Mainline/MainMenuBarMicroButtons.lua`
(`HousingMicroButtonMixin:UpdateMicroButton`) и
`Interface/AddOns/Blizzard_HousingEventHandler/Blizzard_HousingEventHandler.lua`
(`HousingFramesUtil.ToggleHousingDashboard`).

---

## Установка / Installation

**RU**

1. Скопируйте папку `HousingUnlock` целиком в
   `<папка игры>\_retail_\Interface\AddOns\`, чтобы получилось
   `...\Interface\AddOns\HousingUnlock\HousingUnlock.toc`.
2. Запустите игру и на экране выбора персонажа откройте список аддонов: `Housing Unlock` должен быть
   включён. Если клиент считает аддон устаревшим — включите «Загружать устаревшие аддоны» или
   добавьте в `WTF\Config.wtf` строку `SET checkAddonVersion "0"`.
3. Войдите в мир и нажмите `H`.

**EN**

1. Copy the whole `HousingUnlock` folder into `<game folder>\_retail_\Interface\AddOns\`, so that
   `...\Interface\AddOns\HousingUnlock\HousingUnlock.toc` exists.
2. Start the game, open the addon list on the character screen and make sure `Housing Unlock` is
   enabled. If the client marks it out of date, tick "Load out of date AddOns" or add
   `SET checkAddonVersion "0"` to `WTF\Config.wtf`.
3. Log in and press `H`.

---

## Команда / Slash command

```
/hunlock
```

**RU.** Принудительно применяет подмену и открывает панель напрямую, минуя серую кнопку. В чат
пишется `dashboard opened` либо `Blizzard_HousingDashboard did not load`, если клиентский аддон
панели не загрузился.

**EN.** Re-applies the override and opens the dashboard directly, bypassing the disabled button.
Prints `dashboard opened`, or `Blizzard_HousingDashboard did not load` when the Blizzard dashboard
addon failed to load.

---

## Удаление / Removal

**RU.** Удалите папку `Interface\AddOns\HousingUnlock` и, при необходимости, строку
`SET checkAddonVersion "0"` из `WTF\Config.wtf`.
**EN.** Delete `Interface\AddOns\HousingUnlock` and, optionally, the `SET checkAddonVersion "0"`
line from `WTF\Config.wtf`.

---

## Кредиты / Credits

**RU.**

- Идея и реализация обхода: подготовлено в рамках работы над housing для форка TrinityCore
  (ветка `prs_impl`) с помощью MultiTool.
- Точки вмешательства найдены по открытым исходникам интерфейса WoW
  (репозиторий `Ketho/wow-ui-source-standard-ptr`), файлы `Blizzard_MicroMenu` и
  `Blizzard_HousingEventHandler`.
- Серверная часть (дома, районы, декор, фрагменты `FHousingPlayerHouse_C` и
  `PlayerHouseInfoComponent_C`) — код проекта TrinityCore, изменённый в рамках этой же задачи.

**EN.**

- Concept and implementation: prepared while working on housing for the TrinityCore fork
  (`prs_impl` branch) with MultiTool.
- Hook points located via the public WoW interface sources
  (`Ketho/wow-ui-source-standard-ptr`), files `Blizzard_MicroMenu` and
  `Blizzard_HousingEventHandler`.
- Server side (houses, neighborhoods, decor, `FHousingPlayerHouse_C` and
  `PlayerHouseInfoComponent_C` fragments) is the TrinityCore project code, modified as part of the
  same task.

---

## Ограничения / Limitations

**RU.** Аддон снимает только клиентский запрет на открытие панели. Данные внутри панели (уровень,
favor, бюджеты, декор) приходят с сервера, поэтому пустые вкладки означают проблему на серверной
стороне, а не в аддоне.

**EN.** The addon only lifts the client-side block on opening the panel. The data inside it (level,
favor, budgets, decor) comes from the server, so empty tabs mean a server-side problem, not an addon
problem.
