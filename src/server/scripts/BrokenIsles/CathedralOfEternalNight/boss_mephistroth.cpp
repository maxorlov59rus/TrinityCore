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

enum MephistrothSpells
{
    SPELL_CARRION_SWARM     = 233155,
    SPELL_DARK_SOLITUDE     = 234817,
    SPELL_DEMONIC_UPHEAVAL  = 233196,
    SPELL_SHADOW_FADE       = 233206
};

enum MephistrothTexts
{
    SAY_MEPHISTROTH_AGGRO = 0,
    SAY_MEPHISTROTH_COMBAT,
    SAY_MEPHISTROTH_DEATH
};

enum MephistrothCurrency
{
    CURRENCY_MEPHISTROTH_REWARD = 1314
};

struct boss_mephistroth : public BossAI
{
    boss_mephistroth(Creature* creature) : BossAI(creature, DATA_MEPHISTROTH) { }

    void Reset() override
    {
        _Reset();
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        Talk(SAY_MEPHISTROTH_AGGRO);

        events.ScheduleEvent(SPELL_CARRION_SWARM, 5s);
        events.ScheduleEvent(SPELL_DARK_SOLITUDE, 5s);
        events.ScheduleEvent(SPELL_DEMONIC_UPHEAVAL, 5s);
        events.ScheduleEvent(SPELL_SHADOW_FADE, 5s);
    }

    void JustDied(Unit* killer) override
    {
        BossAI::JustDied(killer);
        Talk(SAY_MEPHISTROTH_DEATH);

        if (instance)
            me->GetMap()->DoOnPlayers([this](Player* player)
            {
                player->ModifyCurrency(CURRENCY_MEPHISTROTH_REWARD, 1);
            });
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
            events.Repeat(5s);
        }

        me->DoMeleeAttackIfReady();
    }
};

void AddSC_boss_mephistroth()
{
    RegisterCreatureAI(boss_mephistroth);
}
