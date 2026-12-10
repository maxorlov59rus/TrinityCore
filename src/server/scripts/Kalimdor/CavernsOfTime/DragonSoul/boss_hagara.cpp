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
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "Spell.h"
#include "SpellAuras.h"
#include "dragon_soul.h"

namespace Scripts::Kalimdor::DragonSoul::Hagara
{
namespace Spells
{
    // Ids taken from the client spell list (Wowhead npc=55689)
    static constexpr uint32 IceSpear            = 105313;
    static constexpr uint32 IceTomb             = 70157;
    static constexpr uint32 ShatteredIce        = 105289;
    static constexpr uint32 IceWave             = 105314;
    static constexpr uint32 WaterShield         = 105259;
    static constexpr uint32 LightningStorm      = 136192;
    static constexpr uint32 LightningConductor  = 105367;
    static constexpr uint32 LightningRods       = 109557;
    static constexpr uint32 IceStorm            = 213083;
    static constexpr uint32 FocusedAssault      = 206891;
}

namespace Creatures
{
    static constexpr uint32 CrystalConductor = 56165;
}

namespace Events
{
    static constexpr uint8 IceSpear         = 1;
    static constexpr uint8 IceTomb          = 2;
    static constexpr uint8 IceWave          = 3;
    static constexpr uint8 LightningPhase   = 4;
    static constexpr uint8 IcePhase         = 5;
    static constexpr uint8 FocusedAssault   = 6;
}

enum class Phase : uint8
{
    Normal    = 0,
    Lightning = 1,
    Ice       = 2,
    Final     = 3
};

// 55689 - Hagara the Stormbinder
struct boss_hagara : public BossAI
{
    boss_hagara(Creature* creature) : BossAI(creature, DATA_HAGARA_THE_STORMBINDER), _phase(Phase::Normal) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        events.ScheduleEvent(Events::IceSpear, 6s);
        events.ScheduleEvent(Events::IceTomb, 12s);
        events.ScheduleEvent(Events::IceWave, 20s);
        events.ScheduleEvent(Events::LightningPhase, 30s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
        instance->SetBossState(DATA_HAGARA_THE_STORMBINDER, DONE);
    }

    void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (_phase != Phase::Final && me->HealthBelowPct(20))
        {
            _phase = Phase::Final;
            events.CancelEvent(Events::LightningPhase);
            events.CancelEvent(Events::IcePhase);
            DoCastSelf(Spells::IceStorm);
            events.ScheduleEvent(Events::LightningPhase, 5s);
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
                case Events::IceSpear:
                    DoCastVictim(Spells::IceSpear, false);
                    events.Repeat(8s);
                    break;
                case Events::IceTomb:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                        DoCast(target, Spells::IceTomb);
                    events.Repeat(18s);
                    break;
                case Events::IceWave:
                    DoCastSelf(Spells::IceWave);
                    events.Repeat(22s);
                    break;
                case Events::FocusedAssault:
                    DoCastVictim(Spells::FocusedAssault, false);
                    break;
                case Events::LightningPhase:
                    StartLightningPhase();
                    events.ScheduleEvent(Events::IcePhase, 28s);
                    break;
                case Events::IcePhase:
                    StartIcePhase();
                    if (_phase != Phase::Final)
                        events.ScheduleEvent(Events::LightningPhase, 28s);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        me->DoMeleeAttackIfReady();
    }

    void StartLightningPhase()
    {
        Talk(0);
        DoCastSelf(Spells::LightningStorm);
        DoCastSelf(Spells::LightningConductor);

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 100.0f);
        uint8 rods = 0;
        for (Player* player : players)
        {
            if (rods++ >= 3)
                break;
            player->CastSpell(player, Spells::LightningRods, true);
        }

        if (Creature* conductor = me->SummonCreature(Creatures::CrystalConductor, me->GetPositionX() + 8.0f,
            me->GetPositionY(), me->GetPositionZ(), 0.0f, TEMPSUMMON_TIMED_DESPAWN, 25s))
            conductor->AI()->AttackStart(me->GetVictim());
    }

    void StartIcePhase()
    {
        DoCastSelf(Spells::WaterShield);
        DoCastSelf(Spells::IceStorm);
    }

    Phase _phase;
};

}

void AddSC_boss_hagara()
{
    using namespace Scripts::Kalimdor::DragonSoul::Hagara;

    RegisterDragonSoulCreatureAI(boss_hagara);
}
