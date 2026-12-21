/*
 * This file is part of the Avrora Core Project.
 *
 * Avrora AC Compatibility Layer (ACL): AC-style script hooks for TrinityCore 12.x.
 * AC modules derive from these classes instead of the original AC bases, e.g.
 *   class MyScript : public Avrora::Ac::AllCreatureScript { ... };
 * Dispatch is performed by AvroraAcScriptMgr (call points are added in the core).
 */

#ifndef AVRORA_AC_COMPAT_H
#define AVRORA_AC_COMPAT_H

#include "SharedDefines.h"
#include "ScriptMgr.h"

#include <vector>

class Aura;
class Creature;
class GameObject;
class Map;
class Player;
class Unit;

namespace Avrora::Ac
{
class AllCreatureScript;
class AllMapScript;
class AllGameObjectScript;
class GlobalScript;
class PlayerScript;
class UnitScript;

class AvroraAcScriptMgr
{
public:
    static AvroraAcScriptMgr& Instance();

    void Register(AllCreatureScript* script);
    void Unregister(AllCreatureScript* script);
    void Register(AllMapScript* script);
    void Unregister(AllMapScript* script);
    void Register(AllGameObjectScript* script);
    void Unregister(AllGameObjectScript* script);
    void Register(GlobalScript* script);
    void Unregister(GlobalScript* script);
    void Register(PlayerScript* script);
    void Unregister(PlayerScript* script);
    void Register(UnitScript* script);
    void Unregister(UnitScript* script);

    // Core hook dispatch points
    void OnCreatureAddWorld(Creature* creature, bool add);
    void OnCreatureRemoveWorld(Creature* creature);
    void OnBeforeCreatureSelectLevel(Creature* creature, uint8& newLevel, uint8 oldLevel);
    void OnCreatureSelectLevel(Creature* creature, uint8 newLevel);
    void OnAllCreatureUpdate(Creature* creature, uint32 diff);
    void OnPlayerEnterAll(Map* map, Player* player);
    void OnPlayerLeaveAll(Map* map, Player* player);
    void OnGameObjectModifyHealth(GameObject* go, Unit* attacker, int32& damage, bool isPvP);
    void OnPlayerEnterCombat(Player* player, Unit* enemy);
    void OnPlayerLeaveCombat(Player* player);
    void OnPlayerBeforeLootMoney(Player* player, uint32& money);
    void OnAuraApply(Unit* unit, Aura* aura);
    void OnAfterUpdateEncounterState(Map* map, uint32 type, uint32 creditEntry, Unit* source, uint8 difficulty, void const* encounters, uint32 dungeonCompleted, bool updated);

private:
    AvroraAcScriptMgr() = default;

    std::vector<AllCreatureScript*> _creatureScripts;
    std::vector<AllMapScript*> _mapScripts;
    std::vector<AllGameObjectScript*> _gameObjectScripts;
    std::vector<GlobalScript*> _globalScripts;
    std::vector<PlayerScript*> _playerScripts;
    std::vector<UnitScript*> _unitScripts;
};

class AllCreatureScript
{
    friend class AvroraAcScriptMgr;
public:
    AllCreatureScript() { AvroraAcScriptMgr::Instance().Register(this); }
    virtual ~AllCreatureScript() { AvroraAcScriptMgr::Instance().Unregister(this); }

    virtual void OnCreatureAddWorld(Creature* /*creature*/, bool /*add*/) { }
    virtual void OnCreatureRemoveWorld(Creature* /*creature*/) { }
    virtual void OnBeforeCreatureSelectLevel(Creature* /*creature*/, uint8& /*newLevel*/, uint8 /*oldLevel*/) { }
    virtual void OnCreatureSelectLevel(Creature* /*creature*/, uint8 /*newLevel*/) { }
    virtual void OnAllCreatureUpdate(Creature* /*creature*/, uint32 /*diff*/) { }
};

class AllMapScript
{
    friend class AvroraAcScriptMgr;
public:
    AllMapScript() { AvroraAcScriptMgr::Instance().Register(this); }
    virtual ~AllMapScript() { AvroraAcScriptMgr::Instance().Unregister(this); }

