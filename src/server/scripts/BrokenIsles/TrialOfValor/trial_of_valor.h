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

#ifndef DEF_AZURE_VAULT_H_
#define DEF_AZURE_VAULT_H_

#include "CreatureAIImpl.h"

#define DataHeader "TrialOfValor"
#define TOVScriptName "instance_trial_of_valor"

uint32 const EncounterCount = 3;

enum TOVDataTypes
{
    // Encounters
    DATA_ODYN                       = 0,
    DATA_GUARM,
    DATA_HELYA,
};

enum TOVCreatureIds
{
    // Bosses
    BOSS_ODYN                       = 114263,
    BOSS_GUARM                      = 114323,
    BOSS_HELYA                      = 114537,
};

enum TOVGameObjectIds
{
    GO_GUARM_BOSS_DOOR_ENTRANCE     = 266532,
    GO_GUARM_BOSS_DOOR_EXIT         = 266533,
};

enum TOVDataMiscIds
{
    ODYN_ODYN_INTRO_EVENT       = 1,
    ODYN_ODYN_EVENT_COMPLETE_1,
    ODYN_ODYN_EVENT_COMPLETE_2,
    ODYN_ODYN_EVADE_COMPLETE,
    ODYN_ODYN_RUNES_ACTIVATED,
    ODYN_ODYN_RUNES_DEACTIVATED,
    ODYN_ODYN_TEST_OF_AGES,
    ODYN_ODYN_DEACTIVATED_BLUE_RUNE,
    ODYN_ODYN_DEACTIVATED_PURPLE_RUNE,
    ODYN_ODYN_DEACTIVATED_YELLOW_RUNE,
    ODYN_ODYN_DEACTIVATED_ORANGE_RUNE,
    ODYN_ODYN_DEACTIVATED_GREEN_RUNE,
};

namespace Data
{
    namespace BossIDs
    {
        constexpr uint32 OdynID  = DATA_ODYN;
        constexpr uint32 GarmID  = DATA_GUARM;
        constexpr uint32 HelyaID = DATA_HELYA;
    }

    namespace Creatures
    {
        constexpr uint32 Guarm                       = 114323;
        constexpr uint32 Helya                       = 114537;
        constexpr uint32 Odyn                        = 114263;
        constexpr uint32 Hymdall                     = 114361;
        constexpr uint32 Hyrja                       = 114360;
        constexpr uint32 ValarjarRunebearer          = 114996;
        constexpr uint32 DancingBlade                = 114560;
        constexpr uint32 AncientBonethrall           = 114547;
        constexpr uint32 DarkSeraph                  = 114922;
        constexpr uint32 KvaldirTideWitch            = 114813;
        constexpr uint32 KvaldirReefcaller           = 114539;
        constexpr uint32 DeepbrineMonstrosity        = 114932;
        constexpr uint32 RotsoulGiant                = 114548;
        constexpr uint32 KvaldirCoralMaiden          = 114811;
        constexpr uint32 GrippingTentacle            = 114900;
        constexpr uint32 OrbOfCorruption             = 114523;
        constexpr uint32 OrbOfCorrosion              = 114566;
        constexpr uint32 NightWatchMariner           = 114812;
        constexpr uint32 StrikingTentacle            = 114881;
        constexpr uint32 DecayingMinion              = 114568;
        constexpr uint32 KvaldirLongboat             = 92673;
        constexpr uint32 Grimelord                   = 114709;
        constexpr uint32 HelarjarMistwatcher         = 116335;
        constexpr uint32 GuarmPassenger1             = 114341;
        constexpr uint32 GuarmPassenger2             = 114343;
        constexpr uint32 GuarmPassenger3             = 114344;
        constexpr uint32 RagingTempest               = 114562;
    }

    namespace DataMisc
    {
        constexpr uint32 OdynIntroEvent             = ODYN_ODYN_INTRO_EVENT;
        constexpr uint32 OdynEventComplete1         = ODYN_ODYN_EVENT_COMPLETE_1;
        constexpr uint32 OdynEventComplete2         = ODYN_ODYN_EVENT_COMPLETE_2;
        constexpr uint32 OdynEvadeComplete          = ODYN_ODYN_EVADE_COMPLETE;
        constexpr uint32 OdynRunesActivated         = ODYN_ODYN_RUNES_ACTIVATED;
        constexpr uint32 OdynRunesDeactivated       = ODYN_ODYN_RUNES_DEACTIVATED;
        constexpr uint32 OdynTestOfAges             = ODYN_ODYN_TEST_OF_AGES;
        constexpr uint32 OdynDeactivatedBlueRune    = ODYN_ODYN_DEACTIVATED_BLUE_RUNE;
        constexpr uint32 OdynDeactivatedPurpleRune  = ODYN_ODYN_DEACTIVATED_PURPLE_RUNE;
        constexpr uint32 OdynDeactivatedYellowRune  = ODYN_ODYN_DEACTIVATED_YELLOW_RUNE;
        constexpr uint32 OdynDeactivatedOrangeRune  = ODYN_ODYN_DEACTIVATED_ORANGE_RUNE;
        constexpr uint32 OdynDeactivatedGreenRune   = ODYN_ODYN_DEACTIVATED_GREEN_RUNE;
    }
}

template <class AI, class T>
inline AI* GetTrialOfValorAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TOVScriptName);
}

#define RegisterTrialOfValorCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTrialOfValorAI)

#endif
