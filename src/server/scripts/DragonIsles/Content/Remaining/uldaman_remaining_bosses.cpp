/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "DFRemainingCommon.h"
#include "uldaman_legacy_of_tyr.h"

enum UldamanRemainingSpells : uint32
{
    // Bromach
    SPELL_BROMACH_CALL_OF_THE_DEEP = 369605,
    SPELL_BROMACH_THUNDERING_SLAM  = 369703,
    SPELL_BROMACH_QUAKING_TOTEM    = 369615,
    SPELL_BROMACH_BLOODLUST        = 369754,
    SPELL_BROMACH_SHOCKING_QUAKE   = 369610,
    SPELL_BROMACH_TREMOR           = 369660,

    // Emberon
    SPELL_EMBERON_SEARING_CLAP      = 369061,
    SPELL_EMBERON_UNSTABLE_EMBERS   = 369110,
    SPELL_EMBERON_ACTIVATE_KEEPERS  = 369033,
    SPELL_EMBERON_SACRED_BARRIER    = 369031,
    SPELL_EMBERON_HEAT_ENGINE       = 369026,
    SPELL_EMBERON_FIRE_WAVE         = 369025,

    // Chrono-Lord Deios
    SPELL_DEIOS_ETERNITY_ORB        = 376319,
    SPELL_DEIOS_TEMPORAL_VORTEX     = 424144,
    SPELL_DEIOS_SAND_BREATH         = 375727,
    SPELL_DEIOS_WING_BUFFET         = 376049,
    SPELL_DEIOS_TIME_SINK           = 377405,
    SPELL_DEIOS_REWIND_TIMEFLOW     = 376209
};

enum UldamanRemainingCreatures : uint32
{
    NPC_QUAKING_TOTEM = 186696
};

enum UldamanRemainingEvents : uint32
{
    EVENT_NONE = 0,

    EVENT_BROMACH_CALL_OF_THE_DEEP = 1,
    EVENT_BROMACH_THUNDERING_SLAM,
    EVENT_BROMACH_QUAKING_TOTEM,
    EVENT_BROMACH_BLOODLUST,

    EVENT_EMBERON_SEARING_CLAP = 10,
    EVENT_EMBERON_UNSTABLE_EMBERS,
    EVENT_EMBERON_ENTER_INTERMISSION,
    EVENT_EMBERON_FIRE_WAVE,
    EVENT_EMBERON_END_INTERMISSION,

    EVENT_DEIOS_ETERNITY_ORB = 20,
    EVENT_DEIOS_TEMPORAL_VORTEX,
    EVENT_DEIOS_SAND_BREATH,
    EVENT_DEIOS_WING_BUFFET,
    EVENT_DEIOS_TIME_SINK,
    EVENT_DEIOS_REWIND,
    EVENT_DEIOS_END_REWIND
};

// 186696 - Quaking Totem
struct npc_quaking_totem : public ScriptedAI
{
    explicit npc_quaking_totem(Creature* creature) : ScriptedAI(creature) { }

    void JustAppeared() override
    {
        _events.ScheduleEvent(1, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        _events.Update(diff);

        while (uint32 eventId = _events.ExecuteEvent())
        {
            if (eventId == 1)
            {
                DoCastSelf(SPELL_BROMACH_SHOCKING_QUAKE);
                _events.ScheduleEvent(1, 3s);
            }
        }
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->CastSpell(me, SPELL_BROMACH_TREMOR, true);
    }

private:
    EventMap _events;
};

// 184018 - Bromach
struct boss_bromach : public BossAI
{
    boss_bromach(Creature* creature) : BossAI(creature, DATA_BROMACH) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_BROMACH_CALL_OF_THE_DEEP, 6s);
        events.ScheduleEvent(EVENT_BROMACH_THUNDERING_SLAM, 12s);
        events.ScheduleEvent(EVENT_BROMACH_QUAKING_TOTEM, 22s);
        events.ScheduleEvent(EVENT_BROMACH_BLOODLUST, 45s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_BROMACH_CALL_OF_THE_DEEP:
                DoCastSelf(SPELL_BROMACH_CALL_OF_THE_DEEP);
                events.ScheduleEvent(EVENT_BROMACH_CALL_OF_THE_DEEP, 28s, 34s);
                break;
            case EVENT_BROMACH_THUNDERING_SLAM:
                DoCastSelf(SPELL_BROMACH_THUNDERING_SLAM);
                events.ScheduleEvent(EVENT_BROMACH_THUNDERING_SLAM, 15s, 20s);
                break;
            case EVENT_BROMACH_QUAKING_TOTEM:
                if (!me->FindNearestCreature(NPC_QUAKING_TOTEM, 100.0f))
                    DoCastSelf(SPELL_BROMACH_QUAKING_TOTEM);
                events.ScheduleEvent(EVENT_BROMACH_QUAKING_TOTEM, 35s);
                break;
            case EVENT_BROMACH_BLOODLUST:
                DoCastSelf(SPELL_BROMACH_BLOODLUST);
                events.ScheduleEvent(EVENT_BROMACH_BLOODLUST, 50s, 60s);
                break;
            default:
                break;
        }
    }
};

