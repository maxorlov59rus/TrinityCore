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

#ifndef DEF_THE_DREAMRIFT_H_
#define DEF_THE_DREAMRIFT_H_

#include "CreatureAIImpl.h"

#define DRScriptName "instance_the_dreamrift"
#define DataHeader "TheDreamrift"

uint32 const EncounterCount = 1;

enum DreamriftDataTypes : uint32
{
    // Encounters
    DATA_CHIMAERUS = 0
};

enum DreamriftCreatureIds : uint32
{
    // Bosses
    BOSS_CHIMAERUS           = 256116,

    // Manifestations
    NPC_SWARMING_SHADE       = 257689,
    NPC_HAUNTING_ESSENCE     = 257690,
    NPC_COLOSSAL_HORROR      = 257691
};

template <class AI, class T>
inline AI* GetDreamriftAI(T* obj)
{
    return GetInstanceAI<AI>(obj, DRScriptName);
}

#define RegisterDreamriftCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetDreamriftAI)

#endif
