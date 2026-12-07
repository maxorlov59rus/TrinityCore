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

/* ScriptData
SDName: zone_oribos
SD%Complete: 20
SDComment: Oribos (map 2222). Gossip menus of the NPCs below are stored in the world
           database (creature_template_gossip), so this script only adds the scripted
           behaviour that data cannot express. Verified against DB on 2026-12-06:
           156769 Keeper Ta'hult - menu 26982, npcflag 129 (gossip + vendor)
           156791 Keeper Ta'saran - menu 26135, npcflag 3
           158281 Greeter Mnemis  - menu 24642 (-> 25892), npcflag 3, creature_text 0 and 1
           158653 Prince Renathal - menu 25001, npcflag 3
           169999 Spirit Obelisk  - menu 25872 ("Return me to life."), npcflag 16385
SDCategory: Oribos
EndScriptData */

#include "Creature.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

enum OribosNpcs
{
    NPC_GREETER_MNEMIS      = 158281,
    NPC_KEEPER_TAHULT       = 156769,
    NPC_KEEPER_TASARAN      = 156791,
    NPC_PRINCE_RENATHAL     = 158653,
    NPC_SPIRIT_OBELISK      = 169999,
};

enum MnemisTexts
{
    SAY_MNEMIS_GREETING     = 0,
    SAY_MNEMIS_FAREWELL     = 1,
};

// Greeter Mnemis - greets the player with the anima status and says goodbye on leaving the menu.
struct npc_greeter_mnemis : public ScriptedAI
{
    npc_greeter_mnemis(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        bool const firstTalk = !me->IsWithinDistInMap(player, 5.0f) ? false : true;
        if (firstTalk)
            Talk(SAY_MNEMIS_GREETING, player);

        ClearGossipMenuFor(player);
        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        Talk(SAY_MNEMIS_FAREWELL, player);
        CloseGossipMenuFor(player);
        return true;
    }
};

// Spirit Obelisk - resurrections are handled by the core (GossipOptionNpc::SpiritHealer,
// Player.cpp), the script only keeps the NPC from being used by living players.
struct npc_spirit_obelisk : public ScriptedAI
{
    npc_spirit_obelisk(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (!player->isDead())
        {
            player->GetSession()->SendNotification("The obelisk answers only to the fallen.");
            CloseGossipMenuFor(player);
            return true;
        }

        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }
};

void AddSC_zone_oribos()
{
    RegisterCreatureAI(npc_greeter_mnemis);
    RegisterCreatureAI(npc_spirit_obelisk);
}
