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
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "ObjectGuid.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "the_dreamrift.h"

#include <vector>

namespace Scripts::QuelThalas::TheDreamrift::Chimaerus
{
    namespace Spells
    {
        // Phase 1 (ground)
        static constexpr uint32 AlndustShake            = 1282001;
        static constexpr uint32 AlndustUpheavalMythic   = 1262289; // Mythic: cast before retreating to the skies
        static constexpr uint32 InsightOfAln            = 1245698;
        static constexpr uint32 RiftVulnerability       = 1253744;
        static constexpr uint32 RiftEmergence           = 1258610;
        static constexpr uint32 VeilOfAln               = 1245727;
        static constexpr uint32 RiftBlight              = 1250953;
        static constexpr uint32 EssenceOfAlndust        = 1245919;
        static constexpr uint32 Insatiability           = 1252863;
        static constexpr uint32 DevouredEssence         = 1245844;
        static constexpr uint32 MadnessOfTheRift        = 1264756;
        static constexpr uint32 AllConsumingMiasma      = 1257087;
        static constexpr uint32 AllConsumingMiasmaAlt   = 1257085;
        static constexpr uint32 ResidualMiasma          = 1257093;
        static constexpr uint32 CausticSlime            = 1246621;
        static constexpr uint32 CausticPhlegm           = 1246653; // periodic Nature damage applied by Caustic Phlegm
        static constexpr uint32 RendingRift             = 1272726;
        static constexpr uint32 Absorption              = 1245396;
        static constexpr uint32 Dissonance              = 1267201;

        // Phase 2 (sky)
        static constexpr uint32 DevastationOfCorruption = 1245486;
        static constexpr uint32 HungryDive              = 1245406;
        static constexpr uint32 RiftVeil                = 1246132;

        // Manifestations
        static constexpr uint32 TerrifyingShriek        = 1249017;
        static constexpr uint32 EssenceBolt             = 1261997;
        static constexpr uint32 DissonantRoar           = 1249207;
        static constexpr uint32 ColossalStrikes         = 1262020;
    }

    namespace Events
    {
        // Chimaerus
        static constexpr uint32 EnergyTick          = 1;
        static constexpr uint32 AlndustShake        = 2;
        static constexpr uint32 RiftEmergence       = 3;
        static constexpr uint32 RendingRift         = 4;
        static constexpr uint32 CausticSlime        = 5;
        static constexpr uint32 AllConsumingMiasma  = 6;
        static constexpr uint32 MadnessOfTheRift    = 7;
        static constexpr uint32 Dissonance          = 8;
        static constexpr uint32 CheckManifestations = 9;
        static constexpr uint32 SkySlime            = 10;
        static constexpr uint32 SkyMiasma           = 11;
        static constexpr uint32 HungryDive          = 12;

        // Manifestations
        static constexpr uint32 TerrifyingShriek    = 100;
        static constexpr uint32 EssenceBolt         = 101;
        static constexpr uint32 DissonantRoar       = 102;
        static constexpr uint32 ColossalStrikes     = 103;
    }

    namespace Points
    {
        static constexpr uint32 SkyTakeoff      = 1;
        static constexpr uint32 SkyLanding      = 2;
        static constexpr uint32 MoveToChimaerus = 3;
    }

    namespace Phases
    {
        static constexpr uint8 Ground = 1;
        static constexpr uint8 Sky    = 2;
    }

    namespace Positions
    {
        static constexpr Position HomePosition = { -792.021f, -1112.89f, 673.602f, 0.0f };
        static constexpr Position SkyPosition  = { -792.021f, -1112.89f, 693.602f, 0.0f };

        // Точки появления «Сгустившихся воплощений» на арене (координаты спавнов из world DB)
        static constexpr Position ManifestationSpawnPositions[] =
        {
            { -781.308f, -1107.090f, 674.450f },
            { -788.324f, -1101.990f, 674.078f },
            { -778.625f, -1112.880f, 674.522f },
            { -786.153f, -1105.800f, 674.179f },
            { -749.852f, -1100.500f, 677.417f },
            { -776.740f, -1121.520f, 674.255f },
            { -784.995f, -1110.930f, 674.126f },
            { -796.492f, -1100.300f, 673.223f }
        };

        static constexpr uint32 ManifestationSpawnPositionCount = 8;
    }

    // 256116 - Chimaerus, The Undreamt God
    struct boss_chimaerus : public BossAI
    {
        boss_chimaerus(Creature* creature) : BossAI(creature, DATA_CHIMAERUS), _phase(Phases::Ground), _spawnIndex(0) { }

