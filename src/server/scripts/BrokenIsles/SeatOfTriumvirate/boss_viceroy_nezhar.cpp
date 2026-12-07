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

#include "the_seat_of_the_triumvirate.h"

enum Says
{
    SAY_AGGRO                   = 0,
    SAY_DEATH                   = 1,
    SAY_CAST                    = 2,
    SAY_KILL                    = 3,
};

enum Spells
{
    //Nezhar
    SPELL_DARK_BLAST            = 244750,
    SPELL_CALL_FOR_HELP         = 249306,
    SPELL_ENERGIZE              = 245028,
    SPELL_TENTACLES_TS          = 245038,
    SPELL_TENTACLES_SUM         = 244770,
    SPELL_FEAR                  = 244751,
    SPELL_ENTROPIC_FORCE        = 246324,
    //mythic
    SPELL_ETERNAL_TWILIGHT      = 248736,
    SPELL_SUM_VOIDTENDER_L      = 249335,
    SPELL_SUM_VOIDTENDER_R      = 249336,
    SPELL_DARK_PROTECT          = 248804,
    //tentacles
    SPELL_TENTACLE_VISUAL       = 244924,
    SPELL_UNSTABLE_ENTRANCE     = 249082,
    SPELL_VOID_LASHING          = 244916,
    SPELL_VOID_LASHING_DEBUFF   = 248733,

    SPELL_COLLAPSINGVOID_AT     = 244789, // Need script for this at

    //trash
    SPELL_DARK_FLAY             = 248184,
    SPELL_DARK_MATTER           = 248227,
    SPELL_COLLAPSE              = 248228,
    SPELL_DARK_SPLICE           = 248239,
    SPELL_DARK_SPLICE_1         = 248249,
    SPELL_ESSENCE_SPLIT         = 248232,
    SPELL_ENTROPIC_MIST         = 245522,
    SPELL_DARK_OUTBREAK         = 246900,
    SPELL_CORRUPT_TOUCH         = 245746,
};

enum eEvents
{
    EVENT_TENTACLES             = 1,
    EVENT_FEAR                  = 2,
    EVENT_ENTROPIC_FORCE        = 3,
};

enum nEvent
{
    EVENT_1 = 1,
    EVENT_2,
    EVENT_3,
};

Position const posC = { 6142.81f, 10388.20f, 19.87f, 0.0f };

//122056
class boss_viceroy_nezhar : public CreatureScript
{
public:
    boss_viceroy_nezhar() : CreatureScript("boss_viceroy_nezhar") {}

    struct boss_viceroy_nezharAI : public BossAI
    {
        boss_viceroy_nezharAI(Creature* creature) : BossAI(creature, DATA_NEZHAR)
        {
            me->SetPower(POWER_ENERGY, 0);
            pause = false;
            cast = false;
        }

        uint32 PowerUpdate = 500;
        uint8 adddied = 0;
        bool pause;
        bool cast;

        void Reset() override 
        {
            _Reset();
            me->RemoveAurasDueToSpell(SPELL_ENERGIZE);
            me->SetPower(POWER_ENERGY, 0);
            pause = false;
            cast = false;
            adddied = 0;
        }

        void JustEngagedWith(Unit* who) override 
        {
            _JustEngagedWith(who);
            Talk(SAY_AGGRO);
            if (me->GetMap()->GetDifficultyID() == DIFFICULTY_MYTHIC || me->GetMap()->GetDifficultyID() == DIFFICULTY_MYTHIC_KEYSTONE)
                DoCast(me, SPELL_ENERGIZE, true);
            if (Creature* center = me->SummonCreature(122832, posC))
                center->CastSpell(center, SPELL_COLLAPSINGVOID_AT, true);
            DoCast(SPELL_CALL_FOR_HELP);
            events.RescheduleEvent(EVENT_TENTACLES, 12000ms);
            events.RescheduleEvent(EVENT_FEAR, 16000ms);
            events.RescheduleEvent(EVENT_ENTROPIC_FORCE, 32000ms);
        }

