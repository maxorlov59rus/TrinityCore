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
 * with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include "Creature.h"
#include "InstanceScript.h"
#include "MotionMaster.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "SpellScript.h"
#include "dragon_soul.h"

namespace Scripts::Kalimdor::DragonSoul::Zonozz
{
namespace Spells
{
    static constexpr uint32 FocusedAnger          = 104543;
    static constexpr uint32 PsychicDrain          = 104322;
    static constexpr uint32 DisruptingShadows     = 103434;
    static constexpr uint32 VoidDiffusion         = 103527;
    static constexpr uint32 BlackBloodOfGorath    = 104377;
    static constexpr uint32 BlackBloodEruption    = 108794;
}

namespace Creatures
{
    static constexpr uint32 VoidOfTheUnmaking = 55334;
    static constexpr uint32 EyeOfGorath       = 55416;
    static constexpr uint32 FlailOfGorath     = 55417;
    static constexpr uint32 ClawOfGorath      = 55418;
}

namespace Events
{
    static constexpr uint8 FocusedAnger       = 1;
    static constexpr uint8 PsychicDrain       = 2;
    static constexpr uint8 DisruptingShadows  = 3;
    static constexpr uint8 VoidOfTheUnmaking  = 4;
    static constexpr uint8 EndOfBlackPhase    = 5;
}

namespace Texts
{
    static constexpr uint8 Aggro               = 0;
    static constexpr uint8 DisruptingShadows   = 1;
    static constexpr uint8 BlackBloodOfGorath  = 2;
    static constexpr uint8 VoidOfTheUnmaking   = 3;
    static constexpr uint8 Slay                = 4;
    static constexpr uint8 Death               = 5;
}

struct boss_warlord_zonozz : public BossAI
{
    boss_warlord_zonozz(Creature* creature) : BossAI(creature, DATA_WARLORD_ZONOZZ) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
        Talk(Texts::Aggro);

        events.ScheduleEvent(Events::FocusedAnger, 10s);
        events.ScheduleEvent(Events::PsychicDrain, 15s);
        events.ScheduleEvent(Events::DisruptingShadows, 20s);
        events.ScheduleEvent(Events::VoidOfTheUnmaking, 25s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        Talk(Texts::Death);
        _JustDied();
        instance->SetBossState(DATA_WARLORD_ZONOZZ, DONE);
    }

    void KilledUnit(Unit* who) override
    {
        if (who->IsPlayer())
            Talk(Texts::Slay);
    }

    void StartBlackPhase()
    {
        _blackPhase = true;
        events.CancelEvent(Events::FocusedAnger);
        events.CancelEvent(Events::PsychicDrain);
        events.CancelEvent(Events::DisruptingShadows);
        events.CancelEvent(Events::VoidOfTheUnmaking);

        me->RemoveAurasDueToSpell(Spells::FocusedAnger);
        Talk(Texts::BlackBloodOfGorath);
        DoCastSelf(Spells::BlackBloodOfGorath);

        if (IsHeroic())
            SummonTentacles();

        events.ScheduleEvent(Events::EndOfBlackPhase, 30s);
    }

    void SummonTentacles()
    {
        Position const& center = me->GetPosition();
        for (uint8 i = 0; i < 5; ++i)
            SummonAdd(Creatures::EyeOfGorath, center, 25.0f, float(i) * 72.0f);
        for (uint8 i = 0; i < 2; ++i)
            SummonAdd(Creatures::FlailOfGorath, center, 12.0f, float(i) * 180.0f);
        SummonAdd(Creatures::ClawOfGorath, center, 8.0f, 0.0f);
    }

    void SummonAdd(uint32 entry, Position const& center, float distance, float angle)
    {
        float x = center.GetPositionX() + distance * std::cos(angle);
        float y = center.GetPositionY() + distance * std::sin(angle);
        if (Creature* add = me->SummonCreature(entry, x, y, center.GetPositionZ(), center.GetOrientation(),
            TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30s))
            add->AI()->AttackStart(me->GetVictim());
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case Events::FocusedAnger:
                DoCastSelf(Spells::FocusedAnger);
                events.Repeat(10s);
                break;
            case Events::PsychicDrain:
                DoCastVictim(Spells::PsychicDrain);
                events.Repeat(20s);
                break;
            case Events::DisruptingShadows:
            {
                std::list<Player*> targets;
                me->GetPlayerListInGrid(targets, 100.0f);
                if (!targets.empty())
                    DoCast(Trinity::Containers::SelectRandomContainerElement(targets), Spells::DisruptingShadows, true);
                Talk(Texts::DisruptingShadows);
                events.Repeat(18s);
                break;
            }
            case Events::VoidOfTheUnmaking:
            {
                Talk(Texts::VoidOfTheUnmaking);
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 100.0f, true))
                    if (Creature* void_ = me->SummonCreature(Creatures::VoidOfTheUnmaking, me->GetPosition(),
                        TEMPSUMMON_MANUAL_DESPAWN, 60s))
                    {
                        float angle = me->GetAbsoluteAngle(target->GetPositionX(), target->GetPositionY());
                        void_->GetMotionMaster()->MovePoint(0, void_->GetPositionX() + std::cos(angle) * 80.0f,
                            void_->GetPositionY() + std::sin(angle) * 80.0f, void_->GetPositionZ());
                    }
                events.Repeat(45s);
                break;
            }
            case Events::EndOfBlackPhase:
                _blackPhase = false;
                events.ScheduleEvent(Events::FocusedAnger, 5s);
                events.ScheduleEvent(Events::PsychicDrain, 10s);
                events.ScheduleEvent(Events::DisruptingShadows, 15s);
                events.ScheduleEvent(Events::VoidOfTheUnmaking, 20s);
                break;
            default:
                break;
        }
    }

    bool _blackPhase = false;
};

// 55334 - Void of the Unmaking
struct npc_void_of_the_unmaking : public ScriptedAI
{
    npc_void_of_the_unmaking(Creature* creature) : ScriptedAI(creature) { }

    void IsSummonedBy(WorldObject* /*summoner*/) override
    {
        _scheduler.Schedule(1s, [this](TaskContext /*context*/)
        {
            CheckCollision();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

    void CheckCollision()
    {
        if (me->FindNearestCreatureWithOptions(100.0f, { .CreatureId = BOSS_MORCHOK, .IgnorePhases = true }))
            return;

        std::list<Player*> players;
        me->GetPlayerListInGrid(players, 4.0f);
        if (!players.empty())
        {
            me->CastSpell(me, Spells::VoidDiffusion, true);
            me->DespawnOrUnsummon(1s);
            return;
        }

        _scheduler.Schedule(300ms, [this](TaskContext /*context*/)
        {
            CheckCollision();
        });
    }

    TaskScheduler _scheduler;
};

}

void AddSC_dragon_soul_zonozz()
{
    using namespace Scripts::Kalimdor::DragonSoul::Zonozz;

    RegisterDragonSoulCreatureAI(boss_warlord_zonozz);
    RegisterDragonSoulCreatureAI(npc_void_of_the_unmaking);
}
