#pragma once
#include "Creature.h"
#include "InstanceScript.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"

#define BL_CAST_TANK(spellId) do { if (Unit* victim = me->GetVictim()) DoCast(victim, spellId); } while (0)
#define BL_CAST_SELF(spellId) DoCastSelf(spellId)
