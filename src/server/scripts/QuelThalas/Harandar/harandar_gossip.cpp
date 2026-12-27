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
SDName: harandar_gossip
SD%Complete: 70
SDComment: Harandar / Earthen start-zone NPCs (map 2694 zone 15355, map 2739 zone 15342).
           Gossip menus and texts are stored in the world database (creature_template_gossip).
           This script only adds the behaviour that data cannot express: quest kill-credits
           and scene triggers for the Harandar intro chain (89402 -> 86899 -> 86900 -> ...).
SDCategory: QuelThalas
EndScriptData */

#include "Creature.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

namespace Scripts::QuelThalas::Harandar::Gossip
{
enum HarandarQuests
{
    QUEST_HARANDAR              = 89402,
    QUEST_THE_ROOT_CAUSE        = 86899,
    QUEST_RIFT_AND_DEN          = 86901
};

enum HarandarNpcs
{
    NPC_KASSAMEH            = 238170,
    NPC_ORWEYNA             = 239522,
    NPC_HAGAR               = 245090,
    NPC_EONKA               = 240225,
    NPC_KEEM                = 243930
};

enum HarandarObjectives
{
    // Kill-credit objectives (quest_objectives)
    OBJ_ECHO_OF_HUNT_CREDIT  = 243306, // "Echo of the Hunt" - kill credit
    OBJ_ECHO_OF_CALL_CREDIT  = 243307, // "Echo of the Call" - kill credit
    OBJ_ORWEYNA_CREDIT       = 236704  // "Talk to Orweyna" (quest The Root Cause)
};

enum Actions
{
    GOSSIP_ACTION_START_HUNT   = 1,
    GOSSIP_ACTION_START_CALL   = 2,
    GOSSIP_ACTION_START_SEEDS  = 3
};

// 238170 Zur'ashar Kassameh - first trial giver. Options add the kill-credit to
// the player when they choose "start trial". The actual trials are handled by the
// world mobs (see SQL drop/loot patch); this keeps the quest progress in sync.
struct npc_harandar_kassameh : public ScriptedAI
{
    npc_harandar_kassameh(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_HARANDAR) == QUEST_STATUS_INCOMPLETE ||
            player->GetQuestStatus(QUEST_RIFT_AND_DEN) == QUEST_STATUS_INCOMPLETE)
        {
            ClearGossipMenuFor(player);
            AddGossipItemFor(player, GossipOptionNpc::None, "Первое испытание: Отголосок охоты. Докажи терпение. Начать?", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_START_HUNT);
            AddGossipItemFor(player, GossipOptionNpc::None, "Второе испытание: соперничество с хищниками и их укрощение. Начать?", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_START_CALL);
            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        }
        else
            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        uint32 const action = GetGossipActionFor(player, gossipListId);
        switch (action)
        {
            case GOSSIP_ACTION_START_HUNT:
                if (player->GetQuestStatus(QUEST_HARANDAR) == QUEST_STATUS_INCOMPLETE)
                    player->KilledMonsterCredit(OBJ_ECHO_OF_HUNT_CREDIT);
                CloseGossipMenuFor(player);
                break;
            case GOSSIP_ACTION_START_CALL:
                if (player->GetQuestStatus(QUEST_RIFT_AND_DEN) == QUEST_STATUS_INCOMPLETE)
                    player->KilledMonsterCredit(OBJ_ECHO_OF_CALL_CREDIT);
                CloseGossipMenuFor(player);
                break;
            default:
                CloseGossipMenuFor(player);
                break;
        }
        return true;
    }
};

// 239522 Orweyna (Amirdrassil / entry at the "Har'athir" area). The "follow"
// option gives credit for The Root Cause (86899) objective "Talk to Orweyna".
struct npc_harandar_orweyna : public ScriptedAI
{
    npc_harandar_orweyna(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_THE_ROOT_CAUSE) == QUEST_STATUS_INCOMPLETE)
        {
            ClearGossipMenuFor(player);
            AddGossipItemFor(player, GossipOptionNpc::None, "Провал сам себя не запечатает. Идём.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_START_SEEDS);
            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        }
        else
            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        uint32 const action = GetGossipActionFor(player, gossipListId);
        if (action == GOSSIP_ACTION_START_SEEDS)
        {
            if (player->GetQuestStatus(QUEST_THE_ROOT_CAUSE) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(236704); // Orweyna kill-credit (quest_objectives 464543)
            CloseGossipMenuFor(player);
        }
        else
            CloseGossipMenuFor(player);
        return true;
    }
};

} // namespace Scripts::QuelThalas::Harandar::Gossip

void AddSC_harandar_gossip()
{
    using namespace Scripts::QuelThalas::Harandar::Gossip;

    // NPCs
    RegisterCreatureAI(npc_harandar_kassameh);
    RegisterCreatureAI(npc_harandar_orweyna);
}