        void KilledUnit(Unit* unit) override
        {
            if (unit->ToPlayer())
                Talk(SAY_KILL);
        }

        void JustDied(Unit* /*killer*/) override 
        {
            _JustDied();
            Talk(SAY_DEATH);
            me->m_Events.AddEventAtOffset([this]
            {
                me->SummonCreature(NPC_LURA_INTROPORTAL, 6122.06f, 10366.60f, 19.92f, 3.93f);
            }, 500ms);
        }

        void OnAuraRemoved(AuraApplication const* aurApp) override
        {
            if (aurApp->GetBase()->GetSpellInfo()->Id == SPELL_DARK_PROTECT)
            {
                ++adddied;
                if (adddied == 2)
                {
                    adddied = 0;
                    pause = false;
                }
            }
        }

        void SpellHit(WorldObject* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_DARK_PROTECT && !pause)
            {
                pause = true;
                cast = true;
                Talk(SAY_CAST);
                me->m_Events.AddEventAtOffset([this]
                {
                    me->InterruptSpell(CURRENT_GENERIC_SPELL);
                    DoCast(me, SPELL_ETERNAL_TWILIGHT);
                }, 500ms);
                me->m_Events.AddEventAtOffset([this]
                {
                    cast = false;
                }, 5000ms);
            }
        }

        void OnSpellCast(SpellInfo const* spellInfo) override
        {
            if (spellInfo->Id == SPELL_ETERNAL_TWILIGHT)
                cast = false;
        }

        void Tentacles()
        {
            uint8 count = 3;
            for (uint8 i = 1; i <= count; ++i)
            {
                me->m_Events.AddEventAtOffset([this]() -> void
                {
                    Unit* target = me->FindNearestCreature(122832, 100.0f);
                    if (!target)
                        return;

                    Position pos(target->GetPosition());
                    me->MovePosition(pos, frand(12, 25), frand(14, 25));
                    me->SummonCreature(122827, pos);
                }, Milliseconds(10 * i));
            }
        }

        void UpdateAI(uint32 diff) override 
        {
            if (!UpdateVictim())
                return;

            if (me->GetMap()->GetDifficultyID() == DIFFICULTY_MYTHIC || me->GetMap()->GetDifficultyID() == DIFFICULTY_MYTHIC_KEYSTONE)
            {
                if (PowerUpdate)
                {
                    if (PowerUpdate <= diff)
                    {
                        if (me->GetPower(POWER_ENERGY) == 100 && !me->HasUnitState(UNIT_STATE_CASTING))
                        {
                            me->SetPower(POWER_ENERGY, 0);
                            DoCast(me, SPELL_SUM_VOIDTENDER_L, true);
                            DoCast(me, SPELL_SUM_VOIDTENDER_R, true);
                            PowerUpdate = 500;
                        }
                    }
                    else
                        PowerUpdate -= diff;
                }
            }

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_TENTACLES:
                    Tentacles();
                    events.RescheduleEvent(EVENT_TENTACLES, 30000ms);
                    break;
                case EVENT_FEAR:
                    if (!cast)
                        me->InterruptSpell(CURRENT_GENERIC_SPELL);
                    DoCast(SPELL_FEAR);
                    events.RescheduleEvent(EVENT_FEAR, 33000ms);
                    break;
                case EVENT_ENTROPIC_FORCE:
                    if (!cast)
                        me->InterruptSpell(CURRENT_GENERIC_SPELL);
                    DoCast(SPELL_ENTROPIC_FORCE);
                    events.RescheduleEvent(EVENT_ENTROPIC_FORCE, 61000ms);
                    break;
                }
            }
            if (!pause || !cast)
                DoSpellAttackIfReady(SPELL_DARK_BLAST);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_viceroy_nezharAI (creature);
    }
};

