/*
 * This file is part of the Avrora Core Project.
 * Avrora AC Compatibility Layer - dispatch manager implementation.
 */

#include "AvroraAcCompat.h"

#include <algorithm>

namespace Avrora::Ac
{
AvroraAcScriptMgr& AvroraAcScriptMgr::Instance()
{
    static AvroraAcScriptMgr instance;
    return instance;
}

void AvroraAcScriptMgr::Register(AllCreatureScript* script) { _creatureScripts.push_back(script); }
void AvroraAcScriptMgr::Unregister(AllCreatureScript* script) { _creatureScripts.erase(std::remove(_creatureScripts.begin(), _creatureScripts.end(), script), _creatureScripts.end()); }
void AvroraAcScriptMgr::Register(AllMapScript* script) { _mapScripts.push_back(script); }
void AvroraAcScriptMgr::Unregister(AllMapScript* script) { _mapScripts.erase(std::remove(_mapScripts.begin(), _mapScripts.end(), script), _mapScripts.end()); }
void AvroraAcScriptMgr::Register(AllGameObjectScript* script) { _gameObjectScripts.push_back(script); }
void AvroraAcScriptMgr::Unregister(AllGameObjectScript* script) { _gameObjectScripts.erase(std::remove(_gameObjectScripts.begin(), _gameObjectScripts.end(), script), _gameObjectScripts.end()); }

void AvroraAcScriptMgr::OnCreatureAddWorld(Creature* creature, bool add)
{
    for (AllCreatureScript* script : _creatureScripts)
        script->OnCreatureAddWorld(creature, add);
}

void AvroraAcScriptMgr::OnCreatureRemoveWorld(Creature* creature)
{
    for (AllCreatureScript* script : _creatureScripts)
        script->OnCreatureRemoveWorld(creature);
}

void AvroraAcScriptMgr::OnBeforeCreatureSelectLevel(Creature* creature, uint8& newLevel, uint8 oldLevel)
{
    for (AllCreatureScript* script : _creatureScripts)
        script->OnBeforeCreatureSelectLevel(creature, newLevel, oldLevel);
}

void AvroraAcScriptMgr::OnCreatureSelectLevel(Creature* creature, uint8 newLevel)
{
    for (AllCreatureScript* script : _creatureScripts)
        script->OnCreatureSelectLevel(creature, newLevel);
}

void AvroraAcScriptMgr::OnAllCreatureUpdate(Creature* creature, uint32 diff)
{
    for (AllCreatureScript* script : _creatureScripts)
        script->OnAllCreatureUpdate(creature, diff);
}

void AvroraAcScriptMgr::OnPlayerEnterAll(Map* map, Player* player)
{
    for (AllMapScript* script : _mapScripts)
        script->OnPlayerEnterAll(map, player);
}

void AvroraAcScriptMgr::OnPlayerLeaveAll(Map* map, Player* player)
{
    for (AllMapScript* script : _mapScripts)
        script->OnPlayerLeaveAll(map, player);
}

void AvroraAcScriptMgr::OnGameObjectModifyHealth(GameObject* go, Unit* attacker, int32& damage, bool isPvP)
{
    for (AllGameObjectScript* script : _gameObjectScripts)
        script->OnGameObjectModifyHealth(go, attacker, damage, isPvP);
}
}
