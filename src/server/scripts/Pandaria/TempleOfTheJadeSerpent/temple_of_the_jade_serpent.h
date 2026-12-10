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

#ifndef _Temple_Of_The_Jade_Serpent_h__
#define _Temple_Of_The_Jade_Serpent_h__

#include "CreatureAIImpl.h"

constexpr char const* DataHeader = "TJS";
constexpr char const* TJSScriptName = "instance_temple_of_the_jade_serpent";

constexpr uint32 const EncounterCount = 4;

enum TJSDataTypes
{
    DATA_WISE_MARI = 0,
    DATA_LIU_FLAMEHEART,
    DATA_LOREWALKER_STONESTEP,
    DATA_SHA_OF_DOUBT
};

enum TJSCreatureIds
{
    BOSS_WISE_MARI = 56448,
    BOSS_LIU_FLAMEHEART = 56732,
    BOSS_LOREWALKER_STONESTEP = 56843,
    BOSS_SHA_OF_DOUBT = 56439
};

template <class AI, class T>
inline AI* GetTempleOfTheJadeSerpentAI(T* obj)
{
    return GetInstanceAI<AI>(obj, TJSScriptName);
}

#define RegisterTempleOfTheJadeSerpentCreatureAI(ai_name) RegisterCreatureAIWithFactory(ai_name, GetTempleOfTheJadeSerpentAI)

#endif // _Temple_Of_The_Jade_Serpent_h__