        void Reset() override
        {
            _Reset();
            _phase = Phases::Ground;
            _spawnIndex = 0;

            me->SetReactState(REACT_AGGRESSIVE);
            me->SetCanFly(false);
            me->SetDisableGravity(false);
            me->SetHover(false);
            me->RemoveAurasDueToSpell(Spells::RiftVeil);

            me->SetPowerType(POWER_ENERGY);
            me->SetMaxPower(POWER_ENERGY, 100);
            me->SetPower(POWER_ENERGY, 0);
        }

        void JustEngagedWith(Unit* who) override
        {
            BossAI::JustEngagedWith(who);
            instance->SendEncounterUnit(ENCOUNTER_FRAME_ENGAGE, me, 1);
            ScheduleGroundEvents();
        }

        void JustDied(Unit* /*killer*/) override
        {
            _JustDied();
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);
        }

        void EnterEvadeMode(EvadeReason why) override
        {
            instance->SendEncounterUnit(ENCOUNTER_FRAME_DISENGAGE, me);

            me->SetCanFly(false);
            me->SetDisableGravity(false);
            me->SetHover(false);
            me->RemoveAurasDueToSpell(Spells::RiftVeil);

            summons.DespawnAll();
            _EnterEvadeMode(why);
            _DespawnAtEvade();
        }

