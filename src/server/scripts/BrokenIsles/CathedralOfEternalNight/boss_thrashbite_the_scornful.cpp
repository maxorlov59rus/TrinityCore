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

#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "cathedral_of_eternal_night.h"

enum ThrashbiteSpells
{
    SPELL_PULVERIZING_CUDGEL = 237276,
    SPELL_SCORNFUL_GAZE      = 237726,
    SPELL_SCORNFUL_CHARGE    = 238462,
    SPELL_HEAVE_CUDGEL       = 243124
};

enum ThrashbiteTexts
{
    SAY_THRASHBITE_AGGRO = 0,
    SAY_THRASHBITE_COMBAT,
    SAY_THRASHBITE_DEATH
};

enum ThrashbiteMisc
{
    ACTION_INTRO_FINISHED = 1
};

Position const ThrashbiteHomePosition = { -528.8203f, 2525.414f, 439.7709f, 3.187753f };

struct boss_thrashbite_the_scornful : public BossAI
{
    boss_thrashbite_the_scornful(Creature* creature) : BossAI(creature, DATA_THRASHBITE_THE_SCORNFUL) { }

    void Reset() override
    {
        _Reset();
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        _introDone = false;
    }

    void DoAction(int32 action) override
    {
        if (action != ACTION_INTRO_FINISHED || _introDone)
            return;

        _introDone = true;
        me->GetMotionMaster()->MoveJump(EVENT_JUMP, ThrashbiteHomePosition, 20.0f, 7.0f, 10.0f);
        me->RemoveUnitFlag(UNIT_FLAG_UNINTERACTIBLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        me->SetHomePosition(ThrashbiteHomePosition);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_THRASHBITE_AGGRO);

        events.ScheduleEvent(SPELL_HEAVE_CUDGEL, 30s);
        events.ScheduleEvent(SPELL_PULVERIZING_CUDGEL, 5s);
        events.ScheduleEvent(SPELL_SCORNFUL_GAZE, 15s);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_THRASHBITE_DEATH);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!_introDone && who->IsPlayer() && me->IsWithinDist(who, 25.0f, false))
            DoAction(ACTION_INTRO_FINISHED);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case SPELL_HEAVE_CUDGEL:
                    DoCast(SPELL_HEAVE_CUDGEL);
                    events.Repeat(30s);
                    break;
                case SPELL_PULVERIZING_CUDGEL:
                    DoCast(SPELL_PULVERIZING_CUDGEL);
                    events.Repeat(5s);
                    break;
                case SPELL_SCORNFUL_GAZE:
                    DoCast(SPELL_SCORNFUL_GAZE);
                    events.ScheduleEvent(SPELL_SCORNFUL_CHARGE, 7s);
                    events.Repeat(30s);
                    break;
                case SPELL_SCORNFUL_CHARGE:
                    DoCast(SPELL_SCORNFUL_CHARGE);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }

private:
    bool _introDone = false;
};

enum GazeraxSpells
{
    SPELL_BLINDING_GLARE      = 239232,
    SPELL_FEL_GLARE           = 239201,
    SPELL_FOCUSED_DESTRUCTION = 239235
};

struct npc_gazerax : public ScriptedAI
{
    npc_gazerax(Creature* creature) : ScriptedAI(creature), _instance(creature->GetInstanceScript()) { }

    void Reset() override
    {
        events.Reset();
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.ScheduleEvent(SPELL_BLINDING_GLARE, 5s);
        events.ScheduleEvent(SPELL_FEL_GLARE, 5s);
        events.ScheduleEvent(SPELL_FOCUSED_DESTRUCTION, 5s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (_instance)
            if (Creature* thrashbite = _instance->GetCreature(DATA_THRASHBITE_THE_SCORNFUL))
                thrashbite->AI()->DoAction(ACTION_INTRO_FINISHED);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            DoCast(eventId);
            events.Repeat(5s, 10s);
        }

        me->DoMeleeAttackIfReady();
    }

private:
    EventMap events;
    InstanceScript* _instance;
};

void AddSC_boss_thrashbite_the_scornful()
{
    RegisterCreatureAI(boss_thrashbite_the_scornful);
    RegisterCreatureAI(npc_gazerax);
}
