-- 2026_12_24_07_world_parhelion_plaza_venomborne_serpentogenesis.sql
-- Паргелия (zone 16542): полная боевка Replicating Venomborne (270824)
--
-- Пробел: SQL 2026_12_23_06 добавил SmartAI 270824 только 2 периодических
-- каста (Гидра-удар 1289224, Ядовитые брызги 1303316). Ритейл-боевка
-- (Icy Veins / Method) содержит третью механику:
--   Serpentogenesis (spell 1303330): инстант, 60 ярд, эффект Summon
--   (Lesser Venomborne 263118). Если адды живы к следующему касту,
--   они ЛЕЧАТ босса на % от его максимума HP — аддов надо сжигать.
--
-- Прe-чек перед применением (ожидание: 2 строки от SQL 12_23_06, id 0 и 1):
--   SELECT source_type, id, event_type, action_type, action_param1
--   FROM smart_scripts WHERE entryorguid = 270824 AND source_type = 0;
-- Если id 2 уже занят или у 270824 ScriptName (не SmartAI) — не применять.
--
-- Допущения (помечено при calibr. smoke):
--   - таймер: первый каст 20 с, повтор 35-40 с (ритейл-таймер не документирован);
--   - призыв адда resolving по эффекту spell 1303330 из dbc клиента 12.1.7,
--     шаблон 263118 в creature_template есть (VerifiedBuild 69497).

SET @CGUID := 270824;

DELETE FROM smart_scripts
WHERE source_type = 0 AND entryorguid = @CGUID AND id = 2;

INSERT INTO smart_scripts
  (entryorguid, source_type, id, link,
   event_type, event_phase_mask, event_chance, event_flags,
   event_param1, event_param2, event_param3, event_param4,
   action_type, action_param1, action_param2, action_param3,
   action_param4, action_param5, action_param6,
   target_type, target_param1, target_param2, target_param3,
   target_param4, target_x, target_y, target_z, target_o, comment)
VALUES
  (@CGUID, 0, 2, 0,
   0, 0, 100, 0,
   20000, 25000, 35000, 40000,
   11, 1303330, 0, 0,
   0, 0, 0,
   2, 0, 0, 0,
   0, 0, 0, 0, 0,
   'Replicating Venomborne - Cast Serpentogenesis (суммон Lesser Venomborne; адды лечат босса, если живы к следующему касту — механика в C++, calibr. smoke)');

-- ВНЕ SmartAI (нужен C++/клиент-сессия):
--   1) лечение босса живыми Lesser Venomborne при повторном Serpentogenesis
--      (в SmartAI не выражается — помечено в реестре «Механики»);
--   2) количество и расстановка призывов — сверить таргетом в клиент-сессии.

-- ROLLBACK
-- DELETE FROM smart_scripts
-- WHERE source_type = 0 AND entryorguid = 270824 AND id = 2;
