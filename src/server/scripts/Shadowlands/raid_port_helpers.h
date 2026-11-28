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

// Compatibility shims used by the ported Ny'alotha / Castle Nathria scripts.
// The 9.x core exposed these as Unit/InstanceScript members; master (12.x) does not.
// They are intentionally local to these scripts and do not change src/server/game behaviour.

#ifndef TC_RAID_PORT_HELPERS_H
#define TC_RAID_PORT_HELPERS_H

#include "AreaTrigger.h"
#include "Creature.h"
#include "CreatureAI.h"
#include "EventMap.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "SceneMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"
#include "SpellInfo.h"
#include "SpellScript.h"
#include "TaskScheduler.h"
#include "Unit.h"

#include <array>
#include <cmath>
#include <string>
#include <unordered_map>
#include <utility>

// 9.x stored a TaskScheduler on every Unit. Master does not, so raid-port scripts
// share a GUID-keyed store updated once per world tick.
class RaidPortSchedulerStore
{
public:
    static RaidPortSchedulerStore& Instance()
    {
        static RaidPortSchedulerStore store;
        return store;
    }

    TaskScheduler& Get(Unit* unit)
    {
        return _schedulers[unit->GetGUID().ToString()];
    }

    void Update(uint32 diff)
    {
        for (auto& [guid, scheduler] : _schedulers)
            scheduler.Update(diff);
    }

private:
    std::unordered_map<std::string, TaskScheduler> _schedulers;
};

inline TaskScheduler& RaidPortSchedulerFor(Unit* unit)
{
    return RaidPortSchedulerStore::Instance().Get(unit);
}

// 9.x allowed CreatureAI::DoCastRandom() through a base pointer.
inline void RaidPortDoCastRandom(Creature* creature, uint32 spellId, float dist = 0.0f, bool playerOnly = false)
{
    if (!creature || !creature->AI())
        return;

    if (Unit* target = creature->AI()->SelectTarget(SelectTargetMethod::Random, 0, dist, playerOnly))
        creature->CastSpell(target, spellId, true);
}

class RaidPortSchedulerWorldScript : public WorldScript
{
public:
    RaidPortSchedulerWorldScript() : WorldScript("raid_port_scheduler_world_script") { }

    void OnUpdate(uint32 diff) override
    {
        RaidPortSchedulerStore::Instance().Update(diff);
    }
};

// 9.x Position helper used absolute orientation; master GetNearPosition() is relative.
inline Position RaidPortPositionWithOrientation(WorldObject* obj, float dist, float angle)
{
    Position pos = obj->GetPosition();
    pos.Relocate(pos.GetPositionX() + dist * std::cos(angle),
                 pos.GetPositionY() + dist * std::sin(angle),
                 pos.GetPositionZ(), pos.GetOrientation());
    return pos;
}

// 9.x AreaTrigger::SetDestination() moved the trigger along a spline; master uses
// spline offsets relative to the trigger and rotated by its orientation.
inline void RaidPortMoveAreaTriggerTo(AreaTrigger* at, Position const& destination, Milliseconds duration)
{
    if (!at)
        return;

    float dx = destination.GetPositionX() - at->GetPositionX();
    float dy = destination.GetPositionY() - at->GetPositionY();
    float dz = destination.GetPositionZ() - at->GetPositionZ();
    float orientation = at->GetOrientation();
    float cosO = std::cos(orientation);
    float sinO = std::sin(orientation);

    std::array<Position, 2> offsets =
    {
        Position(0.0f, 0.0f, 0.0f),
        Position(dx * cosO + dy * sinO, -dx * sinO + dy * cosO, dz)
    };
    at->InitSplineOffsets(offsets, duration.count() / 1000.0f, true);
}

// 9.x allowed RegisterAuraScript(); master requires a complementary spell script type.
class RaidPortNoSpellScript : public SpellScript
{
public:
    void Register() override { }
};

