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

namespace Scripts::Kalimdor::DragonSoul::Blackhorn
{
namespace Spells
{
    // Ids taken from the client spell list (Wowhead npc=56427)
    static constexpr uint32 Blast               = 107518;
    static constexpr uint32 Sunder              = 57795;
    static constexpr uint32 DevastatingRoar     = 108044;
    static constexpr uint32 Vengeance           = 108045;
    static constexpr uint32 BrutalStrike        = 107567;
    static constexpr uint32 TwilightOnslaught   = 107588;
    static constexpr uint32 DeckFire            = 110095;
    static constexpr uint32 Broadside           = 110153;
}

namespace Events
{
    static constexpr uint8 Blast             = 1;
    static constexpr uint8 Sunder            = 2;
    static constexpr uint8 DevastatingRoar   = 3;
    static constexpr uint8 BrutalStrike      = 4;
    static constexpr uint8 Broadside         = 5;
    static constexpr uint8 Vengeance         = 6;
}

// 56427 - Warmaster Blackhorn
struct boss_warmaster_blackhorn : public BossAI
{
    boss_warmaster_blackhorn(Creature* creature) : BossAI(creature, DATA_WARMASTER_BLACKHORN) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        Talk(0);
        events.ScheduleEvent(Events::Blast, 8s);
        events.ScheduleEvent(Events::Sunder, 6s);
        events.ScheduleEvent(Events::BrutalStrike, 12s);
        events.ScheduleEvent(Events::Broadside, 20s);
        events.ScheduleEvent(Events::DevastatingRoar, 30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
        instance->SetBossState(DATA_WARMASTER_BLACKHORN, DONE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (!_enraged && me->HealthBelowPct(20))
        {
            _enraged = true;
            DoCastSelf(Spells::Vengeance);
            DoCastSelf(Spells::TwilightOnslaught);
            DoCastSelf(Spells::DeckFire);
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
                case Events::Blast:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, Spells::Blast);
                    events.Repeat(14s);
                    break;
                case Events::Sunder:
                    DoCastVictim(Spells::Sunder, false);
                    events.Repeat(10s);
                    break;
                case Events::BrutalStrike:
                    DoCastVictim(Spells::BrutalStrike, false);
                    events.Repeat(16s);
                    break;
                case Events::Broadside:
                    DoCastSelf(Spells::Broadside);
                    events.Repeat(25s);
                    break;
                case Events::DevastatingRoar:
                    DoCastSelf(Spells::DevastatingRoar);
                    events.Repeat(35s);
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

void AddSC_boss_warmaster_blackhorn()
{
    using namespace Scripts::Kalimdor::DragonSoul::Blackhorn;

    RegisterDragonSoulCreatureAI(boss_warmaster_blackhorn);
}
