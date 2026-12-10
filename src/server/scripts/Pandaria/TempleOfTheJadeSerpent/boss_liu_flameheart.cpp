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

#include "Creature.h"
#include "InstanceScript.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "temple_of_the_jade_serpent.h"

namespace Scripts::Pandaria::TempleOfTheJadeSerpent::LiuFlameheart
{
namespace Spells
{
    static constexpr uint32 SerpentStrike = 106823;
    static constexpr uint32 SerpentKick   = 106856;
    static constexpr uint32 SerpentWave   = 106938;
    static constexpr uint32 JadeStrike    = 106841;
    static constexpr uint32 JadeKick      = 106864;
    static constexpr uint32 JadeWave      = 107053;
    static constexpr uint32 JadeFire      = 107045;
}

namespace Events
{
    static constexpr uint8 Strike = 1;
    static constexpr uint8 Kick   = 2;
    static constexpr uint8 Wave   = 3;
    static constexpr uint8 Fire   = 4;
}

// 56732 - Liu Flameheart
struct boss_liu_flameheart : public BossAI
{
    boss_liu_flameheart(Creature* creature) : BossAI(creature, DATA_LIU_FLAMEHEART) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        events.ScheduleEvent(Events::Strike, 4s);
        events.ScheduleEvent(Events::Kick, 8s);
        events.ScheduleEvent(Events::Wave, 14s);
        events.ScheduleEvent(Events::Fire, 20s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
        instance->SetBossState(DATA_LIU_FLAMEHEART, DONE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!_jade && me->HealthBelowPct(50))
            _jade = true;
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
                case Events::Strike:
                    DoCastVictim(_jade ? Spells::JadeStrike : Spells::SerpentStrike, false);
                    events.Repeat(6s);
                    break;
                case Events::Kick:
                    DoCastVictim(_jade ? Spells::JadeKick : Spells::SerpentKick, false);
                    events.Repeat(10s);
                    break;
                case Events::Wave:
                    DoCastSelf(_jade ? Spells::JadeWave : Spells::SerpentWave);
                    events.Repeat(16s);
                    break;
                case Events::Fire:
                    DoCastSelf(Spells::JadeFire);
                    events.Repeat(22s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        me->DoMeleeAttackIfReady();
    }

    bool _jade = false;
};

}

void AddSC_boss_liu_flameheart()
{
    using namespace Scripts::Pandaria::TempleOfTheJadeSerpent::LiuFlameheart;

    RegisterTempleOfTheJadeSerpentCreatureAI(boss_liu_flameheart);
}