        void ScheduleGroundEvents()
        {
            _phase = Phases::Ground;
            events.Reset();

            events.ScheduleEvent(Events::EnergyTick, 1s);
            events.ScheduleEvent(Events::AlndustShake, 8s);
            events.ScheduleEvent(Events::RiftEmergence, 12s);
            events.ScheduleEvent(Events::RendingRift, 6s);
            events.ScheduleEvent(Events::CausticSlime, 10s);
            events.ScheduleEvent(Events::AllConsumingMiasma, 16s);
            events.ScheduleEvent(Events::MadnessOfTheRift, 22s);
            events.ScheduleEvent(Events::Dissonance, 18s);
            events.ScheduleEvent(Events::CheckManifestations, 2s);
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
                    case Events::EnergyTick:
                    {
                        if (_phase != Phases::Ground)
                            break;

                        int32 power = me->GetPower(POWER_ENERGY);
                        if (power < 100)
                            me->SetPower(POWER_ENERGY, power + 1);

                        if (me->GetPower(POWER_ENERGY) >= 100)
                            BeginSkyPhase();
                        else
                            events.Repeat(1s);
                        break;
                    }
                    case Events::AlndustShake:
                    {
                        DoCastSelf(Spells::AlndustShake, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        events.Repeat(20s);
                        break;
                    }
                    case Events::RiftEmergence:
                    {
                        DoCastSelf(Spells::RiftEmergence, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        SummonManifestationWave();
                        events.Repeat(30s);
                        break;
                    }
                    case Events::RendingRift:
                    {
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0))
                            DoCast(target, Spells::RendingRift, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        events.Repeat(15s);
                        break;
                    }
                    case Events::CausticSlime:
                    {
                        DoCastAOE(Spells::CausticSlime, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        events.Repeat(18s);
                        break;
                    }
                    case Events::AllConsumingMiasma:
                    {
                        DoCastAOE(Spells::AllConsumingMiasma, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        events.Repeat(26s);
                        break;
                    }
                    case Events::MadnessOfTheRift:
                    {
                        DoCastAOE(Spells::MadnessOfTheRift, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        events.Repeat(34s);
                        break;
                    }
                    case Events::Dissonance:
                    {
                        DoCastAOE(Spells::Dissonance, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        events.Repeat(24s);
                        break;
                    }
                    case Events::CheckManifestations:
                    {
                        if (_phase == Phases::Ground)
                            DevourPenetratedManifestations();
                        events.Repeat(2s);
                        break;
                    }
                    case Events::SkySlime:
                    {
                        DoCastAOE(Spells::CausticSlime, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        events.Repeat(8s);
                        break;
                    }
                    case Events::SkyMiasma:
                    {
                        DoCastAOE(Spells::AllConsumingMiasmaAlt, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        events.Repeat(10s);
                        break;
                    }
                    case Events::HungryDive:
                    {
                        events.Reset();
                        DoCastSelf(Spells::HungryDive, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                        me->GetMotionMaster()->MoveLand(Points::SkyLanding, Positions::HomePosition);
                        break;
                    }
                    default:
                        break;
                }

                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;
            }
        }

        void MovementInform(uint32 type, uint32 id) override
        {
            if (type != POINT_MOTION_TYPE && type != EFFECT_MOTION_TYPE)
                return;

            switch (id)
            {
                case Points::SkyTakeoff:
                    OnSkyReached();
                    break;
                case Points::SkyLanding:
                    OnLanded();
                    break;
                default:
                    break;
            }
        }

        void BeginSkyPhase()
        {
            _phase = Phases::Sky;
            events.Reset();

            // «В эпохальном режиме Химерий применяет "Встряску пыли Альн" (1262289), прежде чем поднимается в небо»
            if (IsMythic())
                DoCastSelf(Spells::AlndustUpheavalMythic, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

            DoCastSelf(Spells::RiftVeil, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

            me->SetReactState(REACT_PASSIVE);
            me->SetCanFly(true);
            me->SetDisableGravity(true);
            me->SetHover(true);
            me->GetMotionMaster()->MoveTakeoff(Points::SkyTakeoff, Positions::SkyPosition);
        }

        void OnSkyReached()
        {
            DoCastSelf(Spells::DevastationOfCorruption, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
            SummonManifestationWave();

            events.ScheduleEvent(Events::SkySlime, 3s);
            events.ScheduleEvent(Events::SkyMiasma, 6s);
            events.ScheduleEvent(Events::HungryDive, 14s);
        }

        void OnLanded()
        {
            me->SetCanFly(false);
            me->SetDisableGravity(false);
            me->SetHover(false);
            me->RemoveAurasDueToSpell(Spells::RiftVeil);
            me->SetReactState(REACT_AGGRESSIVE);

            // Голодное пикирование: Химерий поглощает оставшиеся порождения (1245844 за каждое).
            // В героическом режиме не поглощает «Сущность пыли Альн» (лужи 1245919).
            AbsorbRemainingManifestations();

            me->SetPower(POWER_ENERGY, 0);
            ScheduleGroundEvents();

            if (Unit* victim = me->GetVictim())
                me->GetMotionMaster()->MoveChase(victim);
        }

        void AbsorbRemainingManifestations()
        {
            std::vector<ObjectGuid> toDevour;
            for (ObjectGuid const& guid : summons)
            {
                Creature* add = ObjectAccessor::GetCreature(*me, guid);
                if (add && add->IsAlive())
                    toDevour.push_back(guid);
            }

            if (toDevour.empty())
                return;

            DoCastSelf(Spells::Insatiability, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

            for (ObjectGuid const& guid : toDevour)
            {
                if (Creature* add = ObjectAccessor::GetCreature(*me, guid))
                {
                    DoCastSelf(Spells::DevouredEssence, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                    add->DespawnOrUnsummon();
                }
            }
        }

        void DevourPenetratedManifestations()
        {
            std::vector<Creature*> toDevour;
            for (ObjectGuid const& guid : summons)
            {
                Creature* add = ObjectAccessor::GetCreature(*me, guid);
                if (!add || !add->IsAlive())
                    continue;

                // Пока «Пелена Альн» держится, порождение не проникло в реальность
                if (add->HasAura(Spells::VeilOfAln))
                    continue;

                if (me->GetDistance(add) > 10.0f)
                    continue;

                toDevour.push_back(add);
            }

            if (toDevour.empty())
                return;

            DoCastSelf(Spells::Insatiability, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

            for (Creature* add : toDevour)
            {
                DoCastSelf(Spells::DevouredEssence, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                add->DespawnOrUnsummon();
            }
        }

        void SummonManifestationWave()
        {
            SummonManifestation(NPC_SWARMING_SHADE);
            SummonManifestation(NPC_HAUNTING_ESSENCE);
            SummonManifestation(NPC_COLOSSAL_HORROR);

            // «В эпохальном режиме Химерий создаёт дополнительные воплощения в Провале»
            if (IsMythic())
            {
                SummonManifestation(NPC_SWARMING_SHADE);
                SummonManifestation(NPC_HAUNTING_ESSENCE);
            }
        }

        void SummonManifestation(uint32 entry)
        {
            Position const& pos = Positions::ManifestationSpawnPositions[_spawnIndex % Positions::ManifestationSpawnPositionCount];
            ++_spawnIndex;

            me->SummonCreature(entry, pos, TEMPSUMMON_TIMED_DESPAWN_OUT_OF_COMBAT, 30s);
        }

    private:
        uint8 _phase;
        uint32 _spawnIndex;
    };

    // Общая логика «Сгустившихся воплощений»
    struct DreamriftManifestationAI : public ScriptedAI
    {
        explicit DreamriftManifestationAI(Creature* creature) : ScriptedAI(creature), _penetrated(false) { }

        void Reset() override
        {
            _events.Reset();
            _penetrated = false;
        }

        void JustAppeared() override
        {
            DoCastSelf(Spells::VeilOfAln, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            ScheduleAbilities();
        }

        void UpdateAI(uint32 diff) override
        {
            // Пелена Альн поглощена: воплощение проникает в реальность и движется к Химерию
            if (!_penetrated && me->IsAlive() && !me->HasAura(Spells::VeilOfAln))
                PenetrateIntoReality();

            if (_penetrated)
                return;

            if (!UpdateVictim())
                return;

            _events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = _events.ExecuteEvent())
            {
                ExecuteAbility(eventId);
                if (me->HasUnitState(UNIT_STATE_CASTING))
                    return;
            }

            me->DoMeleeAttackIfReady();
        }

        void PenetrateIntoReality()
        {
            _penetrated = true;
            _events.Reset();

            me->AttackStop();
            me->SetReactState(REACT_PASSIVE);

            // На эпохе потерявшее пелену порождение оставляет «Сущность пыли Альн»
            if (IsMythic())
                DoCastSelf(Spells::EssenceOfAlndust, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);

            if (InstanceScript* instance = me->GetInstanceScript())
                if (Creature* chimaerus = instance->GetCreature(DATA_CHIMAERUS))
                    me->GetMotionMaster()->MovePoint(Points::MoveToChimaerus, chimaerus->GetPosition());
        }

        virtual void ScheduleAbilities() { }
        virtual void ExecuteAbility(uint32 /*eventId*/) { }

    protected:
        EventMap _events;
        bool _penetrated;
    };

    // 257689 - Тень из роя
    struct npc_dreamrift_swarming_shade : public DreamriftManifestationAI
    {
        explicit npc_dreamrift_swarming_shade(Creature* creature) : DreamriftManifestationAI(creature) { }
    };

    // 257690 - Навязчивая сущность
    struct npc_dreamrift_haunting_essence : public DreamriftManifestationAI
    {
        explicit npc_dreamrift_haunting_essence(Creature* creature) : DreamriftManifestationAI(creature) { }

        void ScheduleAbilities() override
        {
            _events.ScheduleEvent(Events::TerrifyingShriek, 6s);
            _events.ScheduleEvent(Events::EssenceBolt, 3s);
        }

        void ExecuteAbility(uint32 eventId) override
        {
            switch (eventId)
            {
                case Events::TerrifyingShriek:
                    DoCastSelf(Spells::TerrifyingShriek, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                    _events.Repeat(18s);
                    break;
                case Events::EssenceBolt:
                    if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0))
                        DoCast(target, Spells::EssenceBolt, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                    _events.Repeat(6s);
                    break;
                default:
                    break;
            }
        }
    };

    // 257691 - Чудовищный колосс
    struct npc_dreamrift_colossal_horror : public DreamriftManifestationAI
    {
        explicit npc_dreamrift_colossal_horror(Creature* creature) : DreamriftManifestationAI(creature) { }

        void ScheduleAbilities() override
        {
            _events.ScheduleEvent(Events::DissonantRoar, 8s);
            _events.ScheduleEvent(Events::ColossalStrikes, 4s);
        }

        void ExecuteAbility(uint32 eventId) override
        {
            switch (eventId)
            {
                case Events::DissonantRoar:
                    DoCastSelf(Spells::DissonantRoar, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                    _events.Repeat(16s);
                    break;
                case Events::ColossalStrikes:
                    DoCastVictim(Spells::ColossalStrikes, TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR);
                    _events.Repeat(12s);
                    break;
                default:
                    break;
            }
        }
    };

    // 1246621 - Едкая мокрота (каст): накладывает периодический урон 1246653 на поражённых игроков
    class spell_chimaerus_caustic_phlegm : public SpellScript
    {
        bool Validate(SpellInfo const* /*spellInfo*/) override
        {
            return ValidateSpellInfo({ Spells::CausticPhlegm });
        }

        void HandleDummy(SpellEffIndex /*effIndex*/) const
        {
            Unit* caster = GetCaster();
            Unit* target = GetHitUnit();
            if (!caster || !target)
                return;

            caster->CastSpell(target, Spells::CausticPhlegm, CastSpellExtraArgsInit{
                .TriggerFlags = TRIGGERED_IGNORE_CAST_IN_PROGRESS | TRIGGERED_DONT_REPORT_CAST_ERROR,
                .TriggeringSpell = GetSpell()
            });
        }

        void Register() override
        {
            OnEffectHitTarget += SpellEffectFn(spell_chimaerus_caustic_phlegm::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
        }
    };
}

void AddSC_boss_chimaerus()
{
    using namespace Scripts::QuelThalas::TheDreamrift::Chimaerus;

    RegisterDreamriftCreatureAI(boss_chimaerus);
    RegisterDreamriftCreatureAI(npc_dreamrift_swarming_shade);
    RegisterDreamriftCreatureAI(npc_dreamrift_haunting_essence);
    RegisterDreamriftCreatureAI(npc_dreamrift_colossal_horror);
    RegisterSpellScript(spell_chimaerus_caustic_phlegm);
}
