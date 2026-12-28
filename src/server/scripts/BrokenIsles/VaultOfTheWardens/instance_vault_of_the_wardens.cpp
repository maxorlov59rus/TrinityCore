/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#include "BrokenLegionCommon.h"
#include "GameObjectAI.h"
#include "Player.h"
#include "Random.h"

// instance_vault_of_the_wardens (map 1493)

enum VOWData : uint32
{
    DATA_TIRATHON_SALTHERIL = 0,
    DATA_ASH_GOLM = 1,
    DATA_GLAZER = 2,
    DATA_CORDANA = 3,
    DATA_INQUISITOR_TORMENTORUM = 4,
};

static uint32 const VOWEncounterCount = 5;

static ObjectData const VOWCreatureData[] =
{
    { 95885, DATA_TIRATHON_SALTHERIL },
    { 95886, DATA_ASH_GOLM },
    { 95887, DATA_GLAZER },
    { 95888, DATA_CORDANA },
    { 96015, DATA_INQUISITOR_TORMENTORUM },
    { 0, 0 }
};

static void SummonVaultAdd(Creature* summoner, uint32 entry, float dx, float dy)
{
    if (!summoner)
        return;
    if (Creature* add = summoner->SummonCreature(entry, summoner->GetPositionX() + dx, summoner->GetPositionY() + dy,
        summoner->GetPositionZ(), summoner->GetOrientation(), TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30s))
    {
        if (Unit* victim = summoner->GetVictim())
            add->AI()->AttackStart(victim);
    }
}

// 95885 - Tirathon Saltheril
struct boss_tirathon_saltheril : public BossAI
{
    boss_tirathon_saltheril(Creature* creature) : BossAI(creature, DATA_TIRATHON_SALTHERIL), _phase(1), _havocForm(true) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _phase = 1;
        events.Reset();
        events.ScheduleEvent(EVENT_DARKSTRIKES, 8s);
        events.ScheduleEvent(EVENT_FEL_MORTAR, 12s);
        events.ScheduleEvent(EVENT_SWOOP, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat() && _phase == 1 && me->GetHealthPct() <= 50.0f)
            EnterMetamorphosis();

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_DARKSTRIKES:
                BL_CAST_TANK(SPELL_DARKSTRIKES);
                events.ScheduleEvent(EVENT_DARKSTRIKES, _phase == 1 ? 12s : 10s);
                break;
            case EVENT_FEL_MORTAR:
                if (_phase == 1 || !_havocForm)
                    BL_CAST_SELF(SPELL_FEL_MORTAR);
                events.ScheduleEvent(EVENT_FEL_MORTAR, _phase == 1 ? 12s : 8s);
                break;
            case EVENT_IMMOLATION_AURA:
                BL_CAST_SELF(SPELL_IMMOLATION_AURA);
                events.ScheduleEvent(EVENT_IMMOLATION_AURA, 5s);
                break;
            case EVENT_IMMOLATION:
                BL_CAST_SELF(SPELL_IMMOLATION);
                events.ScheduleEvent(EVENT_IMMOLATION, 15s);
                break;
            case EVENT_SWOOP:
                BL_CAST_SELF(SPELL_SWOOP);
                events.ScheduleEvent(EVENT_FURIOUS_BLAST, 2s);
                break;
            case EVENT_FURIOUS_BLAST:
                BL_CAST_SELF(SPELL_FURIOUS_BLAST);
                BL_CAST_SELF(SPELL_FURIOUS_FLAMES);
                if (_phase == 1 || _havocForm)
                    events.ScheduleEvent(EVENT_SWOOP, _phase == 1 ? 14s : 12s);
                break;
            case EVENT_HATRED:
                BL_CAST_SELF(SPELL_HATRED);
                events.ScheduleEvent(EVENT_HATRED, 12s);
                break;
            case EVENT_THROW_GLAIVE:
                BL_CAST_SELF(SPELL_THROW_GLAIVE);
                BL_CAST_SELF(SPELL_FEL_CHAIN);
                events.ScheduleEvent(EVENT_THROW_GLAIVE, 15s);
                break;
            default:
                break;
        }
    }

private:
    void EnterMetamorphosis()
    {
        _phase = 2;
        _havocForm = urand(0, 1) == 1;
        events.Reset();
        DoCastSelf(SPELL_METAMORPHOSIS);

        if (_havocForm)
        {
            // Havoc: +25% damage, retains Darkstrikes, gains Immolation Aura.
            events.ScheduleEvent(EVENT_DARKSTRIKES, 6s);
            events.ScheduleEvent(EVENT_IMMOLATION_AURA, 2s);
            events.ScheduleEvent(EVENT_HATRED, 4s);
            events.ScheduleEvent(EVENT_SWOOP, 10s);
        }
        else
        {
            // Vengeance: +25% damage reduction, retains Fel Mortar and Darkstrikes.
            events.ScheduleEvent(EVENT_DARKSTRIKES, 8s);
            events.ScheduleEvent(EVENT_FEL_MORTAR, 3s);
            events.ScheduleEvent(EVENT_IMMOLATION, 10s);
            events.ScheduleEvent(EVENT_THROW_GLAIVE, 1s);
        }
    }

    enum Events : uint32
    {
        EVENT_DARKSTRIKES = 1,
        EVENT_FEL_MORTAR,
        EVENT_IMMOLATION_AURA,
        EVENT_IMMOLATION,
        EVENT_SWOOP,
        EVENT_FURIOUS_BLAST,
        EVENT_HATRED,
        EVENT_THROW_GLAIVE,
    };

    enum Spells : uint32
    {
        SPELL_DARKSTRIKES = 191941,
        SPELL_IMMOLATION_AURA = 192502,
        SPELL_IMMOLATION = 192503,
        SPELL_METAMORPHOSIS = 192504,
        SPELL_FEL_MORTAR = 202913,
        SPELL_SWOOP = 191767,
        SPELL_FURIOUS_BLAST = 191823,
        SPELL_FURIOUS_FLAMES = 202919,
        SPELL_HATRED = 190836,
        SPELL_FEL_CHAIN = 214625,
        SPELL_THROW_GLAIVE = 192014,
    };

    uint8 _phase;
    bool _havocForm;
};

