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

    // Core hook dispatch points
    void OnCreatureAddWorld(Creature* creature, bool add);
    void OnCreatureRemoveWorld(Creature* creature);
    void OnBeforeCreatureSelectLevel(Creature* creature, uint8& newLevel, uint8 oldLevel);
    void OnCreatureSelectLevel(Creature* creature, uint8 newLevel);
    void OnAllCreatureUpdate(Creature* creature, uint32 diff);
    void OnPlayerEnterAll(Map* map, Player* player);
    void OnPlayerLeaveAll(Map* map, Player* player);
    void OnGameObjectModifyHealth(GameObject* go, Unit* attacker, int32& damage, bool isPvP);

private:
    AvroraAcScriptMgr() = default;

    std::vector<AllCreatureScript*> _creatureScripts;
    std::vector<AllMapScript*> _mapScripts;
    std::vector<AllGameObjectScript*> _gameObjectScripts;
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
}

#endif
