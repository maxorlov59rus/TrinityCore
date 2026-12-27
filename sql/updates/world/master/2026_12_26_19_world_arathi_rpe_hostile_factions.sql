-- Враждебные мобы стартовой зоны Arathi RPE (map 2927).
-- Были FactionTemplate 35 («Дружественный»), из-за чего гноллы и другие мобы зелёные.

UPDATE `creature_template`
SET `Faction` = 14 -- FactionTemplate 14: Faction 14 «Монстр» (враждебен игрокам)
WHERE `Entry` IN (
    244669, -- Scavenging Hyena
    244670, -- Gnoll Bowblaster
    244671, -- Gnoll Ripper
    244672, -- Gnoll Bruiser (цель квеста 90882)
    244674, -- Ogre Destroyer
    244676, -- Kobold Pillager
    244682, -- Kobold Waxmancer
    244683, -- Gnoll Prowler
    244685, -- Ogre Basher
    244691, -- Gnoll Charger
    244695  -- Ettin Crusher
);
