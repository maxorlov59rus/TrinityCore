/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "DFRemainingCommon.h"

// Vault of the Incarnates

enum VTIData : uint32
{
    DATA_ERANOG = 0,
    DATA_TERROS = 1,
    DATA_PRIMAL_COUNCIL = 2,
    DATA_SENNARTH = 3,
    DATA_KUROG_GRIMTOTEM = 4,
    DATA_DATHEA_ASCENDED = 5,
    DATA_BROODKEEPER_DIURNA = 6,
    DATA_RASZAGETH = 7,
};

enum VTICreatures : uint32
{
    BOSS_ERANOG = 184972,
    BOSS_TERROS = 190496,
    BOSS_PRIMAL_COUNCIL = 184982,
    BOSS_SENNARTH = 187967,
    BOSS_KUROG_GRIMTOTEM = 184986,
    BOSS_DATHEA_ASCENDED = 189813,
    BOSS_BROODKEEPER_DIURNA = 190245,
    BOSS_RASZAGETH = 182492,
};

enum VTISpells : uint32
{
    SPELL_FLAMERIFT = 390715,
    SPELL_BURNING_GROUND = 377542,
    SPELL_ROCK_BLAST = 380485,
    SPELL_INFUSED_FALLOUT = 391306,
    SPELL_METEOR_AXE = 374039,
    SPELL_STORMSURGE = 386694,
    SPELL_CHILLING_BLAST = 371976,
    SPELL_CAUSTIC_ERUPTION = 372045,
    SPELL_ANVIL_STRIKE = 401306,
    SPELL_CONDUCTIVE_MARK = 371624,
    SPELL_ICY_SHROUD = 388716,
    SPELL_BLAZING_SOUL = 422067,
    SPELL_LIGHTNING_BREATH = 15797,
};

static uint32 const VTIEncounterCount = 8;

ObjectData const vault_of_the_incarnates_creatureData[] =
{
    { BOSS_ERANOG, DATA_ERANOG },
    { BOSS_TERROS, DATA_TERROS },
    { BOSS_PRIMAL_COUNCIL, DATA_PRIMAL_COUNCIL },
    { BOSS_SENNARTH, DATA_SENNARTH },
    { BOSS_KUROG_GRIMTOTEM, DATA_KUROG_GRIMTOTEM },
    { BOSS_DATHEA_ASCENDED, DATA_DATHEA_ASCENDED },
    { BOSS_BROODKEEPER_DIURNA, DATA_BROODKEEPER_DIURNA },
    { BOSS_RASZAGETH, DATA_RASZAGETH },
    { 0, 0 }
};

// 184972 - Eranog
struct boss_eranog : public BossAI
{
    boss_eranog(Creature* creature) : BossAI(creature, DATA_ERANOG) { }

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

// 190496 - Terros
struct boss_terros : public BossAI
{
    boss_terros(Creature* creature) : BossAI(creature, DATA_TERROS) { }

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
                DF_CAST_TANK(SPELL_ROCK_BLAST);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_INFUSED_FALLOUT);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 184982 - Primal Council
struct boss_primal_council : public BossAI
{
    boss_primal_council(Creature* creature) : BossAI(creature, DATA_PRIMAL_COUNCIL) { }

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
                DF_CAST_TANK(SPELL_METEOR_AXE);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_STORMSURGE);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 187967 - Sennarth, the Cold Breath
struct boss_sennarth : public BossAI
{
    boss_sennarth(Creature* creature) : BossAI(creature, DATA_SENNARTH) { }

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
                DF_CAST_TANK(SPELL_CHILLING_BLAST);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_CAUSTIC_ERUPTION);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 184986 - Kurog Grimtotem
struct boss_kurog_grimtotem : public BossAI
{
    boss_kurog_grimtotem(Creature* creature) : BossAI(creature, DATA_KUROG_GRIMTOTEM) { }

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
                DF_CAST_TANK(SPELL_ANVIL_STRIKE);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_FLAMERIFT);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 189813 - Dathea, Ascended
struct boss_dathea_ascended : public BossAI
{
    boss_dathea_ascended(Creature* creature) : BossAI(creature, DATA_DATHEA_ASCENDED) { }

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
                DF_CAST_TANK(SPELL_CONDUCTIVE_MARK);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_STORMSURGE);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

// 190245 - Broodkeeper Diurna
struct boss_broodkeeper_diurna : public BossAI
{
    boss_broodkeeper_diurna(Creature* creature) : BossAI(creature, DATA_BROODKEEPER_DIURNA) { }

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
                DF_CAST_TANK(SPELL_ICY_SHROUD);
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

// 182492 - Raszageth
struct boss_raszageth : public BossAI
{
    boss_raszageth(Creature* creature) : BossAI(creature, DATA_RASZAGETH) { }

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
                DF_CAST_TANK(SPELL_STORMSURGE);
                events.ScheduleEvent(1, 9s, 14s);
                break;
            case 2:
                DF_CAST_SELF(SPELL_LIGHTNING_BREATH);
                events.ScheduleEvent(2, 12s, 18s);
                break;
            default:
                break;
        }
    }
};

class instance_vault_of_the_incarnates : public InstanceMapScript
{
public:
    instance_vault_of_the_incarnates() : InstanceMapScript("instance_vault_of_the_incarnates", 2522) { }

    struct instance_vault_of_the_incarnates_InstanceMapScript : public InstanceScript
    {
        instance_vault_of_the_incarnates_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("VTI");
            SetBossNumber(VTIEncounterCount);
            LoadObjectData(vault_of_the_incarnates_creatureData, {});
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_vault_of_the_incarnates_InstanceMapScript(map);
    }
};

void AddSC_instance_vault_of_the_incarnates()
{
    new instance_vault_of_the_incarnates();
    RegisterCreatureAI(boss_eranog);
    RegisterCreatureAI(boss_terros);
    RegisterCreatureAI(boss_primal_council);
    RegisterCreatureAI(boss_sennarth);
    RegisterCreatureAI(boss_kurog_grimtotem);
    RegisterCreatureAI(boss_dathea_ascended);
    RegisterCreatureAI(boss_broodkeeper_diurna);
    RegisterCreatureAI(boss_raszageth);
}
