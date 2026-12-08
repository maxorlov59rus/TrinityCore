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

#include "return_to_karazhan.h"

enum Says
{
    SAY_AGGRO           = 0,
    SAY_EVOCATION       = 1,
    SAY_DEATH           = 2,
};

enum Spells
{
    SPELL_COSMETIC_MANA_DRAIN       = 228840,
    SPELL_VOLATILE_ENERGY_FILTER    = 234416,
    SPELL_VOLATILE_ENERGY           = 227267,
    SPELL_POWER_DISCHARGE_FILTER    = 227278,
    SPELL_EVOCATION                 = 227254,
    SPELL_OVERLOAD                  = 227257,

    //Volatile Energy
    SPELL_VOLATILE_ENERGY_PASSIVE   = 227268,
    SPELL_ARC_LIGHTNING             = 227270,
    SPELL_STATIC_CHARGE             = 228735,
};

enum eEvents
{
    EVENT_SUM_VOLATILE_ENERGY       = 1,
    EVENT_POWER_DISCHARGE           = 2,
    EVENT_MANA_CHECK                = 3,
};

enum CuratorEvents
{
    CURATOR_EVENT_STATIC_CHARGE     = 1,
};

//114247
class boss_the_curator : public CreatureScript
{
public:
    boss_the_curator() : CreatureScript("boss_the_curator") {}

    struct boss_the_curatorAI : public BossAI
    {
        boss_the_curatorAI(Creature* creature) : BossAI(creature, DATA_THE_CURATOR_RTK)
        {
            me->GetMotionMaster()->MovePath(me->GetEntry() * 100, true);
        }

        bool phaseRegenMana;

        void Reset() override
        {
            _Reset();
            phaseRegenMana = false;
            me->SetReactState(REACT_AGGRESSIVE);
            me->SetPower(POWER_MANA, me->GetMaxPower(POWER_MANA));
        }

        void JustEngagedWith(Unit* who) override
        {
            Talk(SAY_AGGRO);
            _JustEngagedWith(who);
            DoCast(me, SPELL_COSMETIC_MANA_DRAIN, true);
            DefaultEvent();

            events.RescheduleEvent(EVENT_MANA_CHECK, 500ms);
        }

        void DefaultEvent()
        {
            events.RescheduleEvent(EVENT_SUM_VOLATILE_ENERGY, 6000ms);
            events.RescheduleEvent(EVENT_POWER_DISCHARGE, 13000ms);
        }

        bool CheckHomeDistToEvade(uint32 /*diff*/, float dist, float x, float y, float z)
        {
            if (!me->IsInCombat())
                return false;

            if (me->GetDistance(x, y, z) > dist)
            {
                EnterEvadeMode(EvadeReason::Other);
                return true;
            }

            return false;
        }

