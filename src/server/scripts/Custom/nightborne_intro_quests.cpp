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
 * Nightborne allied race intro quest chain (Suramar, race 27).
 * Data: world 12.1.7 / Wowhead.
 *
 * Quests:
 *   40009 Arcane Thirst          - start/end 98312, objectives: item 129979 x6,
 *                                  credit 98312 (Search Shal'Aran), credit 115028
 *   40010 Tapping the Leylines   - start/end 102600 (handled in zone_suramar.cpp)
 *   40011 Oculeth's Workshop     - start/end 101499, objective credit 101499
 *   40123 The Nightborne Pact    - end 98312, objective credit 99482 (Thalyssra bandaged)
 *   131326                       - alternate First Arcanist Thalyssra template
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

namespace NightborneIntro
{
    enum Quests : uint32
    {
        QUEST_ARCAINE_THIRST   = 40009,
        QUEST_TAPPING_LEYLINES = 40010,
        QUEST_OCULETH_WORKSHOP = 40011,
        QUEST_NIGHTBORNE_PACT  = 40123
    };

    enum Creatures : uint32
    {
        NPC_THALYSSRA_98312 = 98312,
        NPC_THALYSSRA_99482 = 99482,
        NPC_OCULETH_101499  = 101499
    };

    // ScriptName: npc_thalyssra_nightborne (entries 98312 and 131326)
    struct npc_thalyssra_nightborne : ScriptedAI
    {
        explicit npc_thalyssra_nightborne(Creature* creature) : ScriptedAI(creature) { }

        void OnQuestAccept(Player* player, Quest const* quest) override
        {
            if (!player || !quest)
                return;

            // 40009: the quest is given by Thalyssra in Shal'Aran; accept completes
            // the "Search Shal'Aran" scripted monster credit.
            if (quest->GetQuestId() == QUEST_ARCAINE_THIRST)
                player->KilledMonsterCredit(NPC_THALYSSRA_98312);
        }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            // 40009: Search Shal'Aran (credit 98312)
            if (player->GetQuestStatus(QUEST_ARCAINE_THIRST) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(NPC_THALYSSRA_98312);

            // 40123: Thalyssra bandaged (credit 99482)
            if (player->GetQuestStatus(QUEST_NIGHTBORNE_PACT) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(NPC_THALYSSRA_99482);

            return true;
        }
    };

    // ScriptName: npc_oculeth_101499 (entry 101499)
    struct npc_oculeth_101499 : ScriptedAI
    {
        explicit npc_oculeth_101499(Creature* creature) : ScriptedAI(creature) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            // 40011: Token shown to Oculeth (credit 101499)
            if (player->GetQuestStatus(QUEST_OCULETH_WORKSHOP) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(NPC_OCULETH_101499);

            return true;
        }
    };
}

void AddSC_nightborne_intro_quests()
{
    using namespace NightborneIntro;
    RegisterCreatureAI(npc_thalyssra_nightborne);
    RegisterCreatureAI(npc_oculeth_101499);
}
