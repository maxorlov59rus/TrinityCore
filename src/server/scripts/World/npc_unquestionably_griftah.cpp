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
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"

enum UnquestionablyGriftahData
{
    QUEST_GRIFTAH_CONTACT_1 = 95387,
    QUEST_GRIFTAH_CONTACT_2 = 901001,
    QUEST_GRIFTAH_CONTACT_3 = 901002,
    QUEST_GRIFTAH_CONTACT_4 = 901003,
    GOSSIP_ACTION_GRIFTAH_LOCKED = 1
};

// Unquestionably Griftah (267870): hidden quest giver of the neighborhood endeavor.
// Until the player starts one of his quests, show the locked gossip message.
struct npc_unquestionably_griftah : public CreatureAI
{
    npc_unquestionably_griftah(Creature* creature) : CreatureAI(creature) { }

    void UpdateAI(uint32 /*diff*/) override { }

    bool OnGossipHello(Player* player) override
    {
        if (!player)
            return false;

        bool const unlocked =
            player->GetQuestStatus(QUEST_GRIFTAH_CONTACT_1) != QUEST_STATUS_NONE ||
            player->GetQuestStatus(QUEST_GRIFTAH_CONTACT_2) != QUEST_STATUS_NONE ||
            player->GetQuestStatus(QUEST_GRIFTAH_CONTACT_3) != QUEST_STATUS_NONE ||
            player->GetQuestStatus(QUEST_GRIFTAH_CONTACT_4) != QUEST_STATUS_NONE;
        if (unlocked)
            return false; // default gossip with quests

        InitGossipMenuFor(player, 0);
        AddGossipItemFor(player, GossipOptionNpc::None,
            "Not yet, friend. Come back when our neighborhood's endeavor is further along.",
            GOSSIP_SENDER_MAIN, GOSSIP_ACTION_GRIFTAH_LOCKED);
        SendGossipMenuFor(player, DEFAULT_GOSSIP_MESSAGE, me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (GetGossipActionFor(player, gossipListId) == GOSSIP_ACTION_GRIFTAH_LOCKED)
            CloseGossipMenuFor(player);
        return true;
    }
};

void AddSC_npc_unquestionably_griftah()
{
    RegisterCreatureAI(npc_unquestionably_griftah);
}
