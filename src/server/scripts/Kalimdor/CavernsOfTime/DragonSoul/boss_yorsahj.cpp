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
#include "dragon_soul.h"

namespace Scripts::Kalimdor::DragonSoul::Yorsahj
{
namespace Spells
{
    static constexpr uint32 VoidBolt                = 205448;
    static constexpr uint32 FusingVapors            = 103635;
    static constexpr uint32 GlowingBloodOfShuma     = 104901;
    static constexpr uint32 SearingBlood            = 105033;
    static constexpr uint32 DeepCorruption          = 105171;
    static constexpr uint32 Berserk                  = 104849;
}

namespace Creatures
{
    static constexpr uint32 AcidicGlobule   = 55862;
    static constexpr uint32 ShadowedGlobule = 55863;
    static constexpr uint32 GlowingGlobule  = 55864;
    static constexpr uint32 CrimsonGlobule  = 55865;
    static constexpr uint32 CobaltGlobule   = 55866;
    static constexpr uint32 DarkGlobule     = 55867;
    static constexpr uint32 ManaVoid        = 56231;
    static constexpr uint32 ForgottenOne    = 56265;
}

namespace Events
{
    static constexpr uint8 VoidBolt        = 1;
    static constexpr uint8 CallBloodOfShuma = 2;
    static constexpr uint8 Berserk         = 3;
}

static constexpr uint32 GlobuleEntries[] = { Creatures::AcidicGlobule, Creatures::ShadowedGlobule,
    Creatures::GlowingGlobule, Creatures::CrimsonGlobule, Creatures::CobaltGlobule, Creatures::DarkGlobule };

// 55312 - Yor'sahj the Unsleeping
struct boss_yorsahj : public BossAI
{
    boss_yorsahj(Creature* creature) : BossAI(creature, DATA_YORSAHJ_THE_UNSLEEPING) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);

        events.ScheduleEvent(Events::VoidBolt, 3s);
        events.ScheduleEvent(Events::CallBloodOfShuma, 12s);
        events.ScheduleEvent(Events::Berserk, 10min);
    }

    void JustDied(Unit* /*killer*/) override
    {
        instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        _JustDied();
        instance->SetBossState(DATA_YORSAHJ_THE_UNSLEEPING, DONE);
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
                case Events::VoidBolt:
                    DoCastVictim(Spells::VoidBolt, false);
                    events.Repeat(6s);
                    break;
                case Events::CallBloodOfShuma:
                    CallGlobules();
                    events.Repeat(40s);
                    break;
                case Events::Berserk:
                    DoCastSelf(Spells::Berserk);
                    break;
                default:
                    break;
            }

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;
        }

        me->DoMeleeAttackIfReady();
    }

    void CallGlobules()
    {
        uint8 count = IsHeroic() ? 4 : 3;
        std::array<uint32, 6> pool = { Creatures::AcidicGlobule, Creatures::ShadowedGlobule, Creatures::GlowingGlobule,
            Creatures::CrimsonGlobule, Creatures::CobaltGlobule, Creatures::DarkGlobule };

        for (uint8 i = 0; i < count; ++i)
        {
            uint32 index = urand(0, 5);
            while (!pool[index])
                index = urand(0, 5);

            uint32 entry = pool[index];
            pool[index] = 0;

            float angle = float(i) * (2.0f * float(M_PI) / float(count));
            float x = me->GetPositionX() + 20.0f * std::cos(angle);
            float y = me->GetPositionY() + 20.0f * std::sin(angle);

            if (Creature* globule = me->SummonCreature(entry, x, y, me->GetPositionZ(), 0.0f, TEMPSUMMON_MANUAL_DESPAWN))
                globule->GetMotionMaster()->MovePoint(0, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        }
    }
};

// 55862-55867 - blood globules
struct npc_yorsahj_globule : public ScriptedAI
{
    npc_yorsahj_globule(Creature* creature) : ScriptedAI(creature) { }

    void MovementInform(uint32 type, uint32 /*id*/) override
    {
        if (type != POINT_MOTION_TYPE)
            return;

        if (Creature* boss = me->FindNearestCreature(BOSS_YORSAHJ, 30.0f))
        {
            switch (me->GetEntry())
            {
                case Creatures::GlowingGlobule:
                    boss->CastSpell(boss, Spells::GlowingBloodOfShuma, true);
                    break;
                case Creatures::CrimsonGlobule:
                    boss->CastSpell(boss, Spells::SearingBlood, true);
                    break;
                case Creatures::ShadowedGlobule:
                    boss->CastSpell(boss, Spells::DeepCorruption, true);
                    break;
                case Creatures::CobaltGlobule:
                    me->SummonCreature(Creatures::ManaVoid, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ(),
                        0.0f, TEMPSUMMON_TIMED_DESPAWN, 30s);
                    break;
                case Creatures::DarkGlobule:
                    for (uint8 i = 0; i < 3; ++i)
                    {
                        float angle = float(i) * (2.0f * float(M_PI) / 3.0f);
                        me->SummonCreature(Creatures::ForgottenOne, me->GetPositionX() + 5.0f * std::cos(angle),
                            me->GetPositionY() + 5.0f * std::sin(angle), me->GetPositionZ(), 0.0f,
                            TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 60s);
                    }
                    break;
                default:
                    break;
            }
        }

        me->DespawnOrUnsummon(1s);
    }
};

}

void AddSC_boss_yorsahj()
{
    using namespace Scripts::Kalimdor::DragonSoul::Yorsahj;

    RegisterDragonSoulCreatureAI(boss_yorsahj);
    RegisterDragonSoulCreatureAI(npc_yorsahj_globule);
}