// 184422 - Emberon
struct boss_emberon : public BossAI
{
    boss_emberon(Creature* creature) : BossAI(creature, DATA_EMBERON), _intermission(false) { }

    void Reset() override
    {
        BossAI::Reset();
        _intermission = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(EVENT_EMBERON_SEARING_CLAP, 7s);
        events.ScheduleEvent(EVENT_EMBERON_UNSTABLE_EMBERS, 12s);
        events.ScheduleEvent(EVENT_EMBERON_ENTER_INTERMISSION, 35s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_EMBERON_SEARING_CLAP:
                if (!_intermission)
                {
                    DoCastSelf(SPELL_EMBERON_SEARING_CLAP);
                    events.ScheduleEvent(EVENT_EMBERON_SEARING_CLAP, 14s, 18s);
                }
                break;
            case EVENT_EMBERON_UNSTABLE_EMBERS:
                if (!_intermission)
                {
                    DoCastSelf(SPELL_EMBERON_UNSTABLE_EMBERS);
                    events.ScheduleEvent(EVENT_EMBERON_UNSTABLE_EMBERS, 18s, 24s);
                }
                break;
            case EVENT_EMBERON_ENTER_INTERMISSION:
                _intermission = true;
                DoCastSelf(SPELL_EMBERON_SACRED_BARRIER);
                DoCastSelf(SPELL_EMBERON_ACTIVATE_KEEPERS);
                DoCastSelf(SPELL_EMBERON_HEAT_ENGINE);
                events.ScheduleEvent(EVENT_EMBERON_FIRE_WAVE, 3s);
                events.ScheduleEvent(EVENT_EMBERON_END_INTERMISSION, 30s);
                break;
            case EVENT_EMBERON_FIRE_WAVE:
                if (_intermission)
                {
                    DoCastSelf(SPELL_EMBERON_FIRE_WAVE);
                    events.ScheduleEvent(EVENT_EMBERON_FIRE_WAVE, 3s);
                }
                break;
            case EVENT_EMBERON_END_INTERMISSION:
                _intermission = false;
                me->RemoveAurasDueToSpell(SPELL_EMBERON_SACRED_BARRIER);
                me->RemoveAurasDueToSpell(SPELL_EMBERON_HEAT_ENGINE);
                events.ScheduleEvent(EVENT_EMBERON_SEARING_CLAP, 5s);
                events.ScheduleEvent(EVENT_EMBERON_UNSTABLE_EMBERS, 10s);
                events.ScheduleEvent(EVENT_EMBERON_ENTER_INTERMISSION, 35s);
                break;
            default:
                break;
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
            ExecuteEvent(eventId);

        if (!_intermission)
            me->DoMeleeAttackIfReady();
    }

private:
    bool _intermission;
};

// 184125 - Chrono-Lord Deios
struct boss_chrono_lord_deios : public BossAI
{
    boss_chrono_lord_deios(Creature* creature) : BossAI(creature, DATA_CHRONO_LORD_DEIOS), _rewinding(false) { }

    void Reset() override
    {
        BossAI::Reset();
        _rewinding = false;
    }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        ScheduleNormalEvents();
    }

