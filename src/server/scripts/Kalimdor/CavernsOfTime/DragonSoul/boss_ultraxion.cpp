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
#include "dragon_soul.h"

namespace Scripts::Kalimdor::DragonSoul::Ultraxion
{
namespace Spells
{
    // Ids taken from the client spell list (Wowhead npc=55294)
    static constexpr uint32 TwilightShift      = 106368;
    static constexpr uint32 FadingLight        = 105925;
    static constexpr uint32 TwilightEruption   = 106388;
    static constexpr uint32 TwilightBurst      = 106415;
    static constexpr uint32 HourOfTwilight     = 103327;
    static constexpr uint32 UnstableMonstrosity = 106372;
    static constexpr uint32 LoomingDarkness    = 106498;
    static constexpr uint32 LastDefenderOfAzeroth = 106218;
}

namespace Events
{
    static constexpr uint8 TwilightShift    = 1;
    static constexpr uint8 FadingLight      = 2;
    static constexpr uint8 TwilightEruption = 3;
    static constexpr uint8 TwilightBurst    = 4;
    static constexpr uint8 HourOfTwilight   = 5;
}

// 55294 - Ultraxion
struct boss_ultraxion : public BossAI
{
    boss_ultraxion(Creature* creature) : BossAI(creature, DATA_ULTRAXION) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        DoCastSelf(Spells::LastDefenderOfAzeroth, true);
        DoCastSelf(Spells::TwilightShift, true);

        events.ScheduleEvent(Events::FadingLight, 10s);
        events.ScheduleEvent(Events::TwilightEruption, 15s);
        events.ScheduleEvent(Events::TwilightBurst, 20s);
        events.ScheduleEvent(Events::HourOfTwilight, 45s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
        instance->SetBossState(DATA_ULTRAXION, DONE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!_enraged && me->HealthBelowPct(20))
        {
            _enraged = true;
            me->RemoveAurasDueToSpell(Spells::TwilightShift);
            DoCastSelf(Spells::UnstableMonstrosity);
            DoCastSelf(Spells::LoomingDarkness);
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
                case Events::FadingLight:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, Spells::FadingLight);
                    events.Repeat(20s);
                    break;
                case Events::TwilightEruption:
                    DoCastSelf(Spells::TwilightEruption);
                    events.Repeat(18s);
                    break;
                case Events::TwilightBurst:
                    DoCastSelf(Spells::TwilightBurst);
                    events.Repeat(12s);
                    break;
                case Events::HourOfTwilight:
                    DoCastSelf(Spells::HourOfTwilight);
                    events.Repeat(60s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        me->DoMeleeAttackIfReady();
    }

    bool _enraged = false;
};

}

void AddSC_boss_ultraxion()
{
    using namespace Scripts::Kalimdor::DragonSoul::Ultraxion;

    RegisterDragonSoulCreatureAI(boss_ultraxion);
}
