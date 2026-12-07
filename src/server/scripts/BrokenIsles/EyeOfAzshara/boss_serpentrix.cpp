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

#include "Containers.h"
#include "CreatureAI.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "SpellAuraEffects.h"
#include "SpellAuras.h"
#include "SpellScript.h"
#include "Unit.h"
#include "eye_of_azshara.h"

enum Says
{
    SAY_SUBMERGE           = 0,
    SAY_TOXIC_WOUND        = 1,
};

enum Spells
{
    SPELL_TOXIC_WOUND           = 191855,
    SPELL_POISON_SPIT           = 192050,
    SPELL_POISON_SPIT_TARG      = 191839,
    SPELL_POISON_SPIT_S1        = 191841, //Speed: 2.00
    SPELL_POISON_SPIT_S2        = 191843, //Speed: 3.00
    SPELL_POISON_SPIT_S3        = 191845, //Speed: 0.75
    SPELL_SUBMERGE              = 191873,
    SPELL_SUM_HYDRA_SPAWN       = 192010,
    SPELL_RAMPAGE               = 191848,
    SPELL_RAMPAGE_TARG          = 191850,
    SPELL_HYDRA_HEAD            = 202680,

    SPELL_BLAZING_NOVA          = 192003,
    SPELL_ARCANE_BLAST          = 192005,
};

enum eEvents
{
    EVENT_TOXIC_WOUND           = 1,
    EVENT_POISON_SPIT           = 2,
    EVENT_SUBMERGE              = 3,
    EVENT_SUM_HYDRA             = 4,
    EVENT_RAMPAGE               = 5,
};

enum eMisc
{
    NPC_BLAZING_HYDRA_SPAWN     = 97259,
    NPC_ARCANE_HYDRA_SPAWN      = 97260,
    NPC_STORMWAKE_HYDRA         = 91792,
    NPC_COVE_SEAGULL            = 91787,

    SPELL_VIOLENT_WINDS         = 191797, //aura checked on Poison Spit targets
    SPELL_BLINDING_PECK         = 195561,
    SPELL_BLOWN_BY_WIND         = 194899,
    SPELL_TAIL_SWEEP            = 196287,
    SPELL_WATER_PULSE           = 196290,
    SPELL_WATER_PULSE_MISSILE   = 196292,
    SPELL_ROILING_STORM         = 196296,
    SPELL_ROILING_STORM_MISSILE = 196298,
    SPELL_ROILING_STORM_SCRIPT_1 = 196299,
    SPELL_ROILING_STORM_SCRIPT_2 = 196293,
    SPELL_ROILING_STORM_FINAL   = 196294,
};

enum eTrashEvents
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3,
};

Position const tpPos[6] =
{
    {-3256.36f, 4370.39f, 0.37f},
    {-3294.20f, 4460.52f, -0.6f},
    {-3304.17f, 4405.53f, 0.08f},
    {-3193.61f, 4435.89f, -0.7f},
    {-3199.40f, 4384.95f, 0.16f},
    {-3246.71f, 4479.65f, 0.26f}
};

uint32 hydrasEntry[2] =
{
    NPC_BLAZING_HYDRA_SPAWN,
    NPC_ARCANE_HYDRA_SPAWN
};

//91808
struct boss_serpentrix : public BossAI
{
    boss_serpentrix(Creature* creature) : BossAI(creature, DATA_SERPENTRIX)
    {
        SetCombatMovement(false);
    }

    uint8 healthPct = 0;
    uint8 sumGidrCount = 0;
    uint16 checkVictimTimer = 0;

    void Reset() override
    {
        instance->DoRemoveAurasDueToSpellOnPlayers(191855);
        _Reset();
        healthPct = 68;
        checkVictimTimer = 2000;
    }

    void JustEngagedWith(Unit* who) override
    {
        _JustEngagedWith(who);

        events.RescheduleEvent(EVENT_TOXIC_WOUND, 6000ms);
        events.RescheduleEvent(EVENT_POISON_SPIT, 11000ms);
    }

