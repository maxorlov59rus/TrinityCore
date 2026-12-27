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
 * Suramar / Dalaran quest chain 39985 -> 39986 -> 39987 -> 40123
 * Data: world 12.1.7 and LegionCore zone_dalaran_legion.cpp.
 *
 * NPC 90417 Archmage Khadgar  - accepts 39986/39987, activates Arcane Anomaly 98266.
 * NPC 98266 Arcane Anomaly    - spellclick for quest 39986, becomes Echo (98267)
 *                               and credits 98266 after the echo sequence.
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "GameObject.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SharedDefines.h"

namespace SuramarKhadgar
{
    enum Quests : uint32
    {
        QUEST_KHADGARS_DISCOVERY = 39985,
        QUEST_MAGIC_MESSAGE      = 39986,
        QUEST_TRAIL_OF_ECHOES    = 39987,
        QUEST_KHADGARS_DISCOVERY_2 = 44555
    };

    enum Creatures : uint32
    {
        NPC_KHADGAR_90417      = 90417,
        NPC_ARCANE_ANOMALY_98266 = 98266,
        NPC_THALYSSRA_ECHO_98267 = 98267
    };

    enum Objects : uint32
    {
        GO_PORTAL_TO_SURAMAR = 244874
    };

    struct npc_archmage_khadgar_90417 : ScriptedAI
    {
        explicit npc_archmage_khadgar_90417(Creature* creature) : ScriptedAI(creature) { }

        void OnQuestAccept(Player* player, Quest const* quest) override
        {
            if (!player || !quest)
                return;

            if (quest->GetQuestId() == QUEST_MAGIC_MESSAGE)
            {
                if (Creature* anomaly = me->FindNearestCreature(NPC_ARCANE_ANOMALY_98266, 50.0f, true))
                    anomaly->SetNpcFlag(NPCFlags(UNIT_NPC_FLAG_SPELLCLICK));
            }
            else if (quest->GetQuestId() == QUEST_TRAIL_OF_ECHOES)
            {
                player->SummonGameObject(GO_PORTAL_TO_SURAMAR,
                    Position(-851.257f, 4631.811f, 749.6389f, 1.389102f),
                    QuaternionData(0.0f, 0.0f, 0.6400404f, 0.7683412f), 60s);
            }
        }

        void UpdateAI(uint32 /*diff*/) override { }
    };

    struct npc_arcane_anomaly_98266 : ScriptedAI
    {
        explicit npc_arcane_anomaly_98266(Creature* creature) : ScriptedAI(creature) { }

        ObjectGuid _clickerGuid;
        uint32 _elapsed = 0;
        uint8 _step = 0;
        bool _active = false;

        void Reset() override
        {
            me->RemoveNpcFlag(NPCFlags(UNIT_NPC_FLAG_SPELLCLICK));
            _active = false;
            _elapsed = 0;
            _step = 0;
            _clickerGuid.Clear();
        }

        void OnSpellClick(Unit* clicker, bool /*spellClickHandled*/) override
        {
            if (_active)
                return;

            Player* player = clicker ? clicker->ToPlayer() : nullptr;
            if (!player || player->GetQuestStatus(QUEST_MAGIC_MESSAGE) != QUEST_STATUS_INCOMPLETE)
                return;

            _active = true;
            _clickerGuid = player->GetGUID();
            _elapsed = 0;
            _step = 0;

            me->RemoveNpcFlag(NPCFlags(UNIT_NPC_FLAG_SPELLCLICK));
            me->UpdateEntry(NPC_THALYSSRA_ECHO_98267);
            me->RemoveAurasDueToSpell(193606);
            DoCastSelf(164233, true);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!_active)
                return;

            _elapsed += diff;

            if (_step == 0 && _elapsed >= 26000)
            {
                _step = 1;
                _active = false;

                if (Player* player = ObjectAccessor::FindPlayer(_clickerGuid))
                    if (player->GetQuestStatus(QUEST_MAGIC_MESSAGE) == QUEST_STATUS_INCOMPLETE)
                        player->KilledMonsterCredit(NPC_ARCANE_ANOMALY_98266);

                me->UpdateEntry(NPC_ARCANE_ANOMALY_98266);
                me->AddAura(193606, me);
            }
        }
    };
}

void AddSC_suramar_khadgar_chain()
{
    using namespace SuramarKhadgar;
    RegisterCreatureAI(npc_archmage_khadgar_90417);
    RegisterCreatureAI(npc_arcane_anomaly_98266);
}
