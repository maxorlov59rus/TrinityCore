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

namespace Scripts::Pandaria::TempleOfTheJadeSerpent::WiseMari
{
namespace Spells
{
    static constexpr uint32 Hydrolance      = 106055;
    static constexpr uint32 WaterBubble     = 106062;
    static constexpr uint32 CallWater       = 106462;
    static constexpr uint32 WashAway        = 106334;
    static constexpr uint32 CorruptedWaters = 115167;
    static constexpr uint32 BubbleBurst     = 106612;
}

namespace Events
{
    static constexpr uint8 Hydrolance  = 1;
    static constexpr uint8 WaterBubble = 2;
    static constexpr uint8 CallWater   = 3;
    static constexpr uint8 WashAway    = 4;
}

// 56448 - Wise Mari
struct boss_wise_mari : public BossAI
{
    boss_wise_mari(Creature* creature) : BossAI(creature, DATA_WISE_MARI) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        events.ScheduleEvent(Events::Hydrolance, 4s);
        events.ScheduleEvent(Events::WaterBubble, 9s);
        events.ScheduleEvent(Events::CallWater, 15s);
        events.ScheduleEvent(Events::WashAway, 22s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
        instance->SetBossState(DATA_WISE_MARI, DONE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!_corrupted && me->HealthBelowPct(30))
        {
            _corrupted = true;
            DoCastSelf(Spells::CorruptedWaters);
        }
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
                case Events::Hydrolance:
                    DoCastVictim(Spells::Hydrolance, false);
                    events.Repeat(6s);
                    break;
                case Events::WaterBubble:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, Spells::WaterBubble);
                    events.Repeat(14s);
                    break;
                case Events::CallWater:
                    DoCastSelf(Spells::CallWater);
                    DoCastSelf(Spells::BubbleBurst);
                    events.Repeat(20s);
                    break;
                case Events::WashAway:
                    DoCastSelf(Spells::WashAway);
                    events.Repeat(24s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        me->DoMeleeAttackIfReady();
    }

    bool _corrupted = false;
};

}

void AddSC_boss_wise_mari()
{
    using namespace Scripts::Pandaria::TempleOfTheJadeSerpent::WiseMari;

    RegisterTempleOfTheJadeSerpentCreatureAI(boss_wise_mari);
}
