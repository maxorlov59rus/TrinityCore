/*
 boss_replicating_venomborne.cpp — Replicating Venomborne (270824)
 Map 2953, variant 4 "Caustic Crush" (see MIDNIGHT_CONTENT_REGISTRY.md).

 Boss AI replacing the SmartAI chain (SQL 2026_12_24_08):
   - Hydra Strike (1289224)    — DoT, stacks; damage comes from dbc effects, C++ adds nothing
   - Venom Splash (1303316)    — 3s cast, puddle; puddle comes from dbc effects
   - Serpentogenesis (1303330) — instant; summons Lesser Venomborne

 Retail behavior (Icy Veins / wow.gg):
   - Serpentogenesis summons adds that PERSIST between casts.
   - At each subsequent cast, every still-living add heals the boss
     by a % of its MAX HP. Boss never despawns its adds.
   - Venomborne is the slowest delve boss; Valeera = Healer on this event.

 NOTES:
   - Smoke check: dbc effect chain of Venom Splash may itself trigger
     Serpentogenesis (second triggered projectile). If smoke shows double
     summons, DELETE the DoCastSelf(SPELL_SERPENTOGENESIS) call in
     EVENT_SERPENTOGENESIS; keep the heal finalizer.
   - All numeric placeholders marked CLIENT-SESSION / TODO(SMOKE).
*/

#include "ScriptMgr.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "CreatureGroups.h"
#include "Map.h"
#include "ObjectAccessor.h"
#include "Timer.h"
#include <cmath>
#include <list>

enum VenomborneSpells
{
    SPELL_HYDRA_STRIKE    = 1289224,
    SPELL_VENOM_SPLASH    = 1303316,
    SPELL_SERPENTOGENESIS = 1303330
};

enum VenomborneEvents
{
    EVENT_HYDRA_STRIKE    = 1,
    EVENT_VENOM_SPLASH    = 2,
    EVENT_SERPENTOGENESIS = 3
};

// CLIENT-SESSION: confirm add entry. Candidate: 263118 "Lesser Venomborne"
// (template exists in world, 0 spawns; Serpentogenesis effect summons
// "Lesser Venomborne"). Alternative: 269710 (second Replicating Venomborne
// template — entry conflict pending client verification).
constexpr uint32 ADD_LESSER_VENOMBORNE = 263118;

// TODO(SMOKE-CALIBRATION): adds per cast not published ("a bunch"); 3 is a placeholder.
constexpr uint8 ADDS_PER_CAST = 3;

// TODO(SMOKE-CALIBRATION): heal % of MAX HP per still-living add not published; 5% placeholder.
constexpr float HEAL_PCT_PER_ADD = 0.05f;

// TODO(SMOKE-CALIBRATION): all timers below are starting points.
constexpr Seconds TIMER_HYDRA_INITIAL    { 6 };
constexpr Seconds TIMER_HYDRA_REPEAT     { 14 };
constexpr Seconds TIMER_SPLASH_INITIAL   { 10 };
constexpr Seconds TIMER_SPLASH_REPEAT    { 18 };
constexpr Seconds TIMER_SERPENTO_INITIAL { 20 };
constexpr Seconds TIMER_SERPENTO_MIN     { 35 };
constexpr Seconds TIMER_SERPENTO_MAX     { 40 };

class boss_replicating_venomborne : public CreatureScript
{
public:
    boss_replicating_venomborne() : CreatureScript("boss_replicating_venomborne") { }

    struct boss_replicating_venomborneAI : public ScriptedAI
    {
        explicit boss_replicating_venomborneAI(Creature* creature) : ScriptedAI(creature) { }

        std::list<ObjectGuid> _livingAdds;
        EventMap events;

        void Reset() override
        {
            events.Reset();
            _livingAdds.clear();
            ScheduleEvents();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.Reset();
            _livingAdds.clear();
            ScheduleEvents();
        }

        void JustSummoned(Creature* summon) override
        {
            if (summon->GetEntry() == ADD_LESSER_VENOMBORNE)
                _livingAdds.push_back(summon->GetGUID());
        }

        void SummonedCreatureDies(Creature* summon, Unit* /*killer*/) override
        {
            if (summon->GetEntry() == ADD_LESSER_VENOMBORNE)
                _livingAdds.remove(summon->GetGUID());
        }

        void SummonedCreatureDespawn(Creature* summon) override
        {
            if (summon->GetEntry() == ADD_LESSER_VENOMBORNE)
                _livingAdds.remove(summon->GetGUID());
        }

        void UpdateAI(uint32 diff) override
        {
            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING) && !me->HasUnitState(UNIT_STATE_STUNNED))
                return;

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_HYDRA_STRIKE:
                        if (Unit* victim = me->GetVictim())
                            me->CastSpell(victim, SPELL_HYDRA_STRIKE, false);
                        events.Repeat(TIMER_HYDRA_REPEAT);
                        break;
                    case EVENT_VENOM_SPLASH:
                        me->CastSpell(me, SPELL_VENOM_SPLASH, false);
                        events.Repeat(TIMER_SPLASH_REPEAT);
                        break;
                    case EVENT_SERPENTOGENESIS:
                    {
                        // Finalizer: heal % of max HP per STILL-LIVING add from previous casts.
                        // Living adds are never despawned (retail: they pile up and heal on every recast).
                        uint32 const living = static_cast<uint32>(_livingAdds.size());
                        if (living > 0)
                        {
                            uint64 const healAmount =
                                uint64(float(me->GetMaxHealth()) * HEAL_PCT_PER_ADD) * living;
                            me->ModifyHealth(int64(healAmount));
                        }
                        // Serpentogenesis heals nearby Lesser Venombornes and summons new ones.
                        me->CastSpell(me, SPELL_SERPENTOGENESIS, false);
                        events.Repeat(TIMER_SERPENTO_MIN, TIMER_SERPENTO_MAX);
                        break;
                    }
                    default:
                        break;
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        void ScheduleEvents()
        {
            events.ScheduleEvent(EVENT_HYDRA_STRIKE, TIMER_HYDRA_INITIAL);
            events.ScheduleEvent(EVENT_VENOM_SPLASH, TIMER_SPLASH_INITIAL);
            events.ScheduleEvent(EVENT_SERPENTOGENESIS, TIMER_SERPENTO_INITIAL);
        }

        void SummonAdds()
        {
            for (uint8 i = 0; i < ADDS_PER_CAST; ++i)
            {
                // TODO(CLIENT-SESSION): exact summon offsets; ring around boss, 5y placeholder.
                float const angle = float(i) * (2.0f * float(M_PI) / float(ADDS_PER_CAST))
                                    + me->GetOrientation();
                Position const pos = me->GetNearPosition(5.0f, angle);
                me->SummonCreature(ADD_LESSER_VENOMBORNE, pos, TEMPSUMMON_MANUAL_DESPAWN);
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_replicating_venomborneAI(creature);
    }
};

void AddSC_boss_replicating_venomborne()
{
    new boss_replicating_venomborne();
}
