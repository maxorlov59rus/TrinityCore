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

#ifndef DEF_RETURN_TO_KARAZHAN_H_
#define DEF_RETURN_TO_KARAZHAN_H_

#include "CreatureAIImpl.h"

#define DataHeader "ReturnToKarazhan"
#define RTKScriptName "instance_return_to_karazhan"

constexpr uint32 EncounterCount = 9;

enum RTKDataTypes : uint8
{
    // Encounters
    DATA_OPERA_HALL = 0,
    DATA_MAIDEN_OF_VIRTUE_RTK,
    DATA_MOROES,
    DATA_ATTUMEN_THE_HUNTSMAN,
    DATA_MIDNIGHT,
    DATA_THE_CURATOR_RTK,
    DATA_SHADE_OF_MEDIVH,
    DATA_MANA_DEVOURER,
    DATA_VIZADUUM_THE_WATCHER,
    DATA_NIGHTBANE,
    DATA_TIMER_BONUS_BOSS,
    DATA_OPERA_HALL_INTRO,
    DATA_OPERA_HALL_SCENE,
    DATA_OPERA_HALL_WIKKET,
    DATA_OPERA_HALL_WESTFALL,
    DATA_OPERA_HALL_BEAUTIFUL_BEAST
};

enum RTKCreatureIds
{
    // Bosses
    BOSS_MAIDEN_OF_VIRTUE_RTK = 113971,
    BOSS_THE_CURATOR_RTK      = 114247,
    BOSS_MANA_DEVOURER        = 114252,
    NPC_ATTUMEN_THE_HUNTSMAN  = 114262,
    NPC_INTANGIBLE_PRESSENCE  = 114315,
    NPC_MOROES                = 114312,
    NPC_BARONESS_DOROTHEA     = 114316,
    NPC_LADY_CATRIONA         = 114317,
    NPC_BARON_RAFE            = 114318,
    NPC_LADY_KEIRA            = 114319,
    NPC_LORD_ROBIN            = 114320,
    NPC_LORD_CRISPIN          = 114321,
    NPC_NIELAS_ARAN           = 115426,
    NPC_NIGHTBANE             = 114895,
    NPC_THE_MONKEY_KING       = 115022,
    NPC_COGGLESTON            = 114328,
    NPC_LUMINORE              = 114329,
    NPC_BABBLET               = 114330,
    NPC_CAULDRONS             = 114522,
    NPC_MRRGRIA               = 114260,
    NPC_TOE_KNEE              = 114261,
    NPC_GANG_RUFFIAN          = 114265,
    NPC_SHORELINE_TIDESPEAKER = 114266,
    NPC_WASH_AWAY             = 114471,
    NPC_BELLA                 = 114545,
    NPC_BRUTE                 = 114551,
    NPC_WINGED_ASSISTANT      = 114324,
    NPC_ADEM                  = 114583,
    NPC_CRONE_BROOM           = 114486,
    NPC_THEATRE_SPOTLIGHT     = 18342
};

enum RTKGameObjectsIds
{
    GO_STRANGE_WALL        = 266508,
    GO_SUSPICIOUS_BOOKCASE = 266510,
    GO_MEDIVH_DOOR         = 266846
};

template <class AI, class T>
inline AI* GetReturnToKarazhanAI(T* obj)
{
    return GetInstanceAI<AI>(obj, RTKScriptName);
}

#define RegisterReturnToKarazhanCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetReturnToKarazhanAI)

#endif