    void EnterEvadeMode(EvadeReason why) override
    {
        me->NearTeleportTo(me->GetHomePosition());
        BossAI::EnterEvadeMode(why);
    }

    void JustDied(Unit* /*killer*/) override
    {
        _JustDied();
        me->PlayOneShotAnimKitId(10626); //Death anim
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!who || who->GetDistance(me) > 3.0f)
            return;

        BossAI::MoveInLineOfSight(who);
    }

    void SpellHitTarget(WorldObject* target, const SpellInfo* spell) override
    {
        Unit* unitTarget = target->ToUnit();
        if (!unitTarget)
            return;

        switch (spell->Id)
        {
            case SPELL_POISON_SPIT_TARG:
            case SPELL_RAMPAGE_TARG:
                if (!unitTarget->HasAura(SPELL_VIOLENT_WINDS))
                    DoCast(unitTarget, SPELL_POISON_SPIT_S1, CastSpellExtraArgs(true)); //Medium speed
                else if (me->GetOrientation() >= 0.0f && me->GetOrientation() <= 3.14f)
                    DoCast(unitTarget, SPELL_POISON_SPIT_S3, CastSpellExtraArgs(true)); //Fast speed
                else
                    DoCast(unitTarget, SPELL_POISON_SPIT_S2, CastSpellExtraArgs(true)); //Slow speed
                break;
            case SPELL_SUBMERGE:
                events.RescheduleEvent(EVENT_SUM_HYDRA, 500ms);
                break;
            case SPELL_SUM_HYDRA_SPAWN:
                me->SummonCreature(hydrasEntry[sumGidrCount], unitTarget->GetPositionX(), unitTarget->GetPositionY(), unitTarget->GetPositionZ());
                if (me->GetMap()->GetDifficultyID() != DIFFICULTY_LFR && me->GetMap()->GetDifficultyID() != DIFFICULTY_NORMAL)
                    ++sumGidrCount;
                break;
            case SPELL_TOXIC_WOUND:
                Talk(SAY_TOXIC_WOUND, unitTarget);
                break;
            default:
                break;
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*dmgType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (me->HealthBelowPct(healthPct))
        {
            healthPct -= 34;
            me->CastStop();
            events.RescheduleEvent(EVENT_SUBMERGE, 1ms);
            checkVictimTimer += 10000;
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (checkVictimTimer <= diff)
        {
            checkVictimTimer = 3000;

            if (!me->IsWithinMeleeRange(me->GetVictim()))
            {
                bool found = false;

                if (Unit* target = SelectTarget(SelectTargetMethod::MinDistance, 0, 100.0f, true))
                {
                    if (me->IsWithinMeleeRange(target))
                    {
                        found = true;
                        me->GetThreatManager().ResetThreat(me->GetVictim());
                        me->GetThreatManager().AddThreat(target, 10000.0f);
                    }
                }
                if (!found && !me->HasAura(SPELL_RAMPAGE))
                    events.RescheduleEvent(EVENT_RAMPAGE, 100ms);
                checkVictimTimer = 1500;
            }
        }
        else
            checkVictimTimer -= diff;

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TOXIC_WOUND:
                    DoCast(SPELL_TOXIC_WOUND);
                    events.RescheduleEvent(EVENT_TOXIC_WOUND, 25000ms);
                    break;
                case EVENT_POISON_SPIT:
                    DoCast(SPELL_POISON_SPIT);
                    events.RescheduleEvent(EVENT_POISON_SPIT, 9000ms);
                    break;
                case EVENT_SUBMERGE:
                    Talk(SAY_SUBMERGE);
                    DoCast(SPELL_SUBMERGE);
                    break;
                case EVENT_SUM_HYDRA:
                    sumGidrCount = 0;
                    DoCast(SPELL_SUM_HYDRA_SPAWN);
                    break;
                case EVENT_RAMPAGE:
                    DoCast(SPELL_RAMPAGE);
                    break;
            }
        }
        me->DoMeleeAttackIfReady();
    }
};