        void JustDied(Unit* /*killer*/) override
        {
            Talk(SAY_DEATH);
            _JustDied();

            Map::PlayerList const& players = me->GetMap()->GetPlayers();
            for (Map::PlayerList::const_iterator itr = players.begin(); itr != players.end(); ++itr)
            {
                if (Player* pPlayer = itr->GetSource())
                    pPlayer->CastSpell(pPlayer, 232563);
            }

            if (Creature* mediv = me->FindNearestCreature(115491, 300.0f, true))
            {
                mediv->m_Events.AddEventAtOffset([mediv]() -> void
                {
                    mediv->AI()->Talk(0);
                    mediv->RemoveAura(229485);
                }, 5000ms);

                mediv->m_Events.AddEventAtOffset([mediv]() -> void
                {
                    mediv->AI()->Talk(1);
                    mediv->DespawnOrUnsummon(9000ms);
                }, 15000ms);
            }
            if (Creature* golem = me->FindNearestCreature(114462, 300.0f, true))
            {
                golem->m_Events.AddEventAtOffset([golem]() -> void
                {
                    golem->RemoveAura(229606);
                }, 9000ms);

                golem->m_Events.AddEventAtOffset([golem]() -> void
                {
                    golem->AI()->Talk(0);
                    golem->DespawnOrUnsummon(11000ms);
                }, 11000ms);
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (CheckHomeDistToEvade(diff, 64.0f, -11096.19f, -1850.77f, 165.76f))
                return;

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_SUM_VOLATILE_ENERGY:
                        DoCast(me, SPELL_VOLATILE_ENERGY_FILTER, true);
                        events.RescheduleEvent(EVENT_SUM_VOLATILE_ENERGY, 10000ms);
                        break;
                    case EVENT_POWER_DISCHARGE:
                        DoCast(me, SPELL_POWER_DISCHARGE_FILTER, true);
                        events.RescheduleEvent(EVENT_POWER_DISCHARGE, 14000ms);
                        break;
                    case EVENT_MANA_CHECK:
                        if (me->GetPowerPct(POWER_MANA) < 1.0f && !phaseRegenMana)
                        {
                            phaseRegenMana = true;
                            events.CancelEvent(EVENT_SUM_VOLATILE_ENERGY);
                            events.CancelEvent(EVENT_POWER_DISCHARGE);
                            me->AttackStop();
                            me->RemoveAurasDueToSpell(SPELL_COSMETIC_MANA_DRAIN);
                            DoCast(me, SPELL_EVOCATION, true);
                            Talk(SAY_EVOCATION);
                        }
                        else if (me->GetPowerPct(POWER_MANA) > 99.0f && phaseRegenMana)
                        {
                            phaseRegenMana = false;
                            DefaultEvent();
                            DoCast(me, SPELL_OVERLOAD, true);
                            DoCast(me, SPELL_COSMETIC_MANA_DRAIN, true);
                            me->SetReactState(REACT_AGGRESSIVE);
                        }
                        events.RescheduleEvent(EVENT_MANA_CHECK, 500ms);
                        break;
                }
            }
            me->DoMeleeAttackIfReady();
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_the_curatorAI (creature);
    }
};

//114249
class npc_curator_volatile_energy : public CreatureScript
{
public:
    npc_curator_volatile_energy() : CreatureScript("npc_curator_volatile_energy") {}

    struct npc_curator_volatile_energyAI : public ScriptedAI
    {
        npc_curator_volatile_energyAI(Creature* creature) : ScriptedAI(creature)
        {
            me->SetReactState(REACT_PASSIVE);
        }

        EventMap events;

        void Reset() override
        {
            events.Reset();
        }

        void IsSummonedBy(WorldObject* /*summoner*/) override
        {
            DoCast(me, SPELL_VOLATILE_ENERGY_PASSIVE, true);
            events.RescheduleEvent(CURATOR_EVENT_STATIC_CHARGE, 7000ms);
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case CURATOR_EVENT_STATIC_CHARGE:
                        DoCast(me, SPELL_STATIC_CHARGE, true);
                        events.RescheduleEvent(CURATOR_EVENT_STATIC_CHARGE, 12000ms);
                        break;
                }
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_curator_volatile_energyAI(creature);
    }
};

//227270, 227257
class spell_curator_arc_lightning : public SpellScriptLoader
{
    public:
        spell_curator_arc_lightning() : SpellScriptLoader("spell_curator_arc_lightning") {}

        class spell_curator_arc_lightning_SpellScript : public SpellScript
        {
            PrepareSpellScript(spell_curator_arc_lightning_SpellScript);

            void DealDamage()
            {
                if (!GetCaster())
                    return;

                if (Aura* aura = GetCaster()->GetAura(GetSpellInfo()->Id))
                    SetHitDamage(GetHitDamage() * (aura->GetStackAmount() + 1));
            }

            void Register() override
            {
                OnHit += SpellHitFn(spell_curator_arc_lightning_SpellScript::DealDamage);
            }
        };

        SpellScript* GetSpellScript() const override
        {
            return new spell_curator_arc_lightning_SpellScript();
        }
};

void AddSC_boss_the_curator()
{
    new boss_the_curator();
    new npc_curator_volatile_energy();
    new spell_curator_arc_lightning();
}
