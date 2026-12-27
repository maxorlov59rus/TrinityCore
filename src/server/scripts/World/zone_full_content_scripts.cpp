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

namespace Scripts::World::MidnightContent
{
enum MidnightContentQuests : uint32
{
    QuestBornToBeWilder = 70851
};

enum Credits : uint32
{
    CreditChatWithHaniko = 196292
};

// 196264 - Haniko, Expert Pet Trainer (Midnight quest 70851)
struct npc_midnight_haniko : public ScriptedAI
{
    explicit npc_midnight_haniko(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QuestBornToBeWilder) == QUEST_STATUS_INCOMPLETE)
            AddGossipItemFor(player, GossipOptionNpc::None, "Let's talk about Lubbins.", GOSSIP_SENDER_MAIN, 1);

        SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (GetGossipActionFor(player, gossipListId) == 1)
        {
            if (player->GetQuestStatus(QuestBornToBeWilder) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(CreditChatWithHaniko);
            CloseGossipMenuFor(player);
        }
        return true;
    }
};
}

void AddSC_full_content_World()
{
    using namespace Scripts::World::MidnightContent;

    RegisterCreatureAI(npc_midnight_haniko);
}
