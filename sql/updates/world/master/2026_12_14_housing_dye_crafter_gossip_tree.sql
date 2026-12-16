-- Helmi Cooper (255126): the dye-station answer opens a follow-up menu with the
-- profession answers, as in retail; the menu body itself is not resolvable by the
-- client (its npc_text/broadcast ids are server-side only), so every answer is
-- delivered through the option box text, which the server sends as a raw string.
UPDATE `gossip_menu_option` SET `ActionMenuID` = 50001, `BoxCoded` = 0, `BoxMoney` = 0,
`BoxText` = 'Боюсь, пользоваться станцией красителей можно только при навыке алхимии или начертания.'
WHERE `MenuID` = 41379 AND `OptionID` = 1;

UPDATE `gossip_menu_option` SET `ActionMenuID` = 0, `BoxCoded` = 0, `BoxMoney` = 0,
`BoxText` = 'Можно поискать на аукционе в Штормграде: алхимики и писцы охотно продают излишки. Или спросите знакомых ремесленников.'
WHERE `MenuID` = 41379 AND `OptionID` = 2;

DELETE FROM `gossip_menu_option` WHERE `MenuID` = 50001;
INSERT INTO `gossip_menu_option` (`MenuID`,`GossipOptionID`,`OptionID`,`OptionNpc`,`OptionText`,`BoxCoded`,`BoxMoney`,`BoxText`,`ActionMenuID`,`VerifiedBuild`) VALUES
(50001, 0, 1, 0, 'Где можно выучиться начертанию?', 0, 0, 'Я обучу основам: этого хватит для станции красителей. Настоящие писцы ждут в Штормграде, в лавке "Писец Штормграда" у Торговой площади.', 0, 70961),
(50001, 0, 2, 0, 'Где можно выучиться алхимии?', 0, 0, 'Основы я преподам сама. Дальше — в Штормграде, в лавке "Алхимические нужды" восточнее Святилища волшебников.', 0, 70961),
(50001, 0, 3, 0, 'Спасибо!', 0, 0, NULL, 41379, 70961);
