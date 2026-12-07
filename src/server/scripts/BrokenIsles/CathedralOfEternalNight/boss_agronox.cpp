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

enum AgronoxSpells
{
    SPELL_FULMINATING_LASHERS = 236527,
    SPELL_POISONOUS_SPORES    = 236524,
    SPELL_TIMBER_SMASH        = 235751,
    SPELL_SUCCULENT_LASHERS   = 236639    // Mythic
};

enum AgronoxTexts
{
    SAY_AGRONOX_AGGRO = 0,
    SAY_AGRONOX_KILL  = 2,
    SAY_AGRONOX_DEATH = 3
};

struct boss_agronox : public BossAI
{
    boss_agronox(Creature* creature) : BossAI(creature, DATA_AGRONOX) { }

    void Reset() override
    {
        _Reset();
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_AGRONOX_AGGRO);

        events.ScheduleEvent(SPELL_FULMINATING_LASHERS, 5s);
        events.ScheduleEvent(SPELL_POISONOUS_SPORES, 5s);
        events.ScheduleEvent(SPELL_TIMBER_SMASH, 5s);
        if (IsMythic())
            events.ScheduleEvent(SPELL_SUCCULENT_LASHERS, 5s);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->IsPlayer())
            Talk(SAY_AGRONOX_KILL);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_AGRONOX_DEATH);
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
};

void AddSC_boss_agronox()
{
    RegisterCreatureAI(boss_agronox);
}
