-- Dragon Soul: Morchok encounter trash loot (Earthen Destroyer, Earthen Soldier, Ancient Water Lord, Twilight Siege Captain)
-- Item ids taken from Wowhead (ru) for NPC 57158.
UPDATE `creature_template_difficulty` SET `LootID` = 57158 WHERE `Entry` IN (57158, 57159, 57160, 57280);

DELETE FROM `creature_loot_template` WHERE `Entry` = 57158;

INSERT INTO `creature_loot_template` (`Entry`, `ItemType`, `Item`, `Chance`, `QuestRequired`, `LootMode`, `GroupId`, `MinCount`, `MaxCount`, `Comment`) VALUES
(57158, 0, 71999, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Leggings of Nature\'s Champion'),
(57158, 0, 72000, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: World Mender\'s Pants'),
(57158, 0, 72001, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Plans: Pyrium Legplates of Purified Evil'),
(57158, 0, 72002, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Lavaworm Leggings'),
(57158, 0, 72003, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Dreamwraps of the Light'),
(57158, 0, 72004, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Bracers of Unconquered Power'),
(57158, 0, 72005, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Deathscale Leggings'),
(57158, 0, 72006, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Blade Shadow Leggings'),
(57158, 0, 72007, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Leggings of the Fractured Earth'),
(57158, 0, 72008, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Bracers of Eradication'),
(57158, 0, 72009, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Thunderous Deathscale Bracers'),
(57158, 0, 72010, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Blade Shadow Bracers'),
(57158, 0, 72011, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Pattern: Slayer\'s Bracers'),
(57158, 0, 72012, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Plans: Unyielding Destroyer Legguards'),
(57158, 0, 72013, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Plans: Foundations of Courage'),
(57158, 0, 72014, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Plans: Bracers of the Savior'),
(57158, 0, 72015, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Plans: Bracers of Destructive Strength'),
(57158, 0, 72016, 1.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Plans: Titanic Guardian Bracers'),
(57158, 0, 77192, 0.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Ruinblaster Shotgun'),
(57158, 0, 77938, 0.5, 0, 1, 0, 1, 1, 'Dragon Soul trash - Dragonfire Orb'),
(57158, 0, 78878, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Spine of a Thousand Cuts'),
(57158, 0, 78879, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Girdle of Unyielding Truth'),
(57158, 0, 78882, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Nightblind Cinch'),
(57158, 0, 78884, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Fungal Dreamer\'s Belt'),
(57158, 0, 78885, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Dragonmaw Waistband'),
(57158, 0, 78886, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Belt of Ghostly Grace'),
(57158, 0, 78887, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Girdle of Soulful Mending'),
(57158, 0, 78888, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Bloodbone Wristguards'),
(57158, 0, 78889, 1.0, 0, 1, 1, 1, 1, 'Dragon Soul trash - Plate Belt of the Corrupted Future');
