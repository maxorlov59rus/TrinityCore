-- ============================================================
-- Project Aurora for Trinity Core — 2026. Авторские права защищены.
-- Ветка: db_exiles_reach (issue TrinityCore #32191).
--
-- DB/Hotfixes: add measured ruRU duration for Herbert's introduction.
-- Измеренная длительность ruRU-озвучки для BroadcastText 196511.
-- SoundKit 157187 -> FileDataID 3587584; ресурсы клиентов 70961 и 71263
-- байт-идентичны, SHA256 357161581abc44ee89146aa2b9d687b7aa78942dcf91549c597dd34e1f7b4faa.
-- Vorbis 230654 сэмплов / 22050 Гц = 10460.498866 мс; ceil 10461 мс покрывает клип.
-- Это производные серверные метаданные, а не запись длительности от Blizzard.
-- ID 10000002 — предложенное серверное выделение, проверять по целевой БД.
-- Отрицательный VerifiedBuild сохраняет конвенцию оверрайда для 70961.
-- ruRU CascLocaleBit = 13. Английская длительность не выводится.
-- ============================================================

INSERT INTO `broadcast_text_duration`
    (`ID`,`Locale`,`Duration`,`BroadcastTextID`,`VerifiedBuild`)
SELECT 10000002,13,10461,196511,-70961
WHERE NOT EXISTS (SELECT 1 FROM `broadcast_text_duration` WHERE `BroadcastTextID`=196511 AND `Locale`=13)
  AND NOT EXISTS (SELECT 1 FROM `broadcast_text_duration` WHERE `ID`=10000002);
