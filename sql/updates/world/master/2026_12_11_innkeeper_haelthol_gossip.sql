-- Issue 28730: Innkeeper Haelthol (19232) showed "browse your goods" twice instead of "make this inn your home".
-- His innkeeper option carried GossipNpcOptionID 28861 (a vendor interaction), while every other innkeeper
-- option in gossip_menu_option has this column NULL and relies on OptionNpc = 5 (Binder).

UPDATE `gossip_menu_option` SET `GossipNpcOptionID` = NULL
WHERE `MenuID` = 7949 AND `OptionID` = 0 AND `GossipNpcOptionID` = 28861;