// 95886 - Ash'golm
struct boss_ashgolm : public BossAI
{
    boss_ashgolm(Creature* creature) : BossAI(creature, DATA_ASH_GOLM), _phase(1) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _phase = 1;
        ScheduleAbilities(false);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat() && _phase == 1 && me->GetHealthPct() <= 50.0f)
        {
            _phase = 2;
            ScheduleAbilities(true);
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SEARING_MOUNTAIN:
                BL_CAST_TANK(SPELL_SEARING_MOUNTAIN);
                events.ScheduleEvent(EVENT_SEARING_MOUNTAIN, _phase == 1 ? 10s : 7s);
                break;
            case EVENT_VOLCANIC_ERUPTION:
                BL_CAST_SELF(SPELL_VOLCANIC_ERUPTION);
                events.ScheduleEvent(EVENT_VOLCANIC_ERUPTION, _phase == 1 ? 14s : 10s);
                break;
            case EVENT_BURNING_EMBERS:
                BL_CAST_SELF(SPELL_BURNING_EMBERS);
                events.ScheduleEvent(EVENT_BURNING_EMBERS, _phase == 1 ? 18s : 13s);
                break;
            case EVENT_FISSURE:
                BL_CAST_TANK(SPELL_FISSURE);
                events.ScheduleEvent(EVENT_FISSURE, _phase == 1 ? 12s : 8s);
                break;
            case EVENT_LAVA_WREATH:
                BL_CAST_SELF(SPELL_LAVA_WREATH);
                events.ScheduleEvent(EVENT_LAVA_WREATH, _phase == 1 ? 16s : 11s);
                break;
            case EVENT_PYROCLAST:
                BL_CAST_SELF(SPELL_PYROCLAST);
                BL_CAST_SELF(SPELL_FURIOUS_FLAMES);
                SummonVaultAdd(me, 99233, frand(-4.0f, 4.0f), frand(-4.0f, 4.0f));
                events.ScheduleEvent(EVENT_PYROCLAST, _phase == 1 ? 14s : 9s);
                break;
            default:
                break;
        }
    }

private:
    void ScheduleAbilities(bool accelerated)
    {
        events.Reset();
        if (accelerated)
        {
            events.ScheduleEvent(EVENT_SEARING_MOUNTAIN, 2s);
            events.ScheduleEvent(EVENT_VOLCANIC_ERUPTION, 4s);
            events.ScheduleEvent(EVENT_BURNING_EMBERS, 6s);
            events.ScheduleEvent(EVENT_FISSURE, 3s);
            events.ScheduleEvent(EVENT_LAVA_WREATH, 5s);
            events.ScheduleEvent(EVENT_PYROCLAST, 7s);
        }
        else
        {
            events.ScheduleEvent(EVENT_SEARING_MOUNTAIN, 6s);
            events.ScheduleEvent(EVENT_VOLCANIC_ERUPTION, 12s);
            events.ScheduleEvent(EVENT_BURNING_EMBERS, 18s);
            events.ScheduleEvent(EVENT_FISSURE, 8s);
            events.ScheduleEvent(EVENT_LAVA_WREATH, 12s);
            events.ScheduleEvent(EVENT_PYROCLAST, 16s);
        }
    }

    enum Events : uint32
    {
        EVENT_SEARING_MOUNTAIN = 1,
        EVENT_VOLCANIC_ERUPTION,
        EVENT_BURNING_EMBERS,
        EVENT_FISSURE,
        EVENT_LAVA_WREATH,
        EVENT_PYROCLAST,
    };

    enum Spells : uint32
    {
        SPELL_SEARING_MOUNTAIN = 1243556,
        SPELL_VOLCANIC_ERUPTION = 1243604,
        SPELL_BURNING_EMBERS = 1243630,
        SPELL_FISSURE = 192522,
        SPELL_LAVA_WREATH = 192631,
        SPELL_PYROCLAST = 192621,
        SPELL_FURIOUS_FLAMES = 202919,
    };

    uint8 _phase;
};

// 95887 - Glazer
struct boss_glazer : public BossAI
{
    boss_glazer(Creature* creature) : BossAI(creature, DATA_GLAZER), _phase(PHASE_MAIN) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        StartMainPhase();
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_OCULAR_BLAST:
                BL_CAST_SELF(SPELL_OCULAR_BLAST);
                events.ScheduleEvent(EVENT_OCULAR_BLAST, _phase == PHASE_MAIN ? 9s : 5s);
                break;
            case EVENT_LINGERING_FELGAZE:
                BL_CAST_SELF(SPELL_LINGERING_FELGAZE);
                events.ScheduleEvent(EVENT_LINGERING_FELGAZE, 14s);
                break;
            case EVENT_ENTER_FOCUSING:
                StartFocusingPhase();
                break;
            case EVENT_FOCUS_BLAST:
                BL_CAST_SELF(SPELL_OCULAR_BLAST_FOCUSED);
                events.ScheduleEvent(EVENT_FOCUS_BLAST, 5s);
                break;
            case EVENT_BEAM_END:
                StartBeamedPhase();
                break;
            case EVENT_BEAMED_END:
                StartMainPhase();
                break;
            case EVENT_PULSE:
                BL_CAST_SELF(SPELL_PULSE);
                events.ScheduleEvent(EVENT_PULSE, 10s);
                break;
            case EVENT_RADIATION:
                BL_CAST_SELF(SPELL_RADIATION);
                events.ScheduleEvent(EVENT_RADIATION, 3s);
                break;
            default:
                break;
        }
    }

private:
    enum Phases : uint8
    {
        PHASE_MAIN = 1,
        PHASE_FOCUSING = 2,
        PHASE_BEAMED = 3,
    };

    enum Events : uint32
    {
        EVENT_OCULAR_BLAST = 1,
        EVENT_LINGERING_FELGAZE,
        EVENT_ENTER_FOCUSING,
        EVENT_FOCUS_BLAST,
        EVENT_BEAM_END,
        EVENT_BEAMED_END,
        EVENT_PULSE,
        EVENT_RADIATION,
    };

    enum Spells : uint32
    {
        SPELL_OCULAR_BLAST = 1243769,
        SPELL_OCULAR_BLAST_FOCUSED = 1243774,
        SPELL_LINGERING_FELGAZE = 1245122,
        SPELL_PULSE = 214893,
        SPELL_FOCUSING = 194323,
        SPELL_FOCUSED = 194289,
        SPELL_BEAM = 194463,
        SPELL_BEAMED = 194333,
        SPELL_RADIATION = 195032,
    };

    void StartMainPhase()
    {
        _phase = PHASE_MAIN;
        events.Reset();
        events.ScheduleEvent(EVENT_OCULAR_BLAST, 6s);
        events.ScheduleEvent(EVENT_LINGERING_FELGAZE, 10s);
        events.ScheduleEvent(EVENT_PULSE, 10s);
        events.ScheduleEvent(EVENT_ENTER_FOCUSING, 30s);
        DoCastSelf(SPELL_PULSE);
    }

    void StartFocusingPhase()
    {
        _phase = PHASE_FOCUSING;
        events.Reset();
        DoCastSelf(SPELL_FOCUSING);
        DoCastSelf(SPELL_FOCUSED);
        DoCastSelf(SPELL_OCULAR_BLAST_FOCUSED);
        events.ScheduleEvent(EVENT_FOCUS_BLAST, 5s);
        events.ScheduleEvent(EVENT_RADIATION, 3s);
        events.ScheduleEvent(EVENT_BEAM_END, 15s);
    }

    void StartBeamedPhase()
    {
        _phase = PHASE_BEAMED;
        events.Reset();
        DoCastSelf(SPELL_BEAMED);
        events.ScheduleEvent(EVENT_BEAMED_END, 15s);
    }

    uint8 _phase;
};

