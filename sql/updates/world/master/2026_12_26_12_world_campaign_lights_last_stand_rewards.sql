-- Quest 86852 Light's Last Stand: rewards (Wowhead / Warcraft Wiki).
SET NAMES utf8mb4;
UPDATE `quest_template` SET
  `RewardCurrencyID1`=3316, `RewardCurrencyQty1`=100,
  `RewardFactionID1`=2710, `RewardFactionValue1`=0, `RewardFactionOverride1`=50000, `RewardFactionCapIn1`=7
WHERE `ID`=86852;