    virtual void OnPlayerEnterAll(Map* /*map*/, Player* /*player*/) { }
    virtual void OnPlayerLeaveAll(Map* /*map*/, Player* /*player*/) { }
};

class AllGameObjectScript
{
    friend class AvroraAcScriptMgr;
public:
    AllGameObjectScript() { AvroraAcScriptMgr::Instance().Register(this); }
    virtual ~AllGameObjectScript() { AvroraAcScriptMgr::Instance().Unregister(this); }

    virtual void OnGameObjectModifyHealth(GameObject* /*go*/, Unit* /*attacker*/, int32& /*damage*/, bool /*isPvP*/) { }
};

// AC WorldScript: bridges TC WorldScript::OnConfigLoad to AC OnBeforeConfigLoad/OnAfterConfigLoad
class WorldScript : public ::WorldScript
{
public:
    explicit WorldScript(char const* name) noexcept : ::WorldScript(name) { }

    virtual void OnBeforeConfigLoad(bool /*reload*/) { }
    virtual void OnAfterConfigLoad(bool reload) { OnConfigLoad(reload); }

    void OnConfigLoad(bool reload) override
    {
        OnBeforeConfigLoad(reload);
        OnAfterConfigLoad(reload);
    }
};

// AC PlayerScript: bridges TC PlayerScript hooks to AC-named hooks.
// Hooks without a TC 12.x counterpart (OnPlayerBeforeLootMoney, OnPlayerEnterCombat,
// OnPlayerLeaveCombat) are declared here and require core call points.
class PlayerScript : public ::PlayerScript
{
public:
    explicit PlayerScript(char const* name) : ::PlayerScript(name) { AvroraAcScriptMgr::Instance().Register(this); }
    ~PlayerScript() override { AvroraAcScriptMgr::Instance().Unregister(this); }

    virtual void OnPlayerLogin(Player* /*player*/) { }
    virtual void OnPlayerLevelChanged(Player* /*player*/, uint8 /*oldLevel*/) { }
    virtual void OnPlayerGiveXP(Player* /*player*/, uint32& /*amount*/, Unit* /*victim*/, uint8 /*level*/) { }
    virtual void OnPlayerEnterCombat(Player* /*player*/, Unit* /*enemy*/) { }
    virtual void OnPlayerLeaveCombat(Player* /*player*/) { }
    virtual void OnPlayerBeforeLootMoney(Player* /*player*/, uint32& /*money*/) { }

    void OnLogin(Player* player, bool /*firstLogin*/) override { OnPlayerLogin(player); }
    void OnLevelChanged(Player* player, uint8 oldLevel) override { OnPlayerLevelChanged(player, oldLevel); }
    void OnGiveXP(Player* player, uint32& amount, Unit* victim) override { OnPlayerGiveXP(player, amount, victim, 0); }
};

// AC UnitScript: adds AC-only OnAuraApply hook (core call point required in Unit::AddAura)
class UnitScript : public ::UnitScript
{
public:
    explicit UnitScript(char const* name) : ::UnitScript(name) { AvroraAcScriptMgr::Instance().Register(this); }
    ~UnitScript() override { AvroraAcScriptMgr::Instance().Unregister(this); }

    virtual void OnAuraApply(Unit* /*unit*/, Aura* /*aura*/) { }
};

// AC GlobalScript: encounter state hook (core call point required)
class GlobalScript
{
public:
    GlobalScript() { AvroraAcScriptMgr::Instance().Register(this); }
    virtual ~GlobalScript() { AvroraAcScriptMgr::Instance().Unregister(this); }
    virtual void OnAfterUpdateEncounterState(Map* /*map*/, uint32 /*type*/, uint32 /*creditEntry*/, Unit* /*source*/, uint8 /*difficulty*/, void const* /*encounters*/, uint32 /*dungeonCompleted*/, bool /*updated*/) { }
};
}

#endif
