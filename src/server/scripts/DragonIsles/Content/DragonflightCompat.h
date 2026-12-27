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
#pragma once
#include "Creature.h"
#include "Player.h"
#include "GameObject.h"
#include "QuestDef.h"
#include "ObjectMgr.h"
#include "Conversation.h"
#include "MotionMaster.h"
#include "TaskScheduler.h"
#include "ScriptMgr.h"
#include "SpellAuras.h"
#include "ObjectAccessor.h"
#include "InstanceScript.h"
#include <tuple>
#include <type_traits>
#include "Map.h"
#include "AreaTrigger.h"
#include "BaseEntity.h"
#include <unordered_map>
#include <functional>
#include <vector>
#include <list>
#include <cmath>
#include <utility>
#include <chrono>

#ifndef DOOR_TYPE_PASSAGE
#define DOOR_TYPE_PASSAGE EncounterDoorBehavior::OpenWhenDone
#endif
#ifndef DOOR_TYPE_ROOM
#define DOOR_TYPE_ROOM EncounterDoorBehavior::OpenWhenNotDone
#endif
#ifndef DOOR_TYPE_BOSS
#define DOOR_TYPE_BOSS EncounterDoorBehavior::OpenWhenDone
#endif

constexpr uint32 AURA_OVERRIDE_POWER_COLOR_GREEN = 306944;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_PURPLE = 301659;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_PINK = 290273;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_LIGHT_BLUE = 292658;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_OCEAN = 241486;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_ORANGE = 315294;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_PURPLE2 = 245029;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_RAGE = 299970;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_DEMONIC = 301660;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_ENTROPIC = 306945;
constexpr uint32 AURA_OVERRIDE_POWER_COLOR_BROWN = 272627;

