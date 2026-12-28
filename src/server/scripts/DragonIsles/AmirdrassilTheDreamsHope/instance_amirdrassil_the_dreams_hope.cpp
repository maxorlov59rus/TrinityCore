/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "DFRemainingCommon.h"

// Amirdrassil, the Dream's Hope

enum AMIData : uint32
{
    DATA_GNARLROOT = 0,
    DATA_IGIRA_THE_CRUEL = 1,
    DATA_VOLCOROSS = 2,
    DATA_LARODAR = 3,
    DATA_NYMUE = 4,
    DATA_SMOLDERON = 5,
    DATA_TINDRAL_SAGESWIFT = 6,
    DATA_FYRAKK = 7,
    DATA_COUNCIL_OF_DREAMS = 8,
};

enum AMICreatures : uint32
{
    BOSS_GNARLROOT = 210756,
    BOSS_IGIRA_THE_CRUEL = 200926,
    BOSS_VOLCOROSS = 208478,
    BOSS_LARODAR = 205136,
    BOSS_NYMUE = 206172,
    BOSS_SMOLDERON = 200927,
    BOSS_TINDRAL_SAGESWIFT = 209090,
    BOSS_FYRAKK = 200846,
    BOSS_URCTOS = 208363,
    BOSS_AERWYNN = 208365,
    BOSS_PIP = 208367,
};

enum AMISpells : uint32
{
    SPELL_TECTONIC_STOMP = 385916,
    SPELL_BLAZING_SOUL = 422067,
    SPELL_BLAZING_SPEAR = 401119,
    SPELL_BURNING_EMBER = 374855,
    SPELL_COILING_FLAMES = 421207,
    SPELL_LAVA_BREATH = 280423,
    SPELL_ARCANE_FISSURE = 388537,
    SPELL_FLAMERIFT = 390715,
    SPELL_BURNING_GROUND = 377542,
    SPELL_BLAZING_SEED = 423598,
    SPELL_DARKFLAME_STORM = 412288,
    SPELL_COUNCIL_ARCANE_FISSURE = 388537,
    SPELL_COUNCIL_TECTONIC_STOMP = 385916,
    SPELL_COUNCIL_FRIGHTFUL_ROAR = 386063,
    SPELL_COUNCIL_BLAZING_SPEAR = 401119
};

static uint32 const AMIEncounterCount = 9;

ObjectData const amirdrassil_the_dreams_hope_creatureData[] =
{
    { BOSS_GNARLROOT, DATA_GNARLROOT },
    { BOSS_IGIRA_THE_CRUEL, DATA_IGIRA_THE_CRUEL },
    { BOSS_VOLCOROSS, DATA_VOLCOROSS },
    { BOSS_LARODAR, DATA_LARODAR },
    { BOSS_NYMUE, DATA_NYMUE },
    { BOSS_SMOLDERON, DATA_SMOLDERON },
    { BOSS_TINDRAL_SAGESWIFT, DATA_TINDRAL_SAGESWIFT },
    { BOSS_FYRAKK, DATA_FYRAKK },
    { 0, 0 }
};

// 210756 - Gnarlroot
struct boss_gnarlroot : public BossAI
{
    boss_gnarlroot(Creature* creature) : BossAI(creature, DATA_GNARLROOT) { }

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
                DF_CAST_TANK(SPELL_TECTONIC_STOMP);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BLAZING_SOUL);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 200926 - Igira the Cruel
struct boss_igira_the_cruel : public BossAI
{
    boss_igira_the_cruel(Creature* creature) : BossAI(creature, DATA_IGIRA_THE_CRUEL) { }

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
                DF_CAST_TANK(SPELL_BLAZING_SPEAR);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BURNING_EMBER);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 208478 - Volcoross
struct boss_volcoross : public BossAI
{
    boss_volcoross(Creature* creature) : BossAI(creature, DATA_VOLCOROSS) { }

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
                DF_CAST_TANK(SPELL_COILING_FLAMES);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_LAVA_BREATH);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 205136 - Larodar, Keeper of the Flame
struct boss_larodar : public BossAI
{
    boss_larodar(Creature* creature) : BossAI(creature, DATA_LARODAR) { }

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
                DF_CAST_TANK(SPELL_BLAZING_SPEAR);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BLAZING_SOUL);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 206172 - Nymue
