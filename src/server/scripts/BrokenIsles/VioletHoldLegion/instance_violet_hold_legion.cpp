/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#include "BrokenLegionCommon.h"

// instance_violet_hold_legion (map 1544)

enum VLHData : uint32
{
    DATA_MINDFLAYER_KAARJ = 0,
    DATA_MILLIFICENT_MANASTORM = 1,
    DATA_FESTERFACE = 2,
    DATA_SHIVermaw = 3,
    DATA_ANUBESSET = 4,
    DATA_SAELORN = 5,
    DATA_BLOOD_PRINCESS_THALENA = 6,
    DATA_FEL_LORD_BETRUG = 7,
};

static uint32 const VLHEncounterCount = 8;

static ObjectData const VLHCreatureData[] =
{
    { 101950, DATA_MINDFLAYER_KAARJ },
    { 101976, DATA_MILLIFICENT_MANASTORM },
    { 101995, DATA_FESTERFACE },
    { 101951, DATA_SHIVermaw },
    { 102246, DATA_ANUBESSET },
    { 102387, DATA_SAELORN },
    { 102431, DATA_BLOOD_PRINCESS_THALENA },
    { 102446, DATA_FEL_LORD_BETRUG },
    { 0, 0 }
};

// 101950 - boss_mindflayer_kaahrj
struct boss_mindflayer_kaahrj : public BossAI
{
    boss_mindflayer_kaahrj(Creature* creature) : BossAI(creature, DATA_MINDFLAYER_KAARJ) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(197783);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(201146);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(201148);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 101976 - boss_millificent_manastorm
struct boss_millificent_manastorm : public BossAI
{
    boss_millificent_manastorm(Creature* creature) : BossAI(creature, DATA_MILLIFICENT_MANASTORM) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(201159);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(201240);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(201291);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 101995 - boss_festerface
struct boss_festerface : public BossAI
{
    boss_festerface(Creature* creature) : BossAI(creature, DATA_FESTERFACE) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(201598);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(201715);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(201729);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 101951 - boss_shivermaw
struct boss_shivermaw : public BossAI
{
    boss_shivermaw(Creature* creature) : BossAI(creature, 0) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(201354);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(201355);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(201379);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 102246 - boss_anubesset
struct boss_anubesset : public BossAI
{
    boss_anubesset(Creature* creature) : BossAI(creature, DATA_ANUBESSET) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(201863);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(202217);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(202341);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 102387 - boss_saelorn
struct boss_saelorn : public BossAI
{
    boss_saelorn(Creature* creature) : BossAI(creature, DATA_SAELORN) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(202414);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(202462);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(202473);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 102431 - boss_blood_princess_thalena
struct boss_blood_princess_thalena : public BossAI
{
    boss_blood_princess_thalena(Creature* creature) : BossAI(creature, DATA_BLOOD_PRINCESS_THALENA) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(202652);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(202659);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(202779);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};

// 102446 - boss_fel_lord_betrug
struct boss_fel_lord_betrug : public BossAI
{
    boss_fel_lord_betrug(Creature* creature) : BossAI(creature, DATA_FEL_LORD_BETRUG) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        events.ScheduleEvent(1, 6s);
        events.ScheduleEvent(2, 13s);
        events.ScheduleEvent(3, 20s);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case 1:
                BL_CAST_TANK(202328);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                BL_CAST_SELF(202361);
                events.ScheduleEvent(2, 12s, 17s);
                break;
            case 3:
                BL_CAST_SELF(203619);
                events.ScheduleEvent(3, 15s, 20s);
                break;
            default:
                break;
        }
    }
};


class instance_violet_hold_legion : public InstanceMapScript
{
public:
    instance_violet_hold_legion() : InstanceMapScript("instance_violet_hold_legion", 1544) { }

    struct instance_violet_hold_legion_InstanceMapScript : public InstanceScript
    {
        instance_violet_hold_legion_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("VLH");
            SetBossNumber(VLHEncounterCount);
            LoadObjectData(VLHCreatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_violet_hold_legion_InstanceMapScript(map);
    }
};

void AddSC_instance_violet_hold_legion()
{
    new instance_violet_hold_legion();
    RegisterCreatureAI(boss_mindflayer_kaahrj);
    RegisterCreatureAI(boss_millificent_manastorm);
    RegisterCreatureAI(boss_festerface);
    RegisterCreatureAI(boss_shivermaw);
    RegisterCreatureAI(boss_anubesset);
    RegisterCreatureAI(boss_saelorn);
    RegisterCreatureAI(boss_blood_princess_thalena);
    RegisterCreatureAI(boss_fel_lord_betrug);
}