namespace DragonflightCompat
{
    inline int32 GetQuestObjectiveProgress(Player* player, uint32 questId, int32 storageIndex)
    {
        if (!player) return 0;
        Quest const* quest = sObjectMgr->GetQuestTemplate(questId);
        if (!quest) return 0;
        for (QuestObjective const& obj : quest->GetObjectives())
            if (obj.StorageIndex == storageIndex)
                return player->GetQuestObjectiveData(obj);
        return 0;
    }
    inline void PlayConversation(Player* player, uint32 conversationId)
    {
        if (!player) return;
        Conversation::CreateConversation(conversationId, player, *player, player->GetGUID(), nullptr, true);
    }
    inline std::unordered_map<WorldObject*, TaskScheduler>& SchedulerMap() { static std::unordered_map<WorldObject*, TaskScheduler> m; return m; }
    template<typename F>
    inline auto WrapTask(F&& fn)
    {
        using Decay = std::decay_t<F>;
        if constexpr (std::is_invocable_v<Decay&, TaskContext&> || std::is_invocable_v<Decay&, TaskContext&&>)
        {
            return std::forward<F>(fn);
        }
        else
        {
            return [f = Decay(std::forward<F>(fn))](TaskContext&) mutable { f(); };
        }
    }
    class SchedulerProxy
    {
    public:
        explicit SchedulerProxy(TaskScheduler& scheduler) : _scheduler(scheduler) { }
        void CancelAll() { _scheduler.CancelAll(); }
        template <typename... Args>
        SchedulerProxy& Schedule(Args&&... args)
        {
            static_assert(sizeof...(Args) >= 1, "Schedule requires at least a callable");
            SchedulePacked(std::make_index_sequence<sizeof...(Args) - 1>{}, std::forward_as_tuple(std::forward<Args>(args)...));
            return *this;
        }
    private:
        template <std::size_t... I, typename Tuple>
        void SchedulePacked(std::index_sequence<I...>, Tuple&& packed)
        {
            constexpr std::size_t last = sizeof...(I);
            auto&& t = packed;
            auto&& fn = std::get<last>(t);
            _scheduler.Schedule(std::get<I>(t)..., WrapTask(std::forward<decltype(fn)>(fn)));
        }
        TaskScheduler& _scheduler;
    };
    template<typename T> inline SchedulerProxy GetScheduler(T* obj) { return SchedulerProxy(SchedulerMap()[(WorldObject*)obj]); }
    template<typename T, typename F> inline void AddDelayedEvent(T* obj, uint32 ms, F&& fn) { GetScheduler(obj).Schedule(Milliseconds(ms), std::forward<F>(fn)); }
    inline void UpdateSchedulers(uint32 diff) { for (auto& kv : SchedulerMap()) kv.second.Update(diff); }
    template<typename... Args> inline void ForcedDespawn(Creature* c, uint32 ms = 0, Args&&...) { if (c) c->DespawnOrUnsummon(Milliseconds(ms)); }
    inline std::list<Creature*> FindNearestCreatures(WorldObject* obj, uint32 entry, float range) { std::list<Creature*> out; if (obj) obj->GetCreatureListWithEntryInGrid(out, entry, range); return out; }
    inline std::list<GameObject*> FindNearestGameObjects(WorldObject* obj, uint32 entry, float range) { std::list<GameObject*> out; if (obj) obj->GetGameObjectListWithEntryInGrid(out, entry, range); return out; }
    inline void DespawnCreaturesInArea(Creature* me, uint32 entry, float range) { if (!me) return; std::list<Creature*> list; me->GetCreatureListWithEntryInGrid(list, entry, range); for (Creature* c : list) if (c) c->DespawnOrUnsummon(); }
    inline void SetInCombatWithZone(Creature* c) { if (c && c->AI()) c->AI()->DoZoneInCombat(); }
    template<typename... Args> inline void DoCastRandom(Creature* me, uint32 spellId, Args&&...) { if (!me) return; if (Unit* t = me->GetVictim()) me->CastSpell(t, spellId, false); }
    inline Position GetPositionWithDistInOrientation(WorldObject* obj, float dist, float angle) { return obj ? obj->GetNearPosition(dist, angle) : Position(); }
    inline void GetPositionWithDistInFront(Creature* me, float dist, Position& out) { if (me) out = me->GetNearPosition(dist, 0.0f); }
    inline void MoveSmoothPath(MotionMaster* mm, uint32 id, Position const* path, uint32 size, bool, bool) { if (mm && path && size) mm->MovePoint(id, path[size-1]); }
    template<typename T> inline void MoveSmoothPath(MotionMaster* mm, uint32 id, T const* path, uint32 size, bool, bool) { if (mm && path && size) mm->MovePoint(id, Position(path[size-1].x, path[size-1].y, path[size-1].z)); }
    inline void MoveSmoothPath(MotionMaster* mm, uint32 id, Position const* path, uint32 size, bool walk)
    {
        MoveSmoothPath(mm, id, path, size, walk, false);
    }
    template<typename T> inline void MoveSmoothPath(MotionMaster* mm, uint32 id, T const* path, uint32 size, bool walk)
    {
        MoveSmoothPath(mm, id, path, size, walk, false);
    }
    inline void SetDestination(AreaTrigger* at, Position const& destination, uint32 timeMs)
    {
        if (!at || timeMs == 0)
            return;
        std::vector<G3D::Vector3> points;
        points.emplace_back(at->GetPositionX(), at->GetPositionY(), at->GetPositionZ());
        points.emplace_back(destination.GetPositionX(), destination.GetPositionY(), destination.GetPositionZ());
        at->InitSplines(points, static_cast<float>(timeMs) / 1000.0f, true);
    }
    inline void MoveCharge(MotionMaster* mm, Position const& pos, float speed, bool generatePath = true)
    {
        if (mm)
            mm->MoveCharge(0, pos, speed, {}, generatePath);
    }
    inline void MoveCharge(MotionMaster* mm, float x, float y, float z, float speed, uint32 id = 0, bool generatePath = false)
    {
        if (mm)
            mm->MoveCharge(id, Position(x, y, z), speed, {}, generatePath);
    }
    inline void ApplyDefaultBossImmuneMask(Creature*) { }
    inline void SendCovenantPreview(Player*, uint32)
    {
        // Covenant preview UI packet is not present in current TrinityCore.
    }
    inline void Speak(Creature* speaker, uint32 textId, uint32 soundId, Player* target)
    {
        if (!speaker)
            return;
        if (textId)
            speaker->Say(textId, target);
        if (soundId)
            speaker->PlayDirectSound(soundId, target);
    }
    inline void DoCastRandomFriendlyCreature(Creature* me, uint32 spellId, float range)
    {
        if (!me)
            return;
        std::vector<Creature*> candidates;
        std::list<Creature*> nearby;
        me->GetCreatureListWithEntryInGrid(nearby, 0, range);
        for (Creature* creature : nearby)
            if (creature && creature != me && creature->IsAlive() && me->IsFriendlyTo(creature))
                candidates.push_back(creature);
        if (candidates.empty())
            candidates.push_back(me);
        me->CastSpell(candidates[urand(0, static_cast<uint32>(candidates.size() - 1))], spellId, false);
    }
    inline std::list<Creature*> FindAllCreaturesInRange(WorldObject* obj, float range)
    {
        std::list<Creature*> out;
        if (obj) obj->GetCreatureListWithEntryInGrid(out, 0, range);
        return out;
    }
    inline std::list<AreaTrigger*> GetAreaTriggerListWithSpellIDInRange(WorldObject* obj, uint32 spellId, float range)
    {
        std::list<AreaTrigger*> out;
        if (!obj || !obj->GetMap()) return out;
        for (auto const& [spawnId, at] : obj->GetMap()->GetAreaTriggerBySpawnIdStore())
            if (at && at->GetSpellId() == spellId && obj->IsInDist(at, range))
                out.push_back(at);
        return out;
    }
    inline void DestroyForPlayer(Unit* target, Player* player)
    {
        if (target && player)
            static_cast<BaseEntity*>(target)->DestroyForPlayer(player);
    }
    inline void MoveJump(MotionMaster* mm, Position const& pos, float speedXY, float speedZ)
    {
        if (!mm) return;
        float height = speedZ > 0.0f ? (speedZ * speedZ) / (2.0f * 19.291105f) : 0.5f;
        mm->MoveJump(0, pos, speedXY, height, height);
    }
    inline void MoveJump(MotionMaster* mm, float x, float y, float z, float o, float speedXY, float speedZ)
    {
        MoveJump(mm, Position(x, y, z, o), speedXY, speedZ);
    }
    inline std::vector<std::function<void(Player*, uint32)>>& PlayerUpdaters()
    {
        static std::vector<std::function<void(Player*, uint32)>> updaters;
        return updaters;
    }
    inline void RegisterPlayerUpdater(std::function<void(Player*, uint32)> updater)
    {
        PlayerUpdaters().push_back(std::move(updater));
    }
    template<typename F>
    inline void DoOnPlayers(InstanceScript* script, F&& fn)
    {
        if (script && script->instance)
            script->instance->DoOnPlayers(std::forward<F>(fn));
    }
    inline void DoPlayConversation(InstanceScript* script, uint32 conversationId)
    {
        if (script && script->instance)
            script->instance->DoOnPlayers([conversationId](Player* player) { PlayConversation(player, conversationId); });
    }
    inline std::vector<AuraApplication*> GetTargetAuraApplications(Unit* target, uint32 spellId)
    {
        std::vector<AuraApplication*> result;
        if (!target)
            return result;
        auto range = target->GetAppliedAuras().equal_range(spellId);
        for (auto it = range.first; it != range.second; ++it)
            if (it->second)
                result.push_back(it->second);
        return result;
    }
    inline void SetBaseAttackSpell(Creature*, uint32)
    {
        // Attack spell behavior is handled by AI event schedules in the TrinityCore scripts.
    }
    class SchedulerWorldScript : public WorldScript
    {
    public:
        SchedulerWorldScript() : WorldScript("DragonflightCompatScheduler") { }
        void OnUpdate(uint32 diff) override
        {
            UpdateSchedulers(diff);
            for (auto&& [guid, player] : ObjectAccessor::GetPlayers())
                if (player)
                    for (auto& updater : PlayerUpdaters())
                        updater(player, diff);
        }
    };
}