//122832
class npc_nezhar_center_point : public CreatureScript
{
public:
    npc_nezhar_center_point() : CreatureScript("npc_nezhar_center_point") {}

    struct npc_nezhar_center_pointAI : public ScriptedAI
    {
        npc_nezhar_center_pointAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_IMMUNE_TO_NPC | UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_UNINTERACTIBLE);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nezhar_center_pointAI(creature);
    }
};

//125102
class npc_sott_void_portal : public CreatureScript
{
public:
    npc_sott_void_portal() : CreatureScript("npc_sott_void_portal") {}

    struct npc_sott_void_portalAI : public ScriptedAI
    {
        npc_sott_void_portalAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE);
        }

        void IsSummonedBy(WorldObject* summoner) override 
        { 
            if (summoner->GetEntry() == NPC_NEZHAR)
            {
                me->m_Events.AddEventAtOffset([this]
                {
                    me->SummonCreature(NPC_ALLERIA_E1, 6114.09f, 10367.71f, 19.89f, 3.89f);
                    me->SummonCreature(NPC_LURA_LOCUSWALKER, 6120.97f, 10359.79f, 19.89f, 3.87f);
                }, 500ms);
                me->m_Events.AddEventAtOffset([this]
                {
                    me->DespawnOrUnsummon();
                }, 2000ms);
            }
            if (summoner->GetEntry() == NPC_LURA)
            {
                if (me->GetPositionX() == 5993.89f && me->GetPositionY() == 10259.29f)
                    me->SummonCreature(NPC_LURA_RIFT_WARDEN, 5992.85f, 10250.09f, 14.64f, 1.55f);

                if (me->GetPositionX() == 6017.91f && me->GetPositionY() == 10236.09f)
                    me->SummonCreature(NPC_LURA_RIFT_WARDEN, 6007.29f, 10234.70f, 14.01f, 0.49f);
            }
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
        {
            if (summon->GetEntry() == NPC_LURA_RIFT_WARDEN)
                me->KillSelf();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_sott_void_portalAI(creature);
    }
};

//122827
class npc_nezhar_tentacle : public CreatureScript
{
public:
    npc_nezhar_tentacle() : CreatureScript("npc_nezhar_tentacle") {}

    struct npc_nezhar_tentacleAI : public ScriptedAI
    {
        npc_nezhar_tentacleAI(Creature* creature) : ScriptedAI(creature) 
        {
            me->AddAura(SPELL_TENTACLE_VISUAL, me);
            me->SetControlled(1, UNIT_STATE_NOT_MOVE);
        }

        EventMap events;

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.RescheduleEvent(EVENT_1, Milliseconds(urand(2500, 5000)));
        }

        void IsSummonedBy(WorldObject* /*summoner*/) override
        {
            me->m_Events.AddEventAtOffset([this]
            {
                DoCast(me, SPELL_UNSTABLE_ENTRANCE);
            }, 500ms);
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
                case EVENT_1:
                    DoCast(SPELL_VOID_LASHING);
                    events.RescheduleEvent(EVENT_1, 6000ms);
                    break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nezhar_tentacleAI(creature);
    }
};

//125615
class npc_nezhar_shadowguard_voidtender : public CreatureScript
{
public:
    npc_nezhar_shadowguard_voidtender() : CreatureScript("npc_nezhar_shadowguard_voidtender") {}

    struct npc_nezhar_shadowguard_voidtenderAI : public ScriptedAI
    {
        npc_nezhar_shadowguard_voidtenderAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK, true);
            me->ApplySpellImmune(0, IMMUNITY_EFFECT, SPELL_EFFECT_KNOCK_BACK_DEST, true);
        }

        void IsSummonedBy(WorldObject* /*summoner*/) override
        {
            me->m_Events.AddEventAtOffset([this]
            {
                if (Creature* nezhar = me->FindNearestCreature(NPC_NEZHAR, 100.0f, true))
                    DoCast(nezhar, SPELL_DARK_PROTECT);
            }, 1500ms);
        }

        void UpdateAI(uint32 /*diff*/) override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nezhar_shadowguard_voidtenderAI(creature);
    }
};

