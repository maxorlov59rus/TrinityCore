/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU General Public License as published by the
 * Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
 * more details.
 *
 * You should have received a copy of the GNU General Public License along
 * with this program. If not, see <http://www.gnu.org/licenses/>.
 */
/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * AlliedRaces/nightborne_gossip.cpp — раса 27 (Ночнорождённые).
 *
 * Госсип-обработчик Талайсры (entry 97140, меню 901001).
 *
 * Меню хранится в БД (gossip_menu / gossip_menu_option), поэтому пункты
 * приходят клиенту без нашего участия. Скрипт обрабатывает ВЫБОР пункта:
 * OnGossipSelect получает OrderIndex пункта (NPCHandler.cpp:263), по нему
 * находим строку меню и берём её OptionID как номер действия.
 *
 * Пункты меню 901001:
 *   0 — Я слушаю.
 *   1 — Расскажи о Сурамаре.
 *   2 — Что нужно сделать?
 *   3 — До встречи.
 */

#include "ScriptMgr.h"
#include "Player.h"
#include "Creature.h"
#include "ScriptedGossip.h"
#include "Log.h"

namespace AlliedRaces
{
    constexpr uint32 NPC_THALYSSRA   = 97140;
    constexpr uint32 MENU_THALYSSRA  = 901001;
    constexpr uint32 QUEST_NIGHTBORNE_PACT = 40123;

    constexpr uint32 OPT_LISTEN       = 0;
    constexpr uint32 OPT_ABOUT_SURAMAR = 1;
    constexpr uint32 OPT_TO_DO         = 2;
    constexpr uint32 OPT_BYE           = 3;

    class npc_thalyssra_start : public CreatureAI
    {
    public:
        explicit npc_thalyssra_start(Creature* creature) : CreatureAI(creature) { }

        void UpdateAI(uint32 /*diff*/) override { }

        bool OnGossipSelect(Player* player, uint32 menuId, uint32 optionId) override
        {
            if (!player)
                return false;

            if (menuId != MENU_THALYSSRA && me->GetEntry() != NPC_THALYSSRA)
                return false;

            TC_LOG_INFO("scripts", "Thalyssra gossip select: guid={} menu={} option={}",
                        player->GetGUID().ToString(), menuId, optionId);

            switch (optionId)
            {
                case OPT_LISTEN:
                    me->Say("Тише. Стены Шал'Арана слушают не хуже ночных стражей.", LANG_UNIVERSAL, player);
                    break;

                case OPT_ABOUT_SURAMAR:
                    me->Say("Сурамар пал не от меча, а от жажды. Ночной Колодец дал нам вечность — и отнял волю.", LANG_UNIVERSAL, player);
                    break;

                case OPT_TO_DO:
                {
                    Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_NIGHTBORNE_PACT);
                    if (!quest)
                    {
                        TC_LOG_ERROR("scripts", "Thalyssra: quest {} not found", QUEST_NIGHTBORNE_PACT);
                        me->Say("Боюсь, мне нечего тебе поручить прямо сейчас.", LANG_UNIVERSAL, player);
                        break;
                    }

                    if (player->GetQuestStatus(QUEST_NIGHTBORNE_PACT) == QUEST_STATUS_NONE && player->CanAddQuest(quest, true))
                        player->AddQuestAndCheckCompletion(quest, me);
                    else
                        me->Say("Нам нужны глаза в городе и руки в порту. Начни с того, что найдёшь подходящих союзников.", LANG_UNIVERSAL, player);
                    break;
                }

                case OPT_BYE:
                    break;

                default:
                    return false;
            }

            CloseGossipMenuFor(player);
            return true;
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (Player* player = who->ToPlayer())
            {
                if (player->GetQuestStatus(42487) == QUEST_STATUS_INCOMPLETE && me->IsWithinDistInMap(player, 12.0f))
                    player->KilledMonsterCredit(97140);
            }
        }
    };
}

void AddSC_AlliedRacesGossip()
{
    new GenericCreatureScript<AlliedRaces::npc_thalyssra_start>("npc_thalyssra_start");
}
