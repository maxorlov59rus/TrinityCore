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

void AvroraAcScriptMgr::Register(GlobalScript* script) { _globalScripts.push_back(script); }
void AvroraAcScriptMgr::Unregister(GlobalScript* script) { _globalScripts.erase(std::remove(_globalScripts.begin(), _globalScripts.end(), script), _globalScripts.end()); }
void AvroraAcScriptMgr::Register(PlayerScript* script) { _playerScripts.push_back(script); }
void AvroraAcScriptMgr::Unregister(PlayerScript* script) { _playerScripts.erase(std::remove(_playerScripts.begin(), _playerScripts.end(), script), _playerScripts.end()); }
void AvroraAcScriptMgr::Register(UnitScript* script) { _unitScripts.push_back(script); }
void AvroraAcScriptMgr::Unregister(UnitScript* script) { _unitScripts.erase(std::remove(_unitScripts.begin(), _unitScripts.end(), script), _unitScripts.end()); }

void AvroraAcScriptMgr::OnPlayerEnterCombat(Player* player, Unit* enemy)
{
    for (PlayerScript* script : _playerScripts)
        script->OnPlayerEnterCombat(player, enemy);
}

void AvroraAcScriptMgr::OnPlayerLeaveCombat(Player* player)
{
    for (PlayerScript* script : _playerScripts)
        script->OnPlayerLeaveCombat(player);
}

void AvroraAcScriptMgr::OnPlayerBeforeLootMoney(Player* player, uint32& money)
{
    for (PlayerScript* script : _playerScripts)
        script->OnPlayerBeforeLootMoney(player, money);
}

void AvroraAcScriptMgr::OnAuraApply(Unit* unit, Aura* aura)
{
    for (UnitScript* script : _unitScripts)
        script->OnAuraApply(unit, aura);
}

void AvroraAcScriptMgr::OnAfterUpdateEncounterState(Map* map, uint32 type, uint32 creditEntry, Unit* source, uint8 difficulty, void const* encounters, uint32 dungeonCompleted, bool updated)
{
    for (GlobalScript* script : _globalScripts)
        script->OnAfterUpdateEncounterState(map, type, creditEntry, source, difficulty, encounters, dungeonCompleted, updated);
}
}
