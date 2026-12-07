-- Allied race start overrides: enable the playable start on map 2175 for allied races
-- the server already knows (race_unlock_requirement) but whose allied_race_start_override.enabled=0.
-- Races: 27,28,29,30,31,34,35,36,37 (BfA allied) + 84,85,86,91 (Dracthyr/Earthen).

UPDATE `allied_race_start_override` SET `enabled`=1 WHERE `race` IN (27,28,29,30,31,34,35,36,37,84,85,86,91);