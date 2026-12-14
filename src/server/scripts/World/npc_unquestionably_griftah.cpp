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
#include "Housing.h"
#include "InitiativeManager.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"

enum UnquestionablyGriftahAction
{
    GOSSIP_ACTION_GRIFTAH_LOCKED = 1
};

// Unquestionably Griftah (267870): hidden vendor of the Amani endeavor.
// Opens his wares only after 4 milestones of the endeavor or once it is completed.
struct npc_unquestionably_griftah : public CreatureAI
{
    npc_unquestionably_griftah(Creature* creature) : CreatureAI(creature) { }

    void UpdateAI(uint32 /*diff*/) override { }

    bool OnGossipHello(Player* player) override
    {
        if (!player)
            return false;

        uint64 neighborhoodGuid = player->GetActiveEndeavorNeighborhood();
        if (!neighborhoodGuid)
        {
            if (Housing* housing = player->GetHousing())
                neighborhoodGuid = housing->GetNeighborhoodGuid().GetCounter();
        }

        if (neighborhoodGuid && sInitiativeManager.IsGriftahUnlocked(neighborhoodGuid))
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
        uint32 action = GetGossipActionFor(player, gossipListId);
        if (action == GOSSIP_ACTION_GRIFTAH_LOCKED)
            CloseGossipMenuFor(player);
        return true;
    }
};

void AddSC_npc_unquestionably_griftah()
{
    RegisterCreatureAI(npc_unquestionably_griftah);
}
