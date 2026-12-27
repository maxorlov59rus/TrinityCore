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
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

namespace Scripts::QuelThalas::MidnightContent
{
enum Quests : uint32
{
    QuestTheNightBefore = 88703,
    QuestKillingBlow    = 88705,
    QuestTheAqirSwarm   = 95533
};

enum MidnightContentNpcs : uint32
{
    NpcAlleria   = 239826,
    NpcLorthemar = 16802
};

enum Credits : uint32
{
    CreditAlleriaAssisted = 247225,
    CreditShiftAlleria    = 247236
};

// 239826 - Alleria Windrunner (Quel'Thalas, Midnight campaign)
struct npc_midnight_alleria : public ScriptedAI
{
    explicit npc_midnight_alleria(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QuestTheNightBefore) == QUEST_STATUS_INCOMPLETE)
            AddGossipItemFor(player, GossipOptionNpc::None, "Assist Alleria against the voidbeasts.", GOSSIP_SENDER_MAIN, 1);

        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (GetGossipActionFor(player, gossipListId) == 1)
        {
            if (player->GetQuestStatus(QuestTheNightBefore) == QUEST_STATUS_INCOMPLETE)
            {
                player->KilledMonsterCredit(CreditAlleriaAssisted);
                player->KilledMonsterCredit(CreditShiftAlleria);
            }
            CloseGossipMenuFor(player);
        }
        return true;
    }
};

// 16802 - Lor'themar Theron (Silvermoon City, Midnight campaign)
struct npc_midnight_lorthemar : public ScriptedAI
{
    explicit npc_midnight_lorthemar(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QuestTheAqirSwarm) == QUEST_STATUS_INCOMPLETE)
            AddGossipItemFor(player, GossipOptionNpc::None, "Report on the Aqir swarm.", GOSSIP_SENDER_MAIN, 1);

        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (GetGossipActionFor(player, gossipListId) == 1)
        {
            if (player->GetQuestStatus(QuestTheAqirSwarm) == QUEST_STATUS_INCOMPLETE)
                player->CompleteQuest(QuestTheAqirSwarm);
            CloseGossipMenuFor(player);
        }
        return true;
    }
};
}

void AddSC_full_content_QuelThalas()
{
    using namespace Scripts::QuelThalas::MidnightContent;

    RegisterCreatureAI(npc_midnight_alleria);
    RegisterCreatureAI(npc_midnight_lorthemar);
}