//97259, 97260
struct npc_serpentrix_hydras : public ScriptedAI
{
    npc_serpentrix_hydras(Creature* creature) : ScriptedAI(creature)
    {
        SetCombatMovement(false);
    }

    EventMap events;

    void Reset() override {}

    void IsSummonedBy(WorldObject* summoner) override
    {
        Unit* summonerUnit = summoner->ToUnit();
        if (!summonerUnit)
            return;

        if (!summonerUnit->IsInCombat())
            me->DespawnOrUnsummon();

        summonerUnit->CastSpell(me, SPELL_HYDRA_HEAD, CastSpellExtraArgs(true)); //передает урон тому, кто кастил
        DoZoneInCombat();
        events.RescheduleEvent(EVENT_1, 2000ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_1:
                    if (me->GetEntry() == NPC_BLAZING_HYDRA_SPAWN)
                        DoCast(SPELL_BLAZING_NOVA);
                    else if (Unit* pTarget = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(pTarget, SPELL_ARCANE_BLAST);
                    events.RescheduleEvent(EVENT_1, 2500ms);
                    break;
            }
        }
    }
};

//91792
struct npc_eye_of_azshara_stormwake_hydra : public ScriptedAI
{
    npc_eye_of_azshara_stormwake_hydra(Creature* creature) : ScriptedAI(creature) {}

    EventMap events;

    void Reset() override {}

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.RescheduleEvent(EVENT_1, Milliseconds(urandms(8, 10)));
        events.RescheduleEvent(EVENT_2, Milliseconds(urandms(18, 20)));
        events.RescheduleEvent(EVENT_3, 2000ms);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        if (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_1:
                    DoCast(SPELL_ROILING_STORM);
                    events.RescheduleEvent(EVENT_1, Milliseconds(urandms(20, 22)));
                    break;
                case EVENT_2:
                    DoCast(SPELL_WATER_PULSE);
                    events.RescheduleEvent(EVENT_2, 30000ms);
                    break;
                case EVENT_3:
                {
                    events.RescheduleEvent(EVENT_3, 2000ms);
                    for (ThreatReference const* ref : me->GetThreatManager().GetModifiableThreatList())
                    {
                        if (Unit* t = ref->GetVictim())
                        {
                            if (Player* player = t->ToPlayer())
                            {
                                if (player->GetDistance(me) < 5.0f && me->isInBack(player, M_PI / 2))
                                {
                                    DoCast(SPELL_TAIL_SWEEP);
                                    events.RescheduleEvent(EVENT_3, 24000ms);
                                    break;
                                }
                            }
                        }
                    }
                    break;
                }
            }
        }
        me->DoMeleeAttackIfReady();
    }
};

//91787
struct npc_eye_of_azshara_cove_seagull : public ScriptedAI
{
    npc_eye_of_azshara_cove_seagull(Creature* creature) : ScriptedAI(creature)
    {
        instance = me->GetInstanceScript();
    }

    InstanceScript* instance;
    uint32 checkWindTimer = 1000;
    uint32 blindingPeckTimer = 0;

    void Reset() override {}

    void JustEngagedWith(Unit* /*who*/) override
    {
        blindingPeckTimer = urandms(8, 10);
    }

    void OnAuraApplied(AuraApplication const* aurApp) override
    {
        if (aurApp->GetBase()->GetId() == SPELL_BLOWN_BY_WIND)
        {
            float x = me->GetPositionX();
            float y = me->GetPositionY();

            me->GetMotionMaster()->MovePoint(1, x, y, me->GetMap()->GetHeight(me->GetPhaseShift(), Position(x, y, me->GetPositionZ())));
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (checkWindTimer)
        {
            if (checkWindTimer <= diff)
            {
                checkWindTimer = 1000;

                if (!me->IsInCombat() && instance->GetBossState(DATA_WRATH_OF_AZSHARA) == IN_PROGRESS)
                {
                    checkWindTimer = 0;
                    DoCastSelf(SPELL_BLOWN_BY_WIND, CastSpellExtraArgs(true));
                }
            }
            else
                checkWindTimer -= diff;
        }

        if (!UpdateVictim())
            return;

        if (blindingPeckTimer)
        {
            if (blindingPeckTimer <= diff)
            {
                blindingPeckTimer = 20000;
                DoCastVictim(SPELL_BLINDING_PECK);
            }
            else
                blindingPeckTimer -= diff;
        }

        me->DoMeleeAttackIfReady();
    }
};

//191873
class spell_serpentrix_submerge_teleport : public SpellScript
{
    void HandleScriptEffect(SpellEffIndex effIndex)
    {
        PreventHitDefaultEffect(effIndex);

        if (!GetCaster())
            return;

        uint8 rand = urand(0, 5);

        while (GetCaster()->GetDistance(tpPos[rand]) < 10.0f)
        {
            rand = urand(0, 5);
        }
        GetCaster()->NearTeleportTo(tpPos[rand]);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_serpentrix_submerge_teleport::HandleScriptEffect, EFFECT_0, SPELL_EFFECT_TELEPORT_UNITS);
    }
};

//196175
class spell_eye_of_azshara_armorshell : public AuraScript
{
    void Absorb(AuraEffect* /*aurEff*/, DamageInfo& dmgInfo, uint32& amount)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        if (amount == 0)
        {
            Remove(AURA_REMOVE_BY_ENEMY_SPELL);
            caster->CastStop();
            caster->CastSpell(caster, 196183, CastSpellExtraArgs(true));
        }
    }

    void Register() override
    {
        OnEffectAbsorb += AuraEffectAbsorbFn(spell_eye_of_azshara_armorshell::Absorb, EFFECT_0);
    }
};

//202314
class spell_eye_of_azshara_vile_blood : public AuraScript
{
    void OnProc(AuraEffect const* auraEffect, ProcEventInfo& eventInfo)
    {
        Unit* target = eventInfo.GetActionTarget();
        if (!target || GetCaster()->GetGUID() == target->GetGUID())
            return;

        GetCaster()->CastSpell(target, 202315, CastSpellExtraArgs(true));
    }

    void Register() override
    {
        OnEffectProc += AuraEffectProcFn(spell_eye_of_azshara_vile_blood::OnProc, EFFECT_0, SPELL_AURA_DUMMY);
    }
};

class RoilingStormDelayedSpell : public BasicEvent
{
public:
    explicit RoilingStormDelayedSpell(Unit* caster, Position pos) : _caster(caster), _pos(pos) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        if (!_caster)
            return true;

        _caster->CastSpell(_pos, SPELL_ROILING_STORM_FINAL, CastSpellExtraArgs(true));
        return true;
    }

private:
    Unit* _caster;
    Position _pos;
};

class RoilingStormDelayedVisCast : public BasicEvent
{
public:
    RoilingStormDelayedVisCast(Unit* caster, Position fromPos, Position toPos, uint32 visualId, float travelSpeed)
        : _caster(caster), _fromPos(fromPos), _toPos(toPos), _visualId(visualId), _travelSpeed(travelSpeed) { }

    bool Execute(uint64 /*time*/, uint32 /*diff*/) override
    {
        if (!_caster)
            return true;

        _caster->SendPlayOrphanSpellVisual(_fromPos, _toPos, _visualId, _travelSpeed, true);
        _caster->m_Events.AddEventAtOffset(new RoilingStormDelayedSpell(_caster, _toPos), Milliseconds(1500));
        return true;
    }

private:
    Unit* _caster;
    Position _fromPos;
    Position _toPos;
    uint32 _visualId;
    float _travelSpeed;
};