//124947
class npc_nezhar_void_flayer : public CreatureScript
{
public:
    npc_nezhar_void_flayer() : CreatureScript("npc_nezhar_void_flayer") {}

    struct npc_nezhar_void_flayerAI : public ScriptedAI
    {
        npc_nezhar_void_flayerAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetControlled(1, UNIT_STATE_NOT_MOVE);
        }

        EventMap events;

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.RescheduleEvent(EVENT_1, 1500ms);
        }

        void SpellHit(WorldObject* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_CALL_FOR_HELP)
                DoZoneInCombat();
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
                case EVENT_1:
                    DoCast(SPELL_DARK_FLAY);
                    events.RescheduleEvent(EVENT_1, 8000ms);
                    break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nezhar_void_flayerAI(creature);
    }
};

//122423
class npc_nezhar_grand_shadow_weaver : public CreatureScript
{
public:
    npc_nezhar_grand_shadow_weaver() : CreatureScript("npc_nezhar_grand_shadow_weaver") {}

    struct npc_nezhar_grand_shadow_weaverAI : public ScriptedAI
    {
        npc_nezhar_grand_shadow_weaverAI(Creature* creature) : ScriptedAI(creature), summons(me) { }

        EventMap events;
        SummonList summons;

        void Reset() override
        {
            events.Reset();
            summons.DespawnAll();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.RescheduleEvent(EVENT_1, 4000ms);
            events.RescheduleEvent(EVENT_2, 10000ms);
            events.RescheduleEvent(EVENT_3, 12000ms);
        }

        void JustSummoned(Creature* summoned) override
        {
            summons.Summon(summoned);
        }

        void SpellHit(WorldObject* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_CALL_FOR_HELP)
                DoZoneInCombat();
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
                case EVENT_1:
                    DoCast(SPELL_DARK_MATTER);
                    events.RescheduleEvent(EVENT_1, 16000ms);
                    break;
                case EVENT_2:
                    DoCast(SPELL_DARK_SPLICE);
                    events.RescheduleEvent(EVENT_2, 20000ms);
                    break;
                case EVENT_3:
                    DoCast(SPELL_ESSENCE_SPLIT);
                    events.RescheduleEvent(EVENT_3, 25000ms);
                    break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nezhar_grand_shadow_weaverAI(creature);
    }
};

//124964
class npc_nezhar_unstable_dark_matter : public CreatureScript
{
public:
    npc_nezhar_unstable_dark_matter() : CreatureScript("npc_nezhar_unstable_dark_matter") {}

    struct npc_nezhar_unstable_dark_matterAI : public ScriptedAI
    {
        npc_nezhar_unstable_dark_matterAI(Creature* creature) : ScriptedAI(creature) 
        {
            me->SetReactState(REACT_PASSIVE);
        }

        EventMap events;

        void IsSummonedBy(WorldObject* /*summoner*/) override
        {
            events.RescheduleEvent(EVENT_1, 1000ms);
        }

        void Reset() override { }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                case EVENT_1:
                    DoCast(SPELL_COLLAPSE);
                    events.RescheduleEvent(EVENT_1, 5500ms);
                    break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nezhar_unstable_dark_matterAI(creature);
    }
};

//124967
class npc_nezhar_shadow_weaver_essence : public CreatureScript
{
public:
    npc_nezhar_shadow_weaver_essence() : CreatureScript("npc_nezhar_shadow_weaver_essence") {}

    struct npc_nezhar_shadow_weaver_essenceAI : public ScriptedAI
    {
        npc_nezhar_shadow_weaver_essenceAI(Creature* creature) : ScriptedAI(creature) { }

        EventMap events;

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.RescheduleEvent(EVENT_1, 3000ms);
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
                case EVENT_1:
                    DoCast(SPELL_DARK_SPLICE_1);
                    events.RescheduleEvent(EVENT_1, Milliseconds(urand(8000,10000)));
                    break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nezhar_shadow_weaver_essenceAI(creature);
    }
};