// Give every aura-only loader its own name: ScriptMgr rejects duplicate script names.
#define RegisterRaidPortAuraScript(auraScript) \
    RegisterSpellAndAuraScriptPairWithArgs(RaidPortNoSpellScript, auraScript, #auraScript)

#define DespawnCreaturesInArea(entry, range) \
    do { \
        std::list<Creature*> _raidPortCreatures; \
        me->GetCreatureListWithEntryInGrid(_raidPortCreatures, (entry), (range)); \
        for (Creature* _raidPortCreature : _raidPortCreatures) \
            _raidPortCreature->DespawnOrUnsummon(); \
    } while (0)

#define DoModifyPlayerCurrencies(currencyId, amount) \
    do { \
        if (Map* _raidPortMap = me->GetMap()) \
            for (auto const& _raidPortRef : _raidPortMap->GetPlayers()) \
                if (Player* _raidPortPlayer = _raidPortRef.GetSource()) \
                    _raidPortPlayer->ModifyCurrency((currencyId), (amount)); \
    } while (0)

#define DoNearTeleportPlayers(pos) \
    do { \
        if (Map* _raidPortMap = me->GetMap()) \
            for (auto const& _raidPortRef : _raidPortMap->GetPlayers()) \
                if (Player* _raidPortPlayer = _raidPortRef.GetSource()) \
                    _raidPortPlayer->NearTeleportTo((pos), false); \
    } while (0)

#define VALIDATE_CASTER() \
    Unit* caster = at->GetCaster(); \
    if (!caster) \
        return;

// 9.x target selector for targets standing behind the caller.
class RaidPortBehindTargetSelector
{
public:
    explicit RaidPortBehindTargetSelector(Unit* owner) : _owner(owner) { }

    bool operator()(Unit const* target) const
    {
        if (!_owner || !target)
            return false;

        float angle = std::abs(Position::NormalizeOrientation(target->GetAbsoluteAngle(_owner) - _owner->GetOrientation()));
        return angle > 2.0f && angle < 4.3f;
    }

private:
    Unit* _owner;
};

#define BehindTargetSelector(owner) RaidPortBehindTargetSelector(owner)

#define DoKillPlayersWithAura(spellId) \
    do { \
        if (Map* _raidPortMap = me->GetMap()) \
            for (auto const& _raidPortRef : _raidPortMap->GetPlayers()) \
                if (Player* _raidPortPlayer = _raidPortRef.GetSource()) \
                    if (_raidPortPlayer->HasAura((spellId))) \
                        Unit::Kill(_raidPortPlayer, _raidPortPlayer, true, true); \
    } while (0)

#define DoPlayScenePackageIdOnPlayers(packageId) \
    do { \
        if (Map* _raidPortMap = me->GetMap()) \
            for (auto const& _raidPortRef : _raidPortMap->GetPlayers()) \
                if (Player* _raidPortPlayer = _raidPortRef.GetSource()) \
                    _raidPortPlayer->GetSceneMgr().PlaySceneByPackageId((packageId), static_cast<SceneFlag>(0)); \
    } while (0)

template <class Base>
class RaidPortAIBase : public Base
{
public:
    template <class... Args>
    explicit RaidPortAIBase(Args&&... args) : Base(std::forward<Args>(args)...) { }

protected:
    void RaidPortCompatibilityTick(uint32 /*diff*/)
    {
        // 9.x called OnSpellFinished when a cast ended. Master does not expose the hook,
        // so emulate it by detecting completion of the current generic cast.
        Spell* spell = this->me->GetCurrentSpell(CURRENT_GENERIC_SPELL);
        if (_raidPortCastingSpell)
        {
            if (!spell || spell->GetSpellInfo()->Id != _raidPortCastingSpell->Id)
            {
                SpellInfo const* finishedSpell = _raidPortCastingSpell;
                _raidPortCastingSpell = nullptr;
                OnSpellFinished(finishedSpell);
            }
        }
        if (spell)
            _raidPortCastingSpell = spell->GetSpellInfo();
    }

    void DoCastRandom(uint32 spellId, float dist = 0.0f, bool playerOnly = false)
    {
        if (Unit* target = this->SelectTarget(SelectTargetMethod::Random, 0, dist, playerOnly))
            this->DoCast(target, spellId);
    }

    virtual void OnSpellFinished(SpellInfo const* /*spellInfo*/) { }

    // 9.x used Unit* signatures, master uses WorldObject*. Keep the old scripts unchanged.
    void IsSummonedBy(WorldObject* summoner) override
    {
        if (Unit* unit = summoner->ToUnit())
            IsSummonedBy(unit);
    }

    virtual void IsSummonedBy(Unit* /*summoner*/) { }

    void SpellHit(WorldObject* caster, SpellInfo const* spellInfo) override
    {
        if (Unit* unit = caster->ToUnit())
            SpellHit(unit, spellInfo);
    }

    virtual void SpellHit(Unit* /*caster*/, SpellInfo const* /*spellInfo*/) { }

    void SpellHitTarget(WorldObject* target, SpellInfo const* spellInfo) override
    {
        if (Unit* unit = target->ToUnit())
            SpellHitTarget(unit, spellInfo);
    }

    virtual void SpellHitTarget(Unit* /*target*/, SpellInfo const* /*spellInfo*/) { }

    void DamageTaken(Unit* attacker, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        DamageTaken(attacker, damage);
    }

    virtual void DamageTaken(Unit* /*attacker*/, uint32& /*damage*/) { }

private:
    SpellInfo const* _raidPortCastingSpell = nullptr;
};

class RaidBossAI : public RaidPortAIBase<BossAI>
{
public:
    explicit RaidBossAI(Creature* creature, uint32 bossId) noexcept : RaidPortAIBase<BossAI>(creature, bossId) { }

    void UpdateAI(uint32 diff) override
    {
        BossAI::UpdateAI(diff);
        RaidPortCompatibilityTick(diff);
    }
};

class RaidScriptedAI : public RaidPortAIBase<ScriptedAI>
{
public:
    explicit RaidScriptedAI(Creature* creature) : RaidPortAIBase<ScriptedAI>(creature), instance(creature ? creature->GetInstanceScript() : nullptr) { }

    InstanceScript* const instance;
    EventMap events;

    void UpdateAI(uint32 diff) override
    {
        events.Update(diff);
        while (uint32 eventId = events.ExecuteEvent())
            ExecuteEvent(eventId);

        ScriptedAI::UpdateAI(diff);
        RaidPortCompatibilityTick(diff);
    }

    virtual void ExecuteEvent(uint32 /*eventId*/) { }
};

#endif // TC_RAID_PORT_HELPERS_H