// 95888 - Cordana Felsong
struct boss_cordana : public BossAI
{
    boss_cordana(Creature* creature) : BossAI(creature, DATA_CORDANA), _phase(1), _avatarShadowSummoned(false), _avatarVengeanceSummoned(false) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _phase = 1;
        _avatarShadowSummoned = false;
        _avatarVengeanceSummoned = false;
        SchedulePhase();
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat())
        {
            if (_phase == 1 && me->GetHealthPct() <= 66.0f)
            {
                _phase = 2;
                if (!_avatarShadowSummoned)
                {
                    _avatarShadowSummoned = true;
                    SummonVaultAdd(me, 104293, -4.0f, -4.0f);
                }
                SchedulePhase();
            }
            else if (_phase == 2 && me->GetHealthPct() <= 33.0f)
            {
                _phase = 3;
                if (!_avatarVengeanceSummoned)
                {
                    _avatarVengeanceSummoned = true;
                    SummonVaultAdd(me, 100351, 4.0f, 4.0f);
                }
                SchedulePhase();
            }
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_KICK_COMBO:
                BL_CAST_TANK(SPELL_KNOCKDOWN_KICK);
                events.ScheduleEvent(EVENT_TURN_KICK, 2s);
                break;
            case EVENT_TURN_KICK:
                BL_CAST_TANK(SPELL_TURN_KICK);
                events.ScheduleEvent(EVENT_KICK_COMBO, _phase == 1 ? 8s : (_phase == 2 ? 6s : 5s));
                break;
            case EVENT_DEEPENING_SHADOWS:
                BL_CAST_SELF(SPELL_DEEPENING_SHADOWS);
                events.ScheduleEvent(EVENT_DEEPENING_SHADOWS, _phase == 1 ? 12s : (_phase == 2 ? 9s : 7s));
                break;
            case EVENT_FEL_GLAIVE:
                BL_CAST_SELF(SPELL_FEL_GLAIVE);
                events.ScheduleEvent(EVENT_FEL_GLAIVE, _phase == 1 ? 15s : (_phase == 2 ? 12s : 9s));
                break;
            case EVENT_CREEPING_DOOM:
                BL_CAST_SELF(SPELL_CREEPING_DOOM);
                events.ScheduleEvent(EVENT_CREEPING_DOOM, _phase == 1 ? 20s : (_phase == 2 ? 16s : 12s));
                break;
            case EVENT_MOONGLAIVE:
                BL_CAST_SELF(SPELL_DETONATING_MOONGLAIVE);
                events.ScheduleEvent(EVENT_MOONGLAIVE, _phase == 1 ? 14s : (_phase == 2 ? 11s : 8s));
                break;
            default:
                break;
        }
    }

private:
    void SchedulePhase()
    {
        events.Reset();
        if (_phase == 1)
        {
            events.ScheduleEvent(EVENT_KICK_COMBO, 6s);
            events.ScheduleEvent(EVENT_DEEPENING_SHADOWS, 10s);
            events.ScheduleEvent(EVENT_FEL_GLAIVE, 16s);
            events.ScheduleEvent(EVENT_MOONGLAIVE, 12s);
        }
        else if (_phase == 2)
        {
            events.ScheduleEvent(EVENT_KICK_COMBO, 5s);
            events.ScheduleEvent(EVENT_DEEPENING_SHADOWS, 8s);
            events.ScheduleEvent(EVENT_FEL_GLAIVE, 11s);
            events.ScheduleEvent(EVENT_CREEPING_DOOM, 18s);
            events.ScheduleEvent(EVENT_MOONGLAIVE, 10s);
        }
        else
        {
            events.ScheduleEvent(EVENT_KICK_COMBO, 4s);
            events.ScheduleEvent(EVENT_DEEPENING_SHADOWS, 6s);
            events.ScheduleEvent(EVENT_FEL_GLAIVE, 8s);
            events.ScheduleEvent(EVENT_CREEPING_DOOM, 12s);
            events.ScheduleEvent(EVENT_MOONGLAIVE, 8s);
        }
    }

    enum Events : uint32
    {
        EVENT_KICK_COMBO = 1,
        EVENT_TURN_KICK,
        EVENT_DEEPENING_SHADOWS,
        EVENT_FEL_GLAIVE,
        EVENT_CREEPING_DOOM,
        EVENT_MOONGLAIVE,
    };

    enum Spells : uint32
    {
        SPELL_TURN_KICK = 197250,
        SPELL_KNOCKDOWN_KICK = 197251,
        SPELL_FEL_GLAIVE = 197333,
        SPELL_CREEPING_DOOM = 197422,
        SPELL_DEEPENING_SHADOWS = 213583,
        SPELL_DETONATING_MOONGLAIVE = 197513,
        SPELL_ELUNE_LIGHT = 197941,
        SPELL_SHADOWSTEP = 197823,
        SPELL_STEAL_LIGHT = 206387,
    };

    uint8 _phase;
    bool _avatarShadowSummoned;
    bool _avatarVengeanceSummoned;
};

// 96015 - Inquisitor Tormentorum
struct boss_inquisitor_tormentorum : public BossAI
{
    boss_inquisitor_tormentorum(Creature* creature) : BossAI(creature, DATA_INQUISITOR_TORMENTORUM), _phase(1) { }