//122404
class npc_nezhar_shadowguard_voidbender : public CreatureScript
{
public:
    npc_nezhar_shadowguard_voidbender() : CreatureScript("npc_nezhar_shadowguard_voidbender") {}

    struct npc_nezhar_shadowguard_voidbenderAI : public ScriptedAI
    {
        npc_nezhar_shadowguard_voidbenderAI(Creature* creature) : ScriptedAI(creature) {}

        EventMap events;

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.RescheduleEvent(EVENT_1, Milliseconds(urand(3000, 6000)));
        }

        void SpellHit(WorldObject* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_CALL_FOR_HELP)
                DoZoneInCombat();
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
                case EVENT_1:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 40.0f, true))
                        DoCast(target, SPELL_ENTROPIC_MIST);
                    events.RescheduleEvent(EVENT_1, Milliseconds(urand(5000, 8000)));
                    break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_nezhar_shadowguard_voidbenderAI(creature);
    }
};

//122478
class npc_sott_void_discharge : public CreatureScript
{
public:
    npc_sott_void_discharge() : CreatureScript("npc_sott_void_discharge") {}

    struct npc_sott_void_dischargeAI : public ScriptedAI
    {
        npc_sott_void_dischargeAI(Creature* creature) : ScriptedAI(creature) { }

        EventMap events;

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.RescheduleEvent(EVENT_1, 2000ms);
        }

        void SpellHit(WorldObject* /*caster*/, SpellInfo const* spell) override
        {
            if (spell->Id == SPELL_CALL_FOR_HELP)
                DoZoneInCombat();
        }

        void JustDied(Unit* /*killer*/) override
        {
            DoCast(me, SPELL_DARK_OUTBREAK);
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
                case EVENT_1:
                    DoCast(me, SPELL_CORRUPT_TOUCH);
                    break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_sott_void_dischargeAI(creature);
    }
};

//244916
class spell_nezhar_void_lashing : public AuraScript
{
    PrepareAuraScript(spell_nezhar_void_lashing)

    void OnTick(AuraEffect const* /*aurEff*/)
    {
        auto target = GetTarget();

        if (!target)
            return;

        target->CastSpell(target, SPELL_VOID_LASHING_DEBUFF, true);
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_nezhar_void_lashing::OnTick, EFFECT_0, SPELL_AURA_PERIODIC_DAMAGE);
    }
};

void AddSC_boss_viceroy_nezhar()
{
    RegisterCreatureAI(boss_viceroy_nezhar::boss_viceroy_nezharAI);
    RegisterCreatureAI(npc_nezhar_center_point::npc_nezhar_center_pointAI);
    RegisterCreatureAI(npc_nezhar_tentacle::npc_nezhar_tentacleAI);
    RegisterCreatureAI(npc_nezhar_shadowguard_voidtender::npc_nezhar_shadowguard_voidtenderAI);
    RegisterCreatureAI(npc_nezhar_void_flayer::npc_nezhar_void_flayerAI);
    RegisterCreatureAI(npc_nezhar_grand_shadow_weaver::npc_nezhar_grand_shadow_weaverAI);
    RegisterCreatureAI(npc_nezhar_unstable_dark_matter::npc_nezhar_unstable_dark_matterAI);
    RegisterCreatureAI(npc_nezhar_shadow_weaver_essence::npc_nezhar_shadow_weaver_essenceAI);
    RegisterCreatureAI(npc_nezhar_shadowguard_voidbender::npc_nezhar_shadowguard_voidbenderAI);
    RegisterCreatureAI(npc_sott_void_discharge::npc_sott_void_dischargeAI);
    RegisterCreatureAI(npc_sott_void_portal::npc_sott_void_portalAI);
    RegisterSpellScript(spell_nezhar_void_lashing);
}