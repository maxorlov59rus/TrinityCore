/* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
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

#include "AreaTrigger.h"
#include "AreaTriggerAI.h"
#include "Conversation.h"
#include "Creature.h"
#include "InstanceScript.h"
#include "ObjectMgr.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "SpellAuraEffects.h"
#include "SpellScript.h"
#include "trial_of_valor.h"
#include <cmath>

enum Conversations
{
    CONV_INTRO = 4180
};

enum Spells
{
    SpellOdynTeleport = 232580,
    SpellOdynTeleportTrigger = 232581
};

struct npc_odyn_after_kill_helya : ScriptedAI
{
    explicit npc_odyn_after_kill_helya(Creature* creature) : ScriptedAI(creature)
    {
        DoCast(SpellOdynTeleport);
    }

    void SpellHit(WorldObject* /*who*/, const SpellInfo* spellInfo) override
    {
        if (spellInfo->Id == SpellOdynTeleportTrigger)
            Conversation::CreateConversation(CONV_INTRO, me, me->GetPosition(), ObjectGuid::Empty);
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 action) override
    {
        uint32 graveyardId = 0;

        if (action == 1)
            graveyardId = 5779;

        if (graveyardId)
            if (WorldSafeLocsEntry const* entry = sObjectMgr->GetWorldSafeLoc(graveyardId))
player->TeleportTo(entry->Loc.GetMapId(), entry->Loc.GetPositionX(), entry->Loc.GetPositionY(), entry->Loc.GetPositionZ(), entry->Loc.GetOrientation());

            CloseGossipMenuFor(player);
        return true;
    }
};

class AreaTrigger_at_tov_helheim_target : public AreaTriggerScript
{
public:
    AreaTrigger_at_tov_helheim_target() : AreaTriggerScript("eventobject_teleport_helheim_target") {}

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
    {
        if (player->IsInCombat())
            return true;

        InstanceScript* instance = player->GetInstanceScript();
        if (!instance)
            return true;

        uint32 graveyardId = 0;
        graveyardId = 5827;

        if (WorldSafeLocsEntry const* entry = sObjectMgr->GetWorldSafeLoc(graveyardId))
            player->TeleportTo(entry->Loc.GetMapId(), entry->Loc.GetPositionX(), entry->Loc.GetPositionY(), entry->Loc.GetPositionZ(), entry->Loc.GetOrientation());

        return true;
    }
};

class AreaTrigger_at_tov_helheim_exit : public AreaTriggerScript
{
public:
    AreaTrigger_at_tov_helheim_exit() : AreaTriggerScript("eventobject_teleport_helheim_exit") {}

    bool OnTrigger(Player* player, AreaTriggerEntry const* /*areaTrigger*/) override
    {
        if (player->IsInCombat())
            return true;

        InstanceScript* instance = player->GetInstanceScript();
        if (!instance)
            return true;

        uint32 graveyardId = 0;
        graveyardId = 5828;

        if (WorldSafeLocsEntry const* entry = sObjectMgr->GetWorldSafeLoc(graveyardId))
            player->TeleportTo(entry->Loc.GetMapId(), entry->Loc.GetPositionX(), entry->Loc.GetPositionY(), entry->Loc.GetPositionZ(), entry->Loc.GetOrientation());

        return true;
    }
};

//228891
class spell_frigid_spray : public SpellScript
{
    PrepareSpellScript(spell_frigid_spray);

    uint8 targetsCount = 0;

    void FilterTargets(std::list<WorldObject*>& targets)
    {
        targetsCount = targets.size();
    }

    void HandleDamage(SpellEffIndex /*effectIndex*/)
    {
        if (targetsCount)
            SetHitDamage(GetHitDamage() / targetsCount);
    }

    void Register() override
    {
        OnObjectAreaTargetSelect += SpellObjectAreaTargetSelectFn(spell_frigid_spray::FilterTargets, EFFECT_0, TARGET_UNIT_CONE_180_DEG_ENEMY);
        OnEffectHitTarget += SpellEffectFn(spell_frigid_spray::HandleDamage, EFFECT_0, SPELL_EFFECT_SCHOOL_DAMAGE);
    }
};

class spell_vantus_rune_trial_of_valor_AuraScript : public AuraScript
{
    PrepareAuraScript(spell_vantus_rune_trial_of_valor_AuraScript);

    void HandleEffectPeriodic(AuraEffect const* /*aurEff*/)
    {
        Unit* player = GetCaster();
        if (!player)
            return;

        InstanceScript* instance = player->GetInstanceScript();
        if (!instance)
            return;

        switch (m_scriptSpellId)
        {
            case 229175:
                if (instance->GetBossState(Data::BossIDs::GarmID) == IN_PROGRESS)
                {
                    if (!player->HasAura(229187))
                        player->CastSpell(player, 229187, true);
                }
                else if (player->HasAura(229187))
                    player->RemoveAura(229187);
                break;
            case 229174:
                if (instance->GetBossState(Data::BossIDs::OdynID) == IN_PROGRESS)
                {
                    if (!player->HasAura(229186))
                        player->CastSpell(player, 229186, true);
                }
                else if (player->HasAura(229186))
                    player->RemoveAura(229186);
                break;
            case 229176:
                if (instance->GetBossState(Data::BossIDs::HelyaID) == IN_PROGRESS)
                {
                    if (!player->HasAura(229188))
                        player->CastSpell(player, 229188, true);
                }
                else if (player->HasAura(229188))
                    player->RemoveAura(229188);
                break;
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_vantus_rune_trial_of_valor_AuraScript::HandleEffectPeriodic, EFFECT_0, SPELL_AURA_PROC_TRIGGER_SPELL);
    }
};

class spell_vantus_rune_trial_of_valor_SpellScript : public SpellScript
{
    PrepareSpellScript(spell_vantus_rune_trial_of_valor_SpellScript);

    SpellCastResult CheckCast()
    {
        if (auto player = GetCaster()->ToPlayer())
            if (!player->GetQuestRewardStatus(39695))
                return SPELL_CAST_OK;

        SetCustomCastResultMessage(SPELL_CUSTOM_ERROR_YOU_ALREADY_USED_VANTUS_RUNE);
        return SPELL_FAILED_CUSTOM_ERROR;
    }

    void HandleOnHit()
    {
        if (auto player = GetCaster()->ToPlayer())
            if (Quest const* quest = sObjectMgr->GetQuestTemplate(39695))
                if (player->CanTakeQuest(quest, false))
                    player->CompleteQuest(39695);
    }

    void Register() override
    {
        OnCheckCast += SpellCheckCastFn(spell_vantus_rune_trial_of_valor_SpellScript::CheckCast);
        OnHit += SpellHitFn(spell_vantus_rune_trial_of_valor_SpellScript::HandleOnHit);
    }
};

void AddSC_trial_of_valor()
{
    RegisterCreatureAI(npc_odyn_after_kill_helya);
    RegisterSpellScript(spell_frigid_spray);
    RegisterSpellAndAuraScriptPair(spell_vantus_rune_trial_of_valor_SpellScript, spell_vantus_rune_trial_of_valor_AuraScript);
    new AreaTrigger_at_tov_helheim_target();
    new AreaTrigger_at_tov_helheim_exit();
}