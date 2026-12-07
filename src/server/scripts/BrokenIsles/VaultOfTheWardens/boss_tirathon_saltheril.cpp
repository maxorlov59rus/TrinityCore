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

#include "vault_of_the_wardens.h"

enum Says
{
    SAY_AGGRO           = 0,
    SAY_DARKSTRIKES     = 1,
    SAY_FURIOUS         = 2,
    SAY_METAMORPH       = 3,
    SAY_EVADE           = 4,
    SAY_DEATH           = 5,
}; 

enum Spells
{
    SPELL_DARKSTRIKES               = 191941,
    SPELL_DARKSTRIKES_DMG           = 191948,
    SPELL_DARK_ENERGIES_ABSORB      = 191999,
    SPELL_SWOOP                     = 191765,
    SPELL_SWOOP_JUMP                = 191766,
    SPELL_FURIOUS_BLAST             = 191823,
    SPELL_FEL_MORTAR                = 202913,

    //Second Phase 50% HP
    SPELL_METAMORPHOSIS_HAVOC       = 192504,
    SPELL_METAMORPHOSIS_VENGEANCE   = 202740,
    //Havoc
    SPELL_SUMMON_LASER_BEAM         = 202780,
    SPELL_LASER_BEAM_AT             = 190830, //Hatred. Dmg 190836
    SPELL_LASER_BEAM_VISUAL         = 190833,
    SPELL_LASER_BEAM_BETWEEN_DMG    = 202862,

    //Other
    SPELL_JUMP_DOWN                 = 199132,
    SPELL_DUAL_WIELD                = 42459,
};

//to-do: 191641 spell on trash

enum eEvents
{
    EVENT_DARKSTRIKES       = 1,
    EVENT_SWOOP             = 2,
    EVENT_METAMORPHOSIS     = 3,
    EVENT_FEL_MORTAR        = 4,
    EVENT_LASER_BEAM        = 5,
};

enum TirathonActions
{
    ACTION_TIRATHON_BEAM_RESUME  = 1,
};

enum BeamTargetEvents
{
    EVENT_BEAM_MOVE             = 1,
    EVENT_BEAM_DESPAWN          = 2,
};

enum SoulrenderEvents
{
    EVENT_SOULRAIN             = 1,
    EVENT_SOUL_CHAIN           = 2,
    EVENT_SOUL_STORM           = 3,
    EVENT_SOUL_WAVE            = 4,
    EVENT_SOUL_BARRAGE         = 5,
};

//95885
class boss_tirathon_saltheril : public CreatureScript
{
public:
    boss_tirathon_saltheril() : CreatureScript("boss_tirathon_saltheril") {}

    struct boss_tirathon_saltherilAI : public BossAI
    {
        boss_tirathon_saltherilAI(Creature* creature) : BossAI(creature, DATA_SALTHERIL), phaseSecond(false)
        {
            introScene = false;
            introDone = false;
            randMetamorph = urand(0, 1);
            timer = 0;
            phase = 0;
        }

        bool introScene;
        bool introDone;
        bool phaseSecond;
        uint8 randMetamorph;
        uint32 timer, phase;

        void Reset() override
        {
            _Reset();
            phaseSecond = false;
            DoCast(me, SPELL_DUAL_WIELD, true);
            me->SetReactState(REACT_AGGRESSIVE);
        }

        void JustEngagedWith(Unit* who) override
        {
            Talk(SAY_AGGRO);
            _JustEngagedWith(who);

            events.RescheduleEvent(EVENT_DARKSTRIKES, 16000ms);
            events.RescheduleEvent(EVENT_SWOOP, 22000ms);
            events.RescheduleEvent(EVENT_FEL_MORTAR, 10000ms);
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            _JustDied();
            if (auto drelanim = me->FindNearestCreature(99013, 100.0f))
                drelanim->AI()->DoAction(2);
        }

        void EnterEvadeMode(EvadeReason why = EvadeReason::Other) override
        {
            BossAI::EnterEvadeMode(why);
            Talk(SAY_EVADE);
        }

        void MoveInLineOfSight(Unit* who) override
        {   
            if (who->GetTypeId() != TYPEID_PLAYER)
                return;

            if (!introDone && me->IsWithinDistInMap(who, 118.0f))
            {
                Conversation::CreateConversation(873, who, who->GetPosition(), who->GetGUID());
                introDone = true;
                timer = 5000;
                phase = 0;
                introScene = true;
            }
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type == EFFECT_MOTION_TYPE)
            {
                if (id == SPELL_SWOOP_JUMP)
                {
                    DoCast(SPELL_FURIOUS_BLAST);
                    Talk(SAY_FURIOUS);
                }
            }
        }

        void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType dmgType, SpellInfo const* /*spell*/) override
        {
            if (me->HealthBelowPct(51) && !phaseSecond)
            {
                phaseSecond = true;
                events.RescheduleEvent(EVENT_METAMORPHOSIS, 0ms);
                Talk(SAY_METAMORPH);
            }
        }

        void DoAction(int32 const action) override
        {
            if (action == ACTION_TIRATHON_BEAM_RESUME)
            {
                me->InterruptNonMeleeSpells(false);
                me->SetReactState(REACT_AGGRESSIVE);
            }
        }

        void SpellHitTarget(WorldObject* target, const SpellInfo* spell) override
        {
            switch (spell->Id)
            {
                case SPELL_FEL_MORTAR:
                {
                    Position pos = target->GetRandomNearPosition(5.0f);
                    me->CastSpell(pos, 202920, CastSpellExtraArgs(true)); //Fel Mortar
                    break;
                }
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (introScene)
            {
                switch (phase) 
                {
                    case 0:
                    {
                        if (timer < diff) 
                        {
                            DoCast(199132);
                            phase++;
                            timer = 2000;
                        }
                        else timer -= diff;  
                        break;
                    }
                    case 1:
                    {
                        if (timer < diff) 
                        {
                            me->SetHomePosition(me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(), me->GetOrientation());
                            phase++;
                            introScene = false;
                            if (auto drelanim = me->FindNearestCreature(99013, 100.0f, true))
                                drelanim->AI()->DoAction(1);
                        }
                        else timer -= diff;
                        break;
                    }
                }
            }

            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_DARKSTRIKES:
                        DoCast(SPELL_DARKSTRIKES);
                        Talk(SAY_DARKSTRIKES);
                        events.RescheduleEvent(EVENT_DARKSTRIKES, 60000ms);
                        break;
                    case EVENT_SWOOP:
                        DoCast(SPELL_SWOOP);
                        events.RescheduleEvent(EVENT_SWOOP, 30000ms);
                        break;
                    case EVENT_METAMORPHOSIS:
                        if (!randMetamorph)
                        {
                            DoCast(SPELL_METAMORPHOSIS_HAVOC);
                            events.RescheduleEvent(EVENT_LASER_BEAM, 24000ms);
                        }
                        else
                        {
                            events.CancelEvent(EVENT_SWOOP);
                            DoCast(SPELL_METAMORPHOSIS_VENGEANCE);
                        }
                        break;
                    case EVENT_FEL_MORTAR:
                        DoCast(SPELL_FEL_MORTAR);
                        events.RescheduleEvent(EVENT_FEL_MORTAR, 16000ms);
                        break;
                    case EVENT_LASER_BEAM:
                        me->AttackStop();
                        if (auto target = SelectTarget(SelectTargetMethod::Random, 0, 50.0f, true))
                            DoCast(target, SPELL_SUMMON_LASER_BEAM, true);
                        events.RescheduleEvent(EVENT_LASER_BEAM, 30000ms);
                        break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_tirathon_saltherilAI (creature);
    }
};

//96241
class npc_tirathon_beam_target : public CreatureScript
{
public:
    npc_tirathon_beam_target() : CreatureScript("npc_tirathon_beam_target") {}

    struct npc_tirathon_beam_targetAI : public ScriptedAI
    {
        npc_tirathon_beam_targetAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetSpeed(MOVE_RUN, 0.5f);
            me->SetSpeed(MOVE_WALK, 0.5f);
        }

        EventMap events;

        void Reset() override {}

        void IsSummonedBy(WorldObject* summoner) override
        {
            summoner->CastSpell(me, SPELL_LASER_BEAM_VISUAL, CastSpellExtraArgs(true));
            summoner->CastSpell(me, SPELL_LASER_BEAM_AT, CastSpellExtraArgs(true));

            events.RescheduleEvent(EVENT_BEAM_MOVE, 2000ms);
            events.RescheduleEvent(EVENT_BEAM_DESPAWN, 9000ms);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_BEAM_MOVE:
                    {
                        Position pos = me->GetNearPosition(40.0f, frand(0.0f, 6.28f));
                        me->GetMotionMaster()->MovePoint(1, pos);
                        break;
                    }
                    case EVENT_BEAM_DESPAWN:
                        if (Unit* owner = me->GetOwner())
                            owner->GetAI()->DoAction(ACTION_TIRATHON_BEAM_RESUME);
                        me->DespawnOrUnsummon(Milliseconds(100));
                        break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_tirathon_beam_targetAI(creature);
    }
};

//98177
class npc_glayvianna_soulrender : public CreatureScript
{
public:
    npc_glayvianna_soulrender() : CreatureScript("npc_glayvianna_soulrender") {}

    struct npc_glayvianna_soulrenderAI : public ScriptedAI 
    {
        npc_glayvianna_soulrenderAI(Creature* creature) : ScriptedAI(creature) 
        {
            me->SetDisableGravity(true);
            DoCast(42459);
            DoCast(200888);
            DoCast(204879);
            introDone = false;
        } 

        EventMap events;
        bool introDone;
        bool phaseSecond;
        bool phaseThree;

        void JustEngagedWith(Unit* /*who*/) override
        {
            me->RemoveAurasDueToSpell(200888);
            me->RemoveAurasDueToSpell(204879);
            me->SetDisableGravity(false);
            events.RescheduleEvent(EVENT_SOULRAIN, 12000ms);
            events.RescheduleEvent(EVENT_SOUL_BARRAGE, 14000ms);
            phaseSecond = false;
            phaseThree = false;
        }

        void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType dmgType, SpellInfo const* /*spell*/) override
        {
            if (me->HealthBelowPct(60) && !phaseSecond)
            {
                phaseSecond = true;
                events.RescheduleEvent(EVENT_SOUL_CHAIN, 0ms);
                Conversation::CreateConversation(866, attacker, attacker->GetPosition(), attacker->GetGUID());
            }            
            if (me->HealthBelowPct(50) && !phaseThree)
            {
                phaseThree = true;
                events.RescheduleEvent(EVENT_SOUL_STORM, 0ms);
            }
        }

        void JustDied(Unit* killer) override
        {
            Conversation::CreateConversation(867, killer, killer->GetPosition(), killer->GetGUID());
        }

        void MoveInLineOfSight(Unit* who) override
        {
            if (who->GetTypeId() != TYPEID_PLAYER)
                return;
          
            if (!introDone && me->IsWithinDistInMap(who, 75.0f))
            {
                Conversation::CreateConversation(559, who, who->GetPosition(), who->GetGUID());
                introDone = true;
            }

            if (!me->IsInCombat() && me->IsWithinDistInMap(who, 35.0f))
                me->AI()->AttackStart(who);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SOULRAIN:
                        DoCast(193607);
                        events.RescheduleEvent(EVENT_SOULRAIN, 12000ms);
                        break;
                    case EVENT_SOUL_CHAIN:
                        DoCast(193502);
                        break;
                    case EVENT_SOUL_STORM:
                        DoCast(193609);
                        events.RescheduleEvent(EVENT_SOUL_WAVE, 12000ms);
                        break;
                    case EVENT_SOUL_WAVE:
                        DoCast(193615);
                        events.RescheduleEvent(EVENT_SOUL_WAVE, 12000ms);
                        break;
                    case EVENT_SOUL_BARRAGE:
                        DoCast(193559);
                        DoCast(193578);
                        events.RescheduleEvent(EVENT_SOUL_BARRAGE, 14000ms);
                        break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };           