//196296, 196290
class spell_eye_of_azshara_roiling_storm : public AuraScript
{
    void OnTick(AuraEffect const* aurEff)
    {
        Creature* caster = GetCaster()->ToCreature();
        if (!caster)
            return;

        if (GetId() == SPELL_ROILING_STORM)
        {
            if (aurEff->GetTickNumber() == 1)
                caster->CastSpell(caster, SPELL_ROILING_STORM_MISSILE, CastSpellExtraArgs(true));
        }
        else if (GetId() == SPELL_WATER_PULSE)
        {
            std::vector<Unit*> targets;
            for (ThreatReference const* ref : caster->GetThreatManager().GetModifiableThreatList())
            {
                if (Unit* v = ref->GetVictim())
                    if (Player* player = v->ToPlayer())
                        targets.push_back(player);
            }

            Trinity::Containers::RandomShuffle(targets);
            if (targets.size() > 3)
                targets.resize(3);

            for (Unit* player : targets)
            {
                Position pos = player->GetRandomNearPosition(5.0f);
                caster->CastSpell(pos, SPELL_WATER_PULSE_MISSILE, CastSpellExtraArgs(true));
            }
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_eye_of_azshara_roiling_storm::OnTick, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_eye_of_azshara_roiling_storm::OnTick, EFFECT_0, SPELL_AURA_PERIODIC_TRIGGER_SPELL);
    }
};

//196299, 196293
class spell_eye_of_azshara_roiling_storm_script : public SpellScript
{
    void HandleScript(SpellEffIndex /*effectIndex*/)
    {
        Unit* caster = GetCaster();
        if (!caster || !GetHitDest())
            return;

        Position pos;
        Position tempPos;
        float dist = caster->GetExactDist2d(GetHitDest());
        float angle = caster->GetRelativeAngle(GetHitDest());
        uint8 maxCount = 1;

        if (GetSpellInfo()->Id == SPELL_ROILING_STORM_SCRIPT_1)
        {
            maxCount = 3;
            angle += -M_PI / 6;
        }

        for (uint8 i = 0; i < maxCount; ++i)
        {
            pos = caster->GetNearPosition(dist + 10.0f, angle);
            caster->SendPlayOrphanSpellVisual(GetHitDest()->GetPosition(), pos, 39034, 1.75f, true);
            caster->m_Events.AddEventAtOffset(new RoilingStormDelayedSpell(caster, pos), Milliseconds(1750));

            tempPos = pos;
            pos = caster->GetNearPosition(dist + 20.0f, angle);
            caster->m_Events.AddEventAtOffset(new RoilingStormDelayedVisCast(caster, tempPos, pos, 39034, 1.5f), Milliseconds(1750));

            angle += M_PI / 6;
        }
    }

    void Register() override
    {
        OnEffectLaunch += SpellEffectFn(spell_eye_of_azshara_roiling_storm_script::HandleScript, EFFECT_1, SPELL_EFFECT_DUMMY);
    }
};

void AddSC_boss_serpentrix()
{
    RegisterEyeOfAzsharaCreatureAI(boss_serpentrix);
    RegisterEyeOfAzsharaCreatureAI(npc_serpentrix_hydras);
    RegisterEyeOfAzsharaCreatureAI(npc_eye_of_azshara_stormwake_hydra);
    RegisterEyeOfAzsharaCreatureAI(npc_eye_of_azshara_cove_seagull);
    RegisterSpellScript(spell_serpentrix_submerge_teleport);
    RegisterSpellScript(spell_eye_of_azshara_armorshell);
    RegisterSpellScript(spell_eye_of_azshara_vile_blood);
    RegisterSpellScript(spell_eye_of_azshara_roiling_storm);
    RegisterSpellScript(spell_eye_of_azshara_roiling_storm_script);
}