# Правила проекта (TrinityCore2 / Midnight 12.x)

Этот файл — единственный источник правил работы в репозитории. Читать в начале каждой сессии.

## Ветки

- Вся текущая работа ведётся в ветке `build`.
- `build` содержит все рабочие ветки: `INSTANCE`, `AlliedRaces`, `ALLBUILD`, `races`, `db_exiles_reach`, `gilneas`, `legion_dh`, и синхронизирована с `upstream/master`.
- `clean_master` — чистая ветка от `upstream/master` (совпадает с `origin/master`). В неё попадает только реализованный и проверенный контент.
- Под каждый портируемый блок контента заводится отдельная ветка от `clean_master`; после тестов блок вливается в `clean_master`.

## Коммиты

- Коммиты предпочтительно через GitHub Desktop (`C:\Users\Orel\AppData\Local\GitHubDesktop\GitHubDesktop.exe`).
- Коммитить только по явной просьбе; сообщения — по существу изменения.

## Данные и ID

- Не выдумывать entry/spell/gameobject ID. Источники: БД `world`/`hotfixes`, клиентские DB2, история git.
- Если ID нигде не определён — фиксировать как блокер, а не подставлять значение.
- Wowhead открывать только в Яндекс.Браузере (`C:\Program Files\Yandex\YandexBrowser\Application\browser.exe`); прямой webfetch даёт 403.

## База данных

- `C:\Program Files\MySQL\MySQL Server 8.4\bin\mysql.exe`, пользователь `trinity`, пароль `trinity`, БД `world`, `hotfixes`.
- В PowerShell нет `<`-редиректа: использовать `Get-Content -Raw файл | & mysql ...`.

## Сборка

- vcvars64: `C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat`.
- Сборка через `ninja -C build worldserver`.
- `WITH_WARNINGS_AS_ERRORS=OFF`.
- Временное исключение сломанного legacy-файла — обёртка `#if 0 // TEMPORARILY EXCLUDED ... #endif`, с пометкой причины.

## Процесс

- Не больше 2 параллельных тяжёлых действий (ограничение памяти).
- Отвечать на языке пользователя (русский).
- Не трогать драктиров (решение пользователя).
- Прерванную отладку (Ханико/Зул'джара) не возобновлять без явной просьбы.