    CreatureAI* GetAI(Creature* creature) const override
    { 
        return new npc_glayvianna_soulrenderAI (creature); 
    } 
};  

//
class npc_drelanim : public CreatureScript
{
public:
    npc_drelanim() : CreatureScript("npc_drelanim") {}
    
    struct npc_drelanimAI : public ScriptedAI 
    {
        npc_drelanimAI(Creature* creature) : ScriptedAI(creature), timer(0)
        {
            outroScene = false;
        }

        bool outroScene;
        uint32 timer;

        void DoAction(int32 const action) override
        {
            switch (action)
            {
                case 1:
                    me->GetMotionMaster()->MoveJump(0, Position(4244.69f, -428.03f, 259.35f), 20.0f, 25.0f);
                    DoCast(194836);
                    break;
                case 2:
                    Talk(0);
                    timer = 5000;
                    outroScene = true;
                    break;
            }
        }
        
        void UpdateAI(uint32 diff) override
        {
            if (outroScene)
            {
                if (timer < diff) 
                {
                    Talk(1);
                    outroScene = false;
                }
                else timer -= diff;  
            }
        }
    };           

    CreatureAI* GetAI(Creature* creature) const override
    { 
      return new npc_drelanimAI (creature); 
    } 
};

//190833
class spell_tirathon_beam_dmg : public SpellScriptLoader
{
    public:
        spell_tirathon_beam_dmg() : SpellScriptLoader("spell_tirathon_beam_dmg") { }

        class spell_tirathon_beam_dmg_AuraScript : public AuraScript
        {
            PrepareAuraScript(spell_tirathon_beam_dmg_AuraScript);

            void HandlePeriodic(AuraEffect const* /*aurEff*/)
            {
                if (Unit* caster = GetCaster())
                    if (Unit* target = GetTarget())
                        caster->CastSpell(target, SPELL_LASER_BEAM_BETWEEN_DMG, CastSpellExtraArgs(true));
            }

            void Register() override
            {
                OnEffectPeriodic += AuraEffectPeriodicFn(spell_tirathon_beam_dmg_AuraScript::HandlePeriodic, EFFECT_0, SPELL_AURA_PERIODIC_DUMMY);
            }
        };

        AuraScript* GetAuraScript() const override
        {
            return new spell_tirathon_beam_dmg_AuraScript();
        }
};

//191948
class spell_tirathon_darkstrike : public SpellScript
    {
        PrepareSpellScript(spell_tirathon_darkstrike);

        void HandleDamage(SpellEffIndex /*effectIndex*/)
        {
            if (!GetCaster() || !GetHitUnit())
                return;

            float damage = GetHitDamage();

            if (auto auraEff = GetCaster()->GetAuraEffect(SPELL_DARK_ENERGIES_ABSORB, EFFECT_0))
            {
                auraEff->ChangeAmount(auraEff->GetAmount() + damage);
                auraEff->GetBase()->SetDuration(auraEff->GetBase()->GetMaxDuration());
            }
            else
                GetCaster()->CastSpell(GetCaster(), SPELL_DARK_ENERGIES_ABSORB, CastSpellExtraArgs(true).AddSpellBP0(damage));
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_tirathon_darkstrike::HandleDamage, EFFECT_0, SPELL_EFFECT_WEAPON_PERCENT_DAMAGE);
        }
};

void AddSC_boss_tirathon_saltheril()
{
    new boss_tirathon_saltheril();
    new npc_tirathon_beam_target();
    new npc_glayvianna_soulrender();
    new npc_drelanim();
    new spell_tirathon_beam_dmg();
    RegisterSpellScript(spell_tirathon_darkstrike);
}