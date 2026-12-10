-- Dragon Soul (map 967): the Wyrmrest escort NPCs were shipped with StandState = 7 (dead),
-- so they appeared as corpses while still offering gossip, quests and vendor stock.
UPDATE `creature_template_addon` SET `StandState` = 0
WHERE `entry` IN (27935, 27938, 27940, 27943, 57682, 58036) AND `StandState` = 7;
