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

enum DomatraxSpells
{
    SPELL_CHAOTIC_ENERGY  = 234107,
    SPELL_FELSOUL_CLEAVE  = 236543,
    SPELL_FRENZY          = 243157
};

enum DomatraxTexts
{
    SAY_DOMATRAX_AGGRO = 0,
    SAY_DOMATRAX_COMBAT,
    SAY_DOMATRAX_DEATH
};

struct boss_domatrax : public BossAI
{
    boss_domatrax(Creature* creature) : BossAI(creature, DATA_DOMATRAX) { }

    void Reset() override
    {
        _Reset();
        me->SetUnitFlag(UNIT_FLAG_UNINTERACTIBLE | UNIT_FLAG_NON_ATTACKABLE | UNIT_FLAG_IMMUNE_TO_PC);
        hp25 = false;
        hp50 = false;
        hp90 = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_DOMATRAX_AGGRO);

        events.ScheduleEvent(SPELL_CHAOTIC_ENERGY, 5s);
        events.ScheduleEvent(SPELL_FELSOUL_CLEAVE, 5s);
        events.ScheduleEvent(SPELL_FRENZY, 5s);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_DOMATRAX_DEATH);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!hp90 && HealthBelowPct(90))
        {
            hp90 = true;
            Talk(SAY_DOMATRAX_COMBAT);
        }

        events.Update(diff);

        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;

        while (uint32 eventId = events.ExecuteEvent())
        {
            DoCast(eventId);
            events.Repeat(5s);
        }

        me->DoMeleeAttackIfReady();
    }

private:
    bool hp25;
    bool hp50;
    bool hp90;
};

void AddSC_boss_domatrax()
{
    RegisterCreatureAI(boss_domatrax);
}