    void JustEngagedWith(Unit* who) override
    {
        BossAI::JustEngagedWith(who);
        _phase = 1;
        events.Reset();
        events.ScheduleEvent(EVENT_SAP_SOUL, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (me->IsInCombat())
        {
            if (_phase == 1 && me->GetHealthPct() <= 70.0f)
            {
                _phase = 2;
                EnterPrisonPhase();
            }
            else if (_phase == 2 && me->GetHealthPct() <= 40.0f)
            {
                _phase = 3;
                EnterPrisonPhase();
            }
        }

        BossAI::UpdateAI(diff);
    }

    void ExecuteEvent(uint32 eventId) override
    {
        switch (eventId)
        {
            case EVENT_SAP_SOUL:
                BL_CAST_SELF(SPELL_SAP_SOUL);
                events.ScheduleEvent(EVENT_SAP_SOUL, _phase == 1 ? 20s : (_phase == 2 ? 14s : 10s));
                break;
            case EVENT_VOID_SHIELD:
                BL_CAST_SELF(SPELL_VOID_SHIELD);
                events.ScheduleEvent(EVENT_VOID_SHIELD, 25s);
                break;
            case EVENT_TELEPORT:
                BL_CAST_SELF(SPELL_TELEPORT);
                break;
            case EVENT_STONE_BLOCK:
                BL_CAST_SELF(SPELL_STONE_BLOCK);
                events.ScheduleEvent(EVENT_STONE_BLOCK, 12s);
                break;
            default:
                break;
        }
    }

private:
    void EnterPrisonPhase()
    {
        events.Reset();
        DoCastSelf(SPELL_TELEPORT);
        switch (urand(0, 3))
        {
            case 0: // Northwest: Enormous Stone Quilen + 2 Mogu'shan Secret-Keepers
                SummonVaultAdd(me, 99675, -4.0f, -4.0f);
                SummonVaultAdd(me, 99676, -6.0f, -2.0f);
                SummonVaultAdd(me, 99676, -2.0f, -6.0f);
                break;
            case 1: // Northeast: Void-Touched Juggernaut + Deranged Mindflayer + Faceless Voidcaster
                SummonVaultAdd(me, 99655, 4.0f, 4.0f);
                SummonVaultAdd(me, 99657, 6.0f, 2.0f);
                SummonVaultAdd(me, 99651, 2.0f, 6.0f);
                break;
            case 2: // Southeast: 5 Lingering Corruption
                for (int i = 0; i < 5; ++i)
                    SummonVaultAdd(me, 99678, frand(-5.0f, 5.0f), frand(-5.0f, 5.0f));
                break;
            default: // Southwest: Felguard Annihilator + Shadowmoon Technician + Shadowmoon Warlock
                SummonVaultAdd(me, 99644, -4.0f, 4.0f);
                SummonVaultAdd(me, 99645, 4.0f, -4.0f);
                SummonVaultAdd(me, 99704, 4.0f, 4.0f);
                break;
        }
        DoCastSelf(SPELL_VOID_SHIELD);
        events.ScheduleEvent(EVENT_SAP_SOUL, _phase == 2 ? 12s : 8s);
        events.ScheduleEvent(EVENT_VOID_SHIELD, 20s);
        events.ScheduleEvent(EVENT_TELEPORT, 25s);
        events.ScheduleEvent(EVENT_STONE_BLOCK, 6s);
    }

    enum Events : uint32
    {
        EVENT_SAP_SOUL = 1,
        EVENT_VOID_SHIELD,
        EVENT_TELEPORT,
        EVENT_STONE_BLOCK,
    };

    enum Spells : uint32
    {
        SPELL_TELEPORT = 200898,
        SPELL_SAPPED_SOUL = 200904,
        SPELL_SAP_SOUL = 200905,
        SPELL_VOID_SHIELD = 202455,
        SPELL_STONE_BLOCK = 204899,
    };

    uint8 _phase;
};


// Vault of the Wardens adds
enum VOWAddEntries : uint32
{
    NPC_ENORMOUS_STONE_QUILEN = 99675,
    NPC_MOGUSHAN_SECRET_KEEPER = 99676,
    NPC_VOID_TOUCHED_JUGGERNAUT = 99655,
    NPC_DERANGED_MINDFLAYER = 99657,
    NPC_FACELESS_VOIDCASTER = 99651,
    NPC_LIVING_EMBER_VOW = 99233,
    NPC_AVATAR_OF_SHADOW_VOW = 104293,
    NPC_AVATAR_OF_VENGEANCE_VOW = 100351,
    NPC_GLAZER_LENS_VOW = 98118,
    NPC_LINGERING_CORRUPTION = 99678,
    NPC_FELGUARD_ANNIHILATOR = 99644,
    NPC_SHADOWMOON_TECHNICIAN = 99645,
    NPC_SHADOWMOON_WARLOCK = 99704,
};

enum VOWAddSpells : uint32
{
    SPELL_MONSTROUS_BITE = 125096,
    SPELL_PETRIFICATION = 210136,
    SPELL_STONE_BLOCK_ADD = 204899,
    SPELL_FLESH_TO_STONE = 203685,
    SPELL_CLEAVE_ADD = 191538,
    SPELL_SHADOW_CRASH = 199917,
    SPELL_VOIDBOLT = 214771,
    SPELL_SEAR = 195332,
    SPELL_DETONATE = 195187,
    SPELL_STEAL_LIGHT = 206387,
    SPELL_FEL_GLAIVE_ADD = 197333,
    SPELL_BEAM_VOW = 194463,
};

struct npc_vault_prison_add : public ScriptedAI
{
    npc_vault_prison_add(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(1, 3s);
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        events.Reset();
        events.ScheduleEvent(1, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId != 1)
                continue;

            switch (me->GetEntry())
            {
                case NPC_ENORMOUS_STONE_QUILEN:
                    DoCast(me->GetVictim(), SPELL_MONSTROUS_BITE);
                    DoCastSelf(SPELL_PETRIFICATION);
                    events.ScheduleEvent(1, 8s, 12s);
                    break;
                case NPC_MOGUSHAN_SECRET_KEEPER:
                    DoCastSelf(SPELL_STONE_BLOCK_ADD);
                    DoCastSelf(SPELL_FLESH_TO_STONE);
                    events.ScheduleEvent(1, 7s, 10s);
                    break;
                case NPC_VOID_TOUCHED_JUGGERNAUT:
                    DoCastSelf(SPELL_CLEAVE_ADD);
                    events.ScheduleEvent(1, 6s, 9s);
                    break;
                case NPC_DERANGED_MINDFLAYER:
                    DoCastSelf(SPELL_SHADOW_CRASH);
                    events.ScheduleEvent(1, 8s, 12s);
                    break;
                case NPC_FACELESS_VOIDCASTER:
                    DoCast(me->GetVictim(), SPELL_VOIDBOLT);
                    events.ScheduleEvent(1, 5s, 8s);
                    break;
                case NPC_FELGUARD_ANNIHILATOR:
                    DoCastSelf(SPELL_CLEAVE_ADD);
                    events.ScheduleEvent(1, 8s, 12s);
                    break;
                case NPC_SHADOWMOON_TECHNICIAN:
                    DoCastSelf(SPELL_SHADOW_CRASH);
                    events.ScheduleEvent(1, 8s, 11s);
                    break;
                case NPC_SHADOWMOON_WARLOCK:
                    DoCast(me->GetVictim(), SPELL_VOIDBOLT);
                    events.ScheduleEvent(1, 6s, 9s);
                    break;
                case NPC_LINGERING_CORRUPTION:
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

struct npc_living_ember_vow : public ScriptedAI
{
    npc_living_ember_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(1, 4s);
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        events.Reset();
        events.ScheduleEvent(1, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == 1)
            {
                DoCast(me->GetVictim(), SPELL_SEAR);
                events.ScheduleEvent(1, 5s, 7s);
            }
            else if (eventId == 2)
            {
                DoCastSelf(SPELL_DETONATE);
            }
        }

        if (me->GetHealthPct() <= 30.0f && !me->HasUnitState(UNIT_STATE_CASTING))
            events.ScheduleEvent(2, 2s);

        me->DoMeleeAttackIfReady();
    }
};

struct npc_avatar_of_shadow_vow : public ScriptedAI
{
    npc_avatar_of_shadow_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(1, 5s);
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        events.Reset();
        events.ScheduleEvent(1, 3s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == 1)
            {
                DoCast(me->GetVictim(), SPELL_STEAL_LIGHT);
                events.ScheduleEvent(1, 10s, 14s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

struct npc_avatar_of_vengeance_vow : public ScriptedAI
{
    npc_avatar_of_vengeance_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(1, 4s);
    }

    void JustEngagedWith(Unit* who) override
    {
        ScriptedAI::JustEngagedWith(who);
        events.Reset();
        events.ScheduleEvent(1, 2s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == 1)
            {
                DoCast(me->GetVictim(), SPELL_FEL_GLAIVE_ADD);
                events.ScheduleEvent(1, 8s, 11s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

struct npc_glazer_lens_vow : public ScriptedAI
{
    npc_glazer_lens_vow(Creature* creature) : ScriptedAI(creature)
    {
        me->SetReactState(REACT_PASSIVE);
    }

    void Reset() override { }
    void UpdateAI(uint32 /*diff*/) override { }

    void OnSpellClick(Unit* clicker, bool /*spellClickHandled*/) override
    {
        if (!clicker)
            return;
        me->SetFacingTo(me->GetOrientation() + float(M_PI_2));
        me->CastSpell(clicker, SPELL_BEAM_VOW, true);
    }
};

// Vault of the Wardens trash and minibosses
// Spell IDs sourced from the Wowhead Vault of the Wardens strategy guide.

static Unit* VOWRandomPlayer(Creature* me, float range = 100.0f)
{
    if (!me || !me->IsInCombat())
        return nullptr;
    return me->AI()->SelectTarget(SelectTargetMethod::Random, 0, range, true);
}

// 96587, 98271 - Felsworn Infester
struct npc_felsworn_infester_vow : public ScriptedAI
{
    npc_felsworn_infester_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    enum Events : uint32 { EVENT_CORRUPT = 1, EVENT_NIGHTMARES };

    enum Spells : uint32
    {
        SPELL_CORRUPT = 191595,
        SPELL_NIGHTMARES = 193069,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_CORRUPT, 4s);
        events.ScheduleEvent(EVENT_NIGHTMARES, 8s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_CORRUPT, 3s);
        events.ScheduleEvent(EVENT_NIGHTMARES, 7s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_CORRUPT:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_CORRUPT);
                    events.ScheduleEvent(EVENT_CORRUPT, 6s, 9s);
                    break;
                case EVENT_NIGHTMARES:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_NIGHTMARES);
                    events.ScheduleEvent(EVENT_NIGHTMARES, 15s, 20s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 96584, 98272, 114354 - Immoliant Fury
struct npc_immoliant_fury_vow : public ScriptedAI
{
    npc_immoliant_fury_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    enum Events : uint32 { EVENT_STRIKE = 1, EVENT_CLEAVE, EVENT_SLIDE };

    enum Spells : uint32
    {
        SPELL_STRIKE = 191540,
        SPELL_CLEAVE = 191538,
        SPELL_SLIDE = 191556,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_STRIKE, 700ms);
        events.ScheduleEvent(EVENT_SLIDE, 10s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_STRIKE, 700ms);
        events.ScheduleEvent(EVENT_SLIDE, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_STRIKE:
                    DoCastVictim(SPELL_STRIKE);
                    events.ScheduleEvent(EVENT_CLEAVE, 700ms);
                    break;
                case EVENT_CLEAVE:
                    DoCastVictim(SPELL_CLEAVE);
                    events.ScheduleEvent(EVENT_STRIKE, 700ms);
                    break;
                case EVENT_SLIDE:
                    DoCastVictim(SPELL_SLIDE);
                    events.ScheduleEvent(EVENT_SLIDE, 10s);
                    break;
                default:
                    break;
            }
        }
    }
};

// 98926 - Shadow Hunter
struct npc_shadow_hunter_vow : public ScriptedAI
{
    npc_shadow_hunter_vow(Creature* creature) : ScriptedAI(creature), _metamorphosed(false) { }

    EventMap events;
    bool _metamorphosed;

    enum Events : uint32 { EVENT_VITAL_STRIKE = 1 };

    enum Spells : uint32
    {
        SPELL_METAMORPHOSIS = 194611,
        SPELL_VITAL_STRIKE = 194588,
    };

    void Reset() override
    {
        _metamorphosed = false;
        events.Reset();
        events.ScheduleEvent(EVENT_VITAL_STRIKE, 5s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_VITAL_STRIKE, 4s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!_metamorphosed && me->GetHealthPct() <= 40.0f)
        {
            _metamorphosed = true;
            DoCastSelf(SPELL_METAMORPHOSIS);
        }

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_VITAL_STRIKE)
            {
                DoCastVictim(SPELL_VITAL_STRIKE);
                events.ScheduleEvent(EVENT_VITAL_STRIKE, 7s, 10s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 98177 - Glayvianna Soulrender
struct npc_glayvianna_soulrender_vow : public ScriptedAI
{
    npc_glayvianna_soulrender_vow(Creature* creature) : ScriptedAI(creature), _metamorphosed(false) { }

    EventMap events;
    bool _metamorphosed;

    enum Events : uint32
    {
        EVENT_DOUBLE_STRIKE = 1,
        EVENT_GLAIVE,
        EVENT_SWOOP,
        EVENT_IMMOLATION_AURA,
        EVENT_FEL_TRAP,
    };

    enum Spells : uint32
    {
        SPELL_DOUBLE_STRIKE = 193607,
        SPELL_GLAIVE = 193565,
        SPELL_SWOOP = 191767,
        SPELL_METAMORPHOSIS = 193502,
        SPELL_IMMOLATION_AURA = 193609,
        SPELL_FEL_TRAP = 194990,
    };

    void Reset() override
    {
        _metamorphosed = false;
        events.Reset();
        events.ScheduleEvent(EVENT_DOUBLE_STRIKE, 5s);
        events.ScheduleEvent(EVENT_GLAIVE, 8s);
        events.ScheduleEvent(EVENT_SWOOP, 11s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_DOUBLE_STRIKE, 4s);
        events.ScheduleEvent(EVENT_GLAIVE, 7s);
        events.ScheduleEvent(EVENT_SWOOP, 10s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!_metamorphosed && me->GetHealthPct() <= 50.0f)
        {
            _metamorphosed = true;
            DoCastSelf(SPELL_METAMORPHOSIS);
            events.ScheduleEvent(EVENT_IMMOLATION_AURA, 2s);
            events.ScheduleEvent(EVENT_FEL_TRAP, 5s);
        }

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_DOUBLE_STRIKE:
                    DoCastVictim(SPELL_DOUBLE_STRIKE);
                    events.ScheduleEvent(EVENT_DOUBLE_STRIKE, 6s, 8s);
                    break;
                case EVENT_GLAIVE:
                    DoCastVictim(SPELL_GLAIVE);
                    events.ScheduleEvent(EVENT_GLAIVE, 10s, 13s);
                    break;
                case EVENT_SWOOP:
                    DoCastVictim(SPELL_SWOOP);
                    events.ScheduleEvent(EVENT_SWOOP, 14s, 18s);
                    break;
                case EVENT_IMMOLATION_AURA:
                    DoCastSelf(SPELL_IMMOLATION_AURA);
                    events.ScheduleEvent(EVENT_IMMOLATION_AURA, 6s);
                    break;
                case EVENT_FEL_TRAP:
                    DoCastSelf(SPELL_FEL_TRAP);
                    events.ScheduleEvent(EVENT_FEL_TRAP, 12s, 16s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 99956 - Fel-Infused Fury
struct npc_fel_infused_fury_vow : public ScriptedAI
{
    npc_fel_infused_fury_vow(Creature* creature) : ScriptedAI(creature), _metamorphosed(false), _unleashed(false) { }

    bool _metamorphosed;
    bool _unleashed;

    enum Spells : uint32
    {
        SPELL_METAMORPHOSIS = 196787,
        SPELL_UNLEASH_FURY = 196799,
    };

    void Reset() override
    {
        _metamorphosed = false;
        _unleashed = false;
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!_metamorphosed && me->GetHealthPct() <= 50.0f)
        {
            _metamorphosed = true;
            DoCastSelf(SPELL_METAMORPHOSIS);
        }

        if (!_unleashed && me->GetHealthPct() <= 20.0f)
        {
            _unleashed = true;
            DoCastSelf(SPELL_UNLEASH_FURY);
        }

        me->DoMeleeAttackIfReady();
    }
};

// 98954 - Felsworn Myrmidon
struct npc_felsworn_myrmidon_vow : public ScriptedAI
{
    npc_felsworn_myrmidon_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    enum Events : uint32 { EVENT_DEAFENING_SCREECH = 1 };
    enum Spells : uint32 { SPELL_DEAFENING_SCREECH = 191735 };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_DEAFENING_SCREECH, 9s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_DEAFENING_SCREECH, 8s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_DEAFENING_SCREECH)
            {
                DoCastSelf(SPELL_DEAFENING_SCREECH);
                events.ScheduleEvent(EVENT_DEAFENING_SCREECH, 12s, 16s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 98963 - Blazing Imp
struct npc_blazing_imp_vow : public ScriptedAI
{
    npc_blazing_imp_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    enum Events : uint32 { EVENT_FIREBLAST = 1 };
    enum Spells : uint32 { SPELL_FIREBLAST = 194675, SPELL_IMPLOSION = 194682 };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_FIREBLAST, 3s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_FIREBLAST, 2s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->CastSpell(me, SPELL_IMPLOSION, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_FIREBLAST)
            {
                if (Unit* target = VOWRandomPlayer(me))
                    DoCast(target, SPELL_FIREBLAST);
                events.ScheduleEvent(EVENT_FIREBLAST, 5s, 8s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 98533 - Foul Mother
struct npc_foul_mother_vow : public ScriptedAI
{
    npc_foul_mother_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;

    enum Events : uint32 { EVENT_MORTAR = 1, EVENT_MOTHERS_LOVE, EVENT_SUMMON_IMP };
    enum Spells : uint32
    {
        SPELL_FOUL_STENCH = 210202,
        SPELL_MORTAR = 194037,
        SPELL_MOTHERS_LOVE = 194064,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_MORTAR, 6s);
        events.ScheduleEvent(EVENT_MOTHERS_LOVE, 10s);
        events.ScheduleEvent(EVENT_SUMMON_IMP, 16s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_FOUL_STENCH);
        events.Reset();
        events.ScheduleEvent(EVENT_MORTAR, 5s);
        events.ScheduleEvent(EVENT_MOTHERS_LOVE, 9s);
        events.ScheduleEvent(EVENT_SUMMON_IMP, 15s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MORTAR:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_MORTAR);
                    events.ScheduleEvent(EVENT_MORTAR, 8s, 11s);
                    break;
                case EVENT_MOTHERS_LOVE:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_MOTHERS_LOVE);
                    events.ScheduleEvent(EVENT_MOTHERS_LOVE, 12s, 16s);
                    break;
                case EVENT_SUMMON_IMP:
                    SummonVaultAdd(me, 98963, float(urand(-3, 3)), float(urand(-3, 3)));
                    events.ScheduleEvent(EVENT_SUMMON_IMP, 18s, 24s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 102584 - Malignant Defiler
struct npc_malignant_defiler_vow : public ScriptedAI
{
    npc_malignant_defiler_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    enum Events : uint32 { EVENT_DRAIN = 1 };
    enum Spells : uint32 { SPELL_DRAIN = 202658 };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_DRAIN, 7s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_DRAIN, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_DRAIN)
            {
                if (Unit* target = VOWRandomPlayer(me))
                    DoCast(target, SPELL_DRAIN);
                events.ScheduleEvent(EVENT_DRAIN, 12s, 16s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 102583 - Fel Scorcher
struct npc_fel_scorcher_vow : public ScriptedAI
{
    npc_fel_scorcher_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    enum Events : uint32 { EVENT_INFERNO_BLAST = 1 };
    enum Spells : uint32
    {
        SPELL_INFERNO_BLAST = 202661,
        SPELL_DETONATE = 202663,
        SPELL_IMMOLATED = 202662,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_INFERNO_BLAST, 4s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_INFERNO_BLAST, 3s);
    }

    void JustDied(Unit* /*killer*/) override
    {
        me->CastSpell(me, SPELL_DETONATE, true);

        std::list<Creature*> scorchers;
        me->GetCreatureListWithEntryInGrid(scorchers, me->GetEntry(), 25.0f);
        for (Creature* scorcher : scorchers)
            if (scorcher != me && scorcher->IsAlive())
                scorcher->CastSpell(scorcher, SPELL_IMMOLATED, true);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_INFERNO_BLAST)
            {
                if (Unit* target = VOWRandomPlayer(me))
                    DoCast(target, SPELL_INFERNO_BLAST);
                events.ScheduleEvent(EVENT_INFERNO_BLAST, 5s, 8s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 96657 - Blade Dancer Illianna
struct npc_blade_dancer_illianna_vow : public ScriptedAI
{
    npc_blade_dancer_illianna_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    enum Events : uint32 { EVENT_PIERCE = 1, EVENT_GIFT_OF_THE_DOOMSAYER, EVENT_DEAFENING_SHOUT };
    enum Spells : uint32
    {
        SPELL_PIERCE = 191524,
        SPELL_GIFT_OF_THE_DOOMSAYER = 193164,
        SPELL_DEAFENING_SHOUT = 191527,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_PIERCE, 5s);
        events.ScheduleEvent(EVENT_GIFT_OF_THE_DOOMSAYER, 8s);
        events.ScheduleEvent(EVENT_DEAFENING_SHOUT, 12s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_PIERCE, 4s);
        events.ScheduleEvent(EVENT_GIFT_OF_THE_DOOMSAYER, 7s);
        events.ScheduleEvent(EVENT_DEAFENING_SHOUT, 11s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_PIERCE:
                    DoCastVictim(SPELL_PIERCE);
                    events.ScheduleEvent(EVENT_PIERCE, 5s, 7s);
                    break;
                case EVENT_GIFT_OF_THE_DOOMSAYER:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_GIFT_OF_THE_DOOMSAYER);
                    events.ScheduleEvent(EVENT_GIFT_OF_THE_DOOMSAYER, 12s, 16s);
                    break;
                case EVENT_DEAFENING_SHOUT:
                    DoCastSelf(SPELL_DEAFENING_SHOUT);
                    events.ScheduleEvent(EVENT_DEAFENING_SHOUT, 14s, 18s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 99649 - Dreadlord Mendacius
struct npc_dreadlord_mendacius_vow : public ScriptedAI
{
    npc_dreadlord_mendacius_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    enum Events : uint32 { EVENT_THUNDERCLAP = 1, EVENT_METEOR };
    enum Spells : uint32
    {
        SPELL_THUNDERCLAP = 196242,
        SPELL_METEOR = 196249,
        SPELL_SUMMON_GRIMGUARD = 196252,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_THUNDERCLAP, 5s);
        events.ScheduleEvent(EVENT_METEOR, 8s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        DoCastSelf(SPELL_SUMMON_GRIMGUARD);
        events.Reset();
        events.ScheduleEvent(EVENT_THUNDERCLAP, 4s);
        events.ScheduleEvent(EVENT_METEOR, 7s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_THUNDERCLAP:
                    DoCastSelf(SPELL_THUNDERCLAP);
                    events.ScheduleEvent(EVENT_THUNDERCLAP, 7s, 10s);
                    break;
                case EVENT_METEOR:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_METEOR);
                    events.ScheduleEvent(EVENT_METEOR, 11s, 15s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 99728 - Grimguard
struct npc_grimguard_vow : public ScriptedAI
{
    npc_grimguard_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    enum Events : uint32 { EVENT_MORTAL_STRIKE = 1, EVENT_CHARGE };
    enum Spells : uint32
    {
        SPELL_MORTAL_STRIKE = 16856,
        SPELL_CHARGE = 184406,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_MORTAL_STRIKE, 5s);
        events.ScheduleEvent(EVENT_CHARGE, 9s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_MORTAL_STRIKE, 4s);
        events.ScheduleEvent(EVENT_CHARGE, 8s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_MORTAL_STRIKE:
                    DoCastVictim(SPELL_MORTAL_STRIKE);
                    events.ScheduleEvent(EVENT_MORTAL_STRIKE, 8s, 11s);
                    break;
                case EVENT_CHARGE:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_CHARGE);
                    events.ScheduleEvent(EVENT_CHARGE, 12s, 16s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 102566 - Grimhorn the Enslaver
struct npc_grimhorn_enslaver_vow : public ScriptedAI
{
    npc_grimhorn_enslaver_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    enum Events : uint32 { EVENT_IMPRISON = 1, EVENT_ANGUISHED_SOULS };
    enum Spells : uint32
    {
        SPELL_IMPRISON = 202614,
        SPELL_ANGUISHED_SOULS = 203792,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_IMPRISON, 7s);
        events.ScheduleEvent(EVENT_ANGUISHED_SOULS, 10s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_IMPRISON, 6s);
        events.ScheduleEvent(EVENT_ANGUISHED_SOULS, 9s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_IMPRISON:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_IMPRISON);
                    events.ScheduleEvent(EVENT_IMPRISON, 12s, 16s);
                    break;
                case EVENT_ANGUISHED_SOULS:
                    for (uint8 i = 0; i < 2; ++i)
                        if (Unit* target = VOWRandomPlayer(me))
                            DoCast(target, SPELL_ANGUISHED_SOULS);
                    events.ScheduleEvent(EVENT_ANGUISHED_SOULS, 9s, 13s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 97678 - Aranasi Broodmother
struct npc_aranasi_broodmother_vow : public ScriptedAI
{
    npc_aranasi_broodmother_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    enum Events : uint32 { EVENT_RAZORS = 1, EVENT_PULL };
    enum Spells : uint32
    {
        SPELL_RAZORS = 193969,
        SPELL_PULL = 193997,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_RAZORS, 6s);
        events.ScheduleEvent(EVENT_PULL, 10s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_RAZORS, 5s);
        events.ScheduleEvent(EVENT_PULL, 9s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_RAZORS:
                    DoCastSelf(SPELL_RAZORS);
                    events.ScheduleEvent(EVENT_RAZORS, 10s, 14s);
                    break;
                case EVENT_PULL:
                    if (Unit* target = VOWRandomPlayer(me))
                        DoCast(target, SPELL_PULL);
                    events.ScheduleEvent(EVENT_PULL, 12s, 16s);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 97677 - Barbed Spiderling
struct npc_barbed_spiderling_vow : public ScriptedAI
{
    npc_barbed_spiderling_vow(Creature* creature) : ScriptedAI(creature), _fled(false) { }

    EventMap events;
    bool _fled;

    enum Events : uint32 { EVENT_BARBED_SPIT = 1 };
    enum Spells : uint32 { SPELL_BARBED_SPIT = 193951 };

    void Reset() override
    {
        _fled = false;
        events.Reset();
        events.ScheduleEvent(EVENT_BARBED_SPIT, 4s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_BARBED_SPIT, 3s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        if (!_fled && me->GetHealthPct() <= 20.0f)
        {
            _fled = true;
            if (Unit* victim = me->GetVictim())
                me->GetMotionMaster()->MoveFleeing(victim, 5s);
        }

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            if (eventId == EVENT_BARBED_SPIT)
            {
                if (Unit* target = VOWRandomPlayer(me))
                    DoCast(target, SPELL_BARBED_SPIT);
                events.ScheduleEvent(EVENT_BARBED_SPIT, 5s, 8s);
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

// 100364 - Spirit of Vengeance
struct npc_spirit_of_vengeance_vow : public ScriptedAI
{
    npc_spirit_of_vengeance_vow(Creature* creature) : ScriptedAI(creature) { }

    EventMap events;
    enum Events : uint32 { EVENT_THROW = 1, EVENT_KICK_COMBO, EVENT_TURN_KICK };
    enum Spells : uint32
    {
        SPELL_THROW = 214988,
        SPELL_KNOCKDOWN_KICK = 214989,
        SPELL_TURN_KICK = 189469,
    };

    void Reset() override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_THROW, 4s);
        events.ScheduleEvent(EVENT_KICK_COMBO, 7s);
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        events.Reset();
        events.ScheduleEvent(EVENT_THROW, 3s);
        events.ScheduleEvent(EVENT_KICK_COMBO, 6s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_THROW:
                    DoCastVictim(SPELL_THROW);
                    events.ScheduleEvent(EVENT_THROW, 6s, 9s);
                    break;
                case EVENT_KICK_COMBO:
                    DoCastVictim(SPELL_KNOCKDOWN_KICK);
                    events.ScheduleEvent(EVENT_TURN_KICK, 1500ms);
                    events.ScheduleEvent(EVENT_KICK_COMBO, 11s, 15s);
                    break;
                case EVENT_TURN_KICK:
                    DoCastVictim(SPELL_TURN_KICK);
                    break;
                default:
                    break;
            }
        }

        me->DoMeleeAttackIfReady();
    }
};

class go_elune_light_vow : public GameObjectScript
{
public:
    go_elune_light_vow() : GameObjectScript("go_elune_light_vow") { }

    struct go_elune_light_vowAI : public GameObjectAI
    {
        go_elune_light_vowAI(GameObject* go) : GameObjectAI(go) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;
            if (!player->HasAura(197941))
                player->CastSpell(player, 197941, true);
            return true;
        }
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_elune_light_vowAI(go);
    }
};

class instance_vault_of_the_wardens : public InstanceMapScript
{
public:
    instance_vault_of_the_wardens() : InstanceMapScript("instance_vault_of_the_wardens", 1493) { }

    struct instance_vault_of_the_wardens_InstanceMapScript : public InstanceScript
    {
        instance_vault_of_the_wardens_InstanceMapScript(InstanceMap* map) : InstanceScript(map)
        {
            SetHeaders("VOW");
            SetBossNumber(VOWEncounterCount);
            LoadObjectData(VOWCreatureData, {});
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);

            for (auto const& [spawnId, door] : instance->GetGameObjectBySpawnIdStore())
            {
                if (!door || door->GetGoType() != GAMEOBJECT_TYPE_DOOR)
                    continue;

                switch (door->GetEntry())
                {
                    case 246042:
                    case 246055:
                    case 246083:
                    case 246084:
                    case 246085:
                        if (door->GetGoState() != GO_STATE_ACTIVE)
                            door->SetGoState(GO_STATE_ACTIVE);
                        break;
                    default:
                        break;
                }
            }
        }
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_vault_of_the_wardens_InstanceMapScript(map);
    }
};

void AddSC_instance_vault_of_the_wardens()
{
    new instance_vault_of_the_wardens();
    RegisterCreatureAI(boss_tirathon_saltheril);
    RegisterCreatureAI(boss_ashgolm);
    RegisterCreatureAI(boss_glazer);
    RegisterCreatureAI(boss_cordana);
    RegisterCreatureAI(boss_inquisitor_tormentorum);
    RegisterCreatureAI(npc_vault_prison_add);
    RegisterCreatureAI(npc_living_ember_vow);
    RegisterCreatureAI(npc_avatar_of_shadow_vow);
    RegisterCreatureAI(npc_avatar_of_vengeance_vow);
    RegisterCreatureAI(npc_glazer_lens_vow);
    RegisterCreatureAI(npc_felsworn_infester_vow);
    RegisterCreatureAI(npc_immoliant_fury_vow);
    RegisterCreatureAI(npc_shadow_hunter_vow);
    RegisterCreatureAI(npc_glayvianna_soulrender_vow);
    RegisterCreatureAI(npc_fel_infused_fury_vow);
    RegisterCreatureAI(npc_felsworn_myrmidon_vow);
    RegisterCreatureAI(npc_blazing_imp_vow);
    RegisterCreatureAI(npc_foul_mother_vow);
    RegisterCreatureAI(npc_malignant_defiler_vow);
    RegisterCreatureAI(npc_fel_scorcher_vow);
    RegisterCreatureAI(npc_blade_dancer_illianna_vow);
    RegisterCreatureAI(npc_dreadlord_mendacius_vow);
    RegisterCreatureAI(npc_grimguard_vow);
    RegisterCreatureAI(npc_grimhorn_enslaver_vow);
    RegisterCreatureAI(npc_aranasi_broodmother_vow);
    RegisterCreatureAI(npc_barbed_spiderling_vow);
    RegisterCreatureAI(npc_spirit_of_vengeance_vow);
    new go_elune_light_vow();
}
