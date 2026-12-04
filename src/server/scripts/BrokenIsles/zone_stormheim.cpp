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

#include "ScriptMgr.h"
#include "GameObjectAI.h"
#include "MotionMaster.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "SpellInfo.h"
#include "SpellMgr.h"
#include "SpellScript.h"

enum StormheimData
{
    GO_VOLATILE_BARREL          = 240600,
    SPELL_VOLATILE_BARREL       = 181981,
    NPC_VOLATILE_BARREL_CREDIT  = 91693,

    QUEST_GRAPPLE_POINT         = 38613,
    SPELL_GRAPPLE               = 182467,
    NPC_GRAPPLE_POINT_CREDIT    = 91484,

    QUEST_THE_BARREL_OF_WINE    = 38358,
    NPC_PUMP_CREDIT             = 91590,
};

// 240600 - Volatile Barrel
struct go_volatile_barrel_stormheim : public GameObjectAI
{
    go_volatile_barrel_stormheim(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(SPELL_VOLATILE_BARREL);
        if (!spellInfo)
            return false;

        int32 basePoints = spellInfo->GetEffect(EFFECT_0).BasePoints;

        player->SetPower(POWER_ALTERNATE_POWER, player->GetPower(POWER_ALTERNATE_POWER) + basePoints);

        for (int32 i = 0; i < basePoints; ++i)
            player->KilledMonsterCredit(NPC_VOLATILE_BARREL_CREDIT);

        if (player->GetPower(POWER_ALTERNATE_POWER) >= 100)
            player->CastSpell(player, SPELL_VOLATILE_BARREL, true);

        return true;
    }
};

// Grapple point
struct npc_grapple_point : public ScriptedAI
{
    npc_grapple_point(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_GRAPPLE_POINT) != QUEST_STATUS_INCOMPLETE)
            return true;

        player->CastSpell(me, SPELL_GRAPPLE, true);
        player->GetMotionMaster()->MoveJump(me->GetPosition(), 15.0f, 15.0f, 0, false);
        player->KilledMonsterCredit(NPC_GRAPPLE_POINT_CREDIT);

        return true;
    }
};

// 181981 - Pump
class spell_pump : public SpellScript
{
    PrepareSpellScript(spell_pump);

    void HandleEnergize(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        Player* player = caster->ToPlayer();
        if (!player)
            return;

        player->EnergizeBySpell(player, GetSpellInfo()->Id, GetSpellInfo()->GetEffect(EFFECT_0).BasePoints, POWER_ALTERNATE_POWER);

        if (Quest const* quest = sObjectMgr->GetQuestTemplate(QUEST_THE_BARREL_OF_WINE))
            for (QuestObjective const& obj : quest->GetObjectives())
                if (obj.ObjectID == NPC_PUMP_CREDIT)
                {
                    player->SetQuestObjectiveData(obj, 1);
                    player->SendQuestUpdateAddCredit(quest, ObjectGuid::Empty, obj, 1);
                }

        if (player->GetPower(POWER_ALTERNATE_POWER) >= 100)
            player->KilledMonsterCredit(NPC_PUMP_CREDIT);

        if (player->CanCompleteQuest(QUEST_THE_BARREL_OF_WINE))
            player->CompleteQuest(QUEST_THE_BARREL_OF_WINE);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_pump::HandleEnergize, EFFECT_0, SPELL_EFFECT_KILL_CREDIT);
    }
};

void AddSC_stormheim()
{
    RegisterGameObjectAI(go_volatile_barrel_stormheim);
    RegisterCreatureAI(npc_grapple_point);
    RegisterSpellScript(spell_pump);
}
