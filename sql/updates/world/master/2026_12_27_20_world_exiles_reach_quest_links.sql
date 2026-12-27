-- Exile's Reach: add missing creature quest starters and enders (Wowhead official data)
-- Exile's Reach: добавить недостающих стартеров и эндеров квестов (официальные данные Wowhead)
-- 56579/56581/58380 are QUEST_FLAGS_TRACKING_EVENT auto quests, 59969/66349 are special-cased separately
SET NAMES utf8mb4;

INSERT IGNORE INTO `creature_queststarter` (`id`, `quest`) VALUES
(156801, 58914),
(156801, 58917),
(156801, 58923),
(156801, 58953),
(156801, 58962),
(156807, 56344),
(156885, 59347),
(156886, 59352),
(156886, 59354),
(156941, 55981),
(156942, 55988),
(156960, 55989),
(156961, 55990),
(156961, 55991),
(156965, 55992),
(162943, 58915),
(162943, 59972),
(162998, 58946),
(163024, 58933),
(163108, 58960),
(163329, 59002),
(164835, 59349),
(166575, 59951),
(167179, 60174),
(167188, 59965),
(167216, 59958),
(167216, 59961),
(167216, 59967),
(167216, 59970),
(167216, 59971),
(167308, 59956),
(167309, 59954),
(167309, 59955),
(167537, 59957),
(167586, 59968);

INSERT IGNORE INTO `creature_questender` (`id`, `quest`) VALUES
(154169, 55991),
(156801, 58915),
(156801, 58933),
(156807, 59349),
(156886, 59352),
(156886, 59354),
(156941, 56344),
(156942, 55988),
(156960, 55989),
(156961, 55981),
(156961, 55992),
(156965, 55990),
(162943, 58914),
(162943, 59971),
(162998, 58923),
(162998, 58946),
(163024, 58917),
(163108, 58953),
(163108, 58960),
(163246, 58962),
(163329, 59002),
(164835, 59347),
(167179, 59958),
(167179, 60174),
(167188, 59961),
(167188, 59965),
(167212, 59957),
(167216, 59968),
(167216, 59972),
(167309, 59954),
(167309, 59955),
(167473, 59951),
(167537, 59956),
(167586, 59967);

-- Mapping (enUS / ruRU names are stored in creature_template_locale; quest names are localized in quest_template_locale):
-- starter 58914: 156801 Private Cole
-- starter 58917: 156801 Private Cole
-- starter 58923: 156801 Private Cole
-- starter 58953: 156801 Private Cole
-- starter 58962: 156801 Private Cole
-- starter 56344: 156807 Lady Jaina Proudmoore
-- starter 59347: 156885 Kee-La
-- starter 59352: 156886 Meredy Huntswell
-- starter 59354: 156886 Meredy Huntswell
-- starter 55981: 156941 Captain Garrick
-- starter 55988: 156942 Henry Garrick
-- starter 55989: 156960 Wrathion
-- starter 55990: 156961 Lady Jaina Proudmoore
-- starter 55991: 156961 Lady Jaina Proudmoore
-- starter 55992: 156965 Captain Kelra
-- starter 58915: 162943 Hjalmar the Undying
-- starter 59972: 162943 Hjalmar the Undying
-- starter 58946: 162998 Yorah
-- starter 58933: 163024 Coulston Nereus
-- starter 58960: 163108 Branven Hammerheart
-- starter 59002: 163329 Ghost Wolf
-- starter 59349: 164835 Kee-La
-- starter 59951: 166575 Crenna Earth-Daughter
-- starter 60174: 167179 Daelya Twilightsbane
-- starter 59965: 167188 Sha'zul
-- starter 59958: 167216 Grunt Throg
-- starter 59961: 167216 Grunt Throg
-- starter 59967: 167216 Grunt Throg
-- starter 59970: 167216 Grunt Throg
-- starter 59971: 167216 Grunt Throg
-- starter 59956: 167308 Bo
-- starter 59954: 167309 Herbert Gloomburst
-- starter 59955: 167309 Herbert Gloomburst
-- starter 59957: 167537 Bo
-- starter 59968: 167586 Drizza Sidestabber
-- ender 55991: 154169 Captain Garrick
-- ender 58915: 156801 Private Cole
-- ender 58933: 156801 Private Cole
-- ender 59349: 156807 Lady Jaina Proudmoore
-- ender 59352: 156886 Meredy Huntswell
-- ender 59354: 156886 Meredy Huntswell
-- ender 56344: 156941 Captain Garrick
-- ender 55988: 156942 Henry Garrick
-- ender 55989: 156960 Wrathion
-- ender 55981: 156961 Lady Jaina Proudmoore
-- ender 55992: 156961 Lady Jaina Proudmoore
-- ender 55990: 156965 Captain Kelra
-- ender 58914: 162943 Hjalmar the Undying
-- ender 59971: 162943 Hjalmar the Undying
-- ender 58923: 162998 Yorah
-- ender 58946: 162998 Yorah
-- ender 58917: 163024 Coulston Nereus
-- ender 58953: 163108 Branven Hammerheart
-- ender 58960: 163108 Branven Hammerheart
-- ender 58962: 163246 Summoned Voidwalker
-- ender 59002: 163329 Ghost Wolf
-- ender 59347: 164835 Kee-La
-- ender 59958: 167179 Daelya Twilightsbane
-- ender 60174: 167179 Daelya Twilightsbane
-- ender 59961: 167188 Sha'zul
-- ender 59965: 167188 Sha'zul
-- ender 59957: 167212 Thrall
-- ender 59968: 167216 Grunt Throg
-- ender 59972: 167216 Grunt Throg
-- ender 59954: 167309 Herbert Gloomburst
-- ender 59955: 167309 Herbert Gloomburst
-- ender 59951: 167473 Crenna Earth-Daughter
-- ender 59956: 167537 Bo
-- ender 59967: 167586 Drizza Sidestabber
