/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */
#pragma once
#include "DragonflightCompat.h"
#include "CreatureAIImpl.h"
#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"

#define DF_CAST_TANK(spellId) do { if (Unit* victim = me->GetVictim()) DoCast(victim, spellId); } while (0)
#define DF_CAST_SELF(spellId) DoCastSelf(spellId)