struct boss_nymue : public BossAI
{
    boss_nymue(Creature* creature) : BossAI(creature, DATA_NYMUE) { }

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
                DF_CAST_TANK(SPELL_ARCANE_FISSURE);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_TECTONIC_STOMP);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 200927 - Smolderon
struct boss_smolderon : public BossAI
{
    boss_smolderon(Creature* creature) : BossAI(creature, DATA_SMOLDERON) { }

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
                DF_CAST_TANK(SPELL_FLAMERIFT);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BURNING_GROUND);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 209090 - Tindral Sageswift
struct boss_tindral_sageswift : public BossAI
{
    boss_tindral_sageswift(Creature* creature) : BossAI(creature, DATA_TINDRAL_SAGESWIFT) { }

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
                DF_CAST_TANK(SPELL_BLAZING_SEED);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BLAZING_SOUL);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 200846 - Fyrakk
struct boss_fyrakk : public BossAI
{
    boss_fyrakk(Creature* creature) : BossAI(creature, DATA_FYRAKK) { }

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
                DF_CAST_TANK(SPELL_DARKFLAME_STORM);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_BLAZING_SOUL);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            case 3:
                DF_CAST_SELF(SPELL_LAVA_BREATH);
                events.ScheduleEvent(3, 15s, 22s);
                break;
            default:
                break;
        }
    }
};


// 208363 Urctos, 208365 Aerwynn, 208367 Pip - Council of Dreams
struct boss_council_of_dreams : public BossAI
{
    boss_council_of_dreams(Creature* creature) : BossAI(creature, DATA_COUNCIL_OF_DREAMS) { }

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
                if (me->GetEntry() == BOSS_URCTOS)
                    DF_CAST_TANK(SPELL_COUNCIL_TECTONIC_STOMP);
                else if (me->GetEntry() == BOSS_AERWYNN)
                    DF_CAST_TANK(SPELL_COUNCIL_ARCANE_FISSURE);
                else
                    DF_CAST_TANK(SPELL_COUNCIL_BLAZING_SPEAR);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_COUNCIL_FRIGHTFUL_ROAR);
                events.ScheduleEvent(2, 15s, 21s);
                break;
            default:
                break;
        }
    }

    void JustDied(Unit* killer) override
    {
        bool otherAlive = false;
        if (me->GetEntry() != BOSS_URCTOS && me->FindNearestCreature(BOSS_URCTOS, 500.0f, true))
            otherAlive = true;
        if (me->GetEntry() != BOSS_AERWYNN && me->FindNearestCreature(BOSS_AERWYNN, 500.0f, true))
            otherAlive = true;
        if (me->GetEntry() != BOSS_PIP && me->FindNearestCreature(BOSS_PIP, 500.0f, true))
            otherAlive = true;
        if (!otherAlive)
            BossAI::JustDied(killer);
    }
};

class instance_amirdrassil_the_dreams_hope : public InstanceMapScript
{
public:
    instance_amirdrassil_the_dreams_hope() : InstanceMapScript("instance_amirdrassil_the_dreams_hope", 2549) { }

    struct instance_amirdrassil_the_dreams_hope_InstanceMapScript : public InstanceScript
    {
        instance_amirdrassil_the_dreams_hope_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("AMI");
            SetBossNumber(AMIEncounterCount);
            LoadObjectData(amirdrassil_the_dreams_hope_creatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_amirdrassil_the_dreams_hope_InstanceMapScript(map);
    }
};

void AddSC_instance_amirdrassil_the_dreams_hope()
{
    new instance_amirdrassil_the_dreams_hope();
    RegisterCreatureAI(boss_gnarlroot);
    RegisterCreatureAI(boss_igira_the_cruel);
    RegisterCreatureAI(boss_volcoross);
    RegisterCreatureAI(boss_larodar);
    RegisterCreatureAI(boss_nymue);
    RegisterCreatureAI(boss_smolderon);
    RegisterCreatureAI(boss_tindral_sageswift);
    RegisterCreatureAI(boss_fyrakk);
    RegisterCreatureAI(boss_council_of_dreams);
}
