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

#include "Creature.h"
#include "CreatureAI.h"
#include "GossipDef.h"
#include "Log.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"

enum HousingTutorialData
{
    QUEST_MY_FIRST_HOME             = 91863,
    NPC_KILL_CREDIT_GREET_STEWARD   = 249851,
    NPC_KILL_CREDIT_ASK_STEWARD     = 248857,
    GOSSIP_ACTION_ASK_TO_JOIN       = 1001,
};

// 233063 Lyssabel Dawnpetal / 233708 Tocho Cloudhide — housing tutorial stewards.
// Credit the tutorial objectives through the existing quest/gossip APIs.
struct npc_housing_steward : public CreatureAI
{
    npc_housing_steward(Creature* creature) : CreatureAI(creature) { }

    void UpdateAI(uint32 /*diff*/) override { }

    bool OnGossipHello(Player* player) override
    {
        if (!player)
            return false;

        player->KilledMonsterCredit(NPC_KILL_CREDIT_GREET_STEWARD);
        player->TalkedToCreature(me->GetEntry(), me->GetGUID());
        TC_LOG_DEBUG("scripts", "npc_housing_steward: player {} greeted steward {}",
            player->GetGUID().ToString(), me->GetEntry());

        bool const onTutorial = player->GetQuestStatus(QUEST_MY_FIRST_HOME) == QUEST_STATUS_INCOMPLETE;
        if (onTutorial)
        {
            InitGossipMenuFor(player, 0);
            if (me->IsQuestGiver())
                player->PrepareQuestMenu(me->GetGUID());
            AddGossipItemFor(player, GossipOptionNpc::None,
                "Ask the steward to become your neighbor.",
                GOSSIP_SENDER_MAIN, GOSSIP_ACTION_ASK_TO_JOIN);
            SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, me->GetGUID());
            return true;
        }

        return false; // default gossip / quest menu
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (GetGossipActionFor(player, gossipListId) == GOSSIP_ACTION_ASK_TO_JOIN)
        {
            player->KilledMonsterCredit(NPC_KILL_CREDIT_ASK_STEWARD);
            player->CompleteQuest(QUEST_MY_FIRST_HOME);
            CloseGossipMenuFor(player);
            return true;
        }

        CloseGossipMenuFor(player);
        return true;
    }
};

void AddSC_npc_housing_steward()
{
    RegisterCreatureAI(npc_housing_steward);
}