    void ScheduleNormalEvents()
    {
        events.ScheduleEvent(EVENT_DEIOS_ETERNITY_ORB, 6s);
        events.ScheduleEvent(EVENT_DEIOS_TEMPORAL_VORTEX, 8s);
        events.ScheduleEvent(EVENT_DEIOS_SAND_BREATH, 12s);
        events.ScheduleEvent(EVENT_DEIOS_WING_BUFFET, 18s);
        events.ScheduleEvent(EVENT_DEIOS_TIME_SINK, 10s);
        events.ScheduleEvent(EVENT_DEIOS_REWIND, 35s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DEIOS_ETERNITY_ORB:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random))
                    DoCast(target, SPELL_DEIOS_ETERNITY_ORB);
                events.ScheduleEvent(EVENT_DEIOS_ETERNITY_ORB, 8s, 12s);
                break;
            case EVENT_DEIOS_TEMPORAL_VORTEX:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random))
                    DoCast(target, SPELL_DEIOS_TEMPORAL_VORTEX);
                events.ScheduleEvent(EVENT_DEIOS_TEMPORAL_VORTEX, 18s, 24s);
                break;
            case EVENT_DEIOS_SAND_BREATH:
                DoCastSelf(SPELL_DEIOS_SAND_BREATH);
                events.ScheduleEvent(EVENT_DEIOS_SAND_BREATH, 14s, 18s);
                break;
            case EVENT_DEIOS_WING_BUFFET:
                DoCastSelf(SPELL_DEIOS_WING_BUFFET);
                events.ScheduleEvent(EVENT_DEIOS_WING_BUFFET, 22s, 28s);
                break;
            case EVENT_DEIOS_TIME_SINK:
                if (Unit* target = SelectTarget(SelectTargetMethod::Random))
                    DoCast(target, SPELL_DEIOS_TIME_SINK);
                events.ScheduleEvent(EVENT_DEIOS_TIME_SINK, 15s, 20s);
                break;
            case EVENT_DEIOS_REWIND:
                _rewinding = true;
                events.Reset();
                DoCastSelf(SPELL_DEIOS_REWIND_TIMEFLOW);
                events.ScheduleEvent(EVENT_DEIOS_END_REWIND, 12s);
                break;
            case EVENT_DEIOS_END_REWIND:
                _rewinding = false;
                me->RemoveAurasDueToSpell(SPELL_DEIOS_REWIND_TIMEFLOW);
                ScheduleNormalEvents();
                break;
            default:
                break;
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
            ExecuteEvent(eventId);

        if (!_rewinding)
            me->DoMeleeAttackIfReady();
    }

private:
    bool _rewinding;
};


enum LostDwarvesSpells : uint32
{
    SPELL_LOST_DWARVES_IRON_SPEAR      = 376634,
    SPELL_LOST_DWARVES_FRIGHTFUL_ROAR  = 386063,
    SPELL_LOST_DWARVES_TECTONIC_STOMP  = 385916
};

// 184580 Olaf, 184581 Baelog, 184582 Eric "The Swift" - The Lost Dwarves
struct boss_the_lost_dwarves : public BossAI
{
    boss_the_lost_dwarves(Creature* creature) : BossAI(creature, DATA_THE_LOST_DWARVES) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                if (Unit* victim = me->GetVictim())
                    DoCast(victim, SPELL_LOST_DWARVES_IRON_SPEAR);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DoCastSelf(me->GetEntry() == BOSS_BAELOG ? SPELL_LOST_DWARVES_TECTONIC_STOMP : SPELL_LOST_DWARVES_FRIGHTFUL_ROAR);
                events.ScheduleEvent(2, 15s, 21s);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        bool otherAlive = false;
        if (me->GetEntry() != BOSS_OLAF && me->FindNearestCreature(BOSS_OLAF, 500.0f, true))
            otherAlive = true;
        if (me->GetEntry() != BOSS_BAELOG && me->FindNearestCreature(BOSS_BAELOG, 500.0f, true))
            otherAlive = true;
        if (me->GetEntry() != BOSS_ERIK_THE_SWIFT && me->FindNearestCreature(BOSS_ERIK_THE_SWIFT, 500.0f, true))
            otherAlive = true;

        if (!otherAlive)
            BossAI::JustDied(killer);
    }
};

void AddSC_uldaman_remaining_bosses()
{
    RegisterUldamanLegacyOfTyrCreatureAI(boss_bromach);
    RegisterUldamanLegacyOfTyrCreatureAI(boss_emberon);
    RegisterUldamanLegacyOfTyrCreatureAI(boss_chrono_lord_deios);
    RegisterUldamanLegacyOfTyrCreatureAI(boss_the_lost_dwarves);
    RegisterCreatureAI(npc_quaking_totem);
}
