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
#include "EventMap.h"
#include "Map.h"
#include "Player.h"
#include "QuestDef.h"
#include "SceneMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

namespace
{
constexpr uint32 NpcImperatus = 244088;
constexpr uint32 NpcLadyLiadrin = 241068;
constexpr uint32 NpcVoidbornIntruder = 241615;
constexpr uint32 NpcVoidRunedDisruptor = 244047;
constexpr uint32 NpcVoidmarkedBerserker = 241617;
constexpr uint32 NpcVoidswarmReserve = 259731;
constexpr uint32 NpcSunsEmber = 252627;
constexpr uint32 KillCreditBeginRitual = 241575;
constexpr uint32 KillCreditRitualDone = 241622;
constexpr uint32 QuestLightsLastStand = 86852;
constexpr uint32 ObjectiveVoidForcesRepelled = 465289;
constexpr uint32 ObjectiveEmpoweredBySunsEmber = 465382;
constexpr uint32 ObjectiveRitualDone = 460184;
constexpr uint32 ScenePackageTheSunwell = 4582;
constexpr Milliseconds RitualWaveInterval = 12s;
constexpr uint32 RitualWaveCount = 8;

struct RitualSpawnPoint { float X; float Y; };
constexpr RitualSpawnPoint RitualSpawnPoints[] =
{
    { 10986.0f, -4697.0f }, { 11032.0f, -4700.0f }, { 11061.0f, -4681.0f }, { 11085.0f, -4644.0f },
    { 11081.0f, -4573.0f }, { 11039.0f, -4536.0f }, { 10957.0f, -4524.0f }, { 10926.0f, -4536.0f },
    { 10901.0f, -4595.0f }, { 10899.0f, -4633.0f }, { 10914.0f, -4673.0f }, { 10944.0f, -4695.0f }
};

struct RitualWave
{
    uint8 Voidborn;
    uint8 Disruptor;
    uint8 Berserker;
    uint8 Reserve;
};

constexpr RitualWave RitualWaves[RitualWaveCount] =
{
    { 1, 1, 1, 5 }, { 2, 1, 1, 7 }, { 2, 1, 1, 7 }, { 2, 2, 1, 6 },
    { 2, 1, 1, 7 }, { 2, 2, 1, 6 }, { 2, 2, 1, 6 }, { 0, 0, 1, 6 }
};

// Confirmed on Warcraft Wiki (warcraft.wiki.gg/wiki/Imperatus):
// Null Seekers, Umbral Beam, Void Overflow.
constexpr uint32 SPELL_NULL_SEEKERS  = 1269990;
constexpr uint32 SPELL_UMBRAL_BEAM   = 1269936;
constexpr uint32 SPELL_VOID_OVERFLOW = 1270084;
}

enum ImperatusEvents : uint32
{
    EVENT_NULL_SEEKERS = 1,
    EVENT_UMBRAL_BEAM,
    EVENT_VOID_OVERFLOW
};

enum LiadrinRitualEvents : uint32
{
    EVENT_RITUAL_WAVE = 1
};

class boss_imperatus : public CreatureScript
{
public:
    boss_imperatus() : CreatureScript("boss_imperatus") { }

    struct boss_imperatusAI : public ScriptedAI
    {
        explicit boss_imperatusAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_NULL_SEEKERS, 8000ms);
            events.ScheduleEvent(EVENT_UMBRAL_BEAM, 12000ms);
            events.ScheduleEvent(EVENT_VOID_OVERFLOW, 16000ms);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Map* map = me->GetMap())
            {
                map->DoOnPlayers([](Player* player)
                {
                    if (player && player->GetQuestStatus(QuestLightsLastStand) == QUEST_STATUS_INCOMPLETE)
                    {
                        player->KilledMonsterCredit(NpcImperatus);
                        player->GetSceneMgr().PlaySceneByPackageId(ScenePackageTheSunwell, SceneFlag::PlayerNonInteractablePhased, nullptr);
                    }
                });
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = events.ExecuteEvent())
            {
                switch (eventId)
                {
                    case EVENT_NULL_SEEKERS:
                        DoCastSelf(SPELL_NULL_SEEKERS);
                        events.Repeat(16000ms);
                        break;
                    case EVENT_UMBRAL_BEAM:
                        DoCastVictim(SPELL_UMBRAL_BEAM);
                        events.Repeat(22000ms);
                        break;
                    case EVENT_VOID_OVERFLOW:
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                            DoCast(target, SPELL_VOID_OVERFLOW);
                        events.Repeat(26000ms);
                        break;
                    default:
                        break;
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_imperatusAI(creature);
    }
};

class npc_lady_liadrin_sunwell : public CreatureScript
{
public:
    npc_lady_liadrin_sunwell() : CreatureScript("npc_lady_liadrin_sunwell") { }

    struct npc_lady_liadrin_sunwellAI : public ScriptedAI
    {
        explicit npc_lady_liadrin_sunwellAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.Reset();
            _ritualStarted = false;
            _waveIndex = 0;
            _spawnCounter = 0;
        }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            QuestStatus const status = player->GetQuestStatus(QuestLightsLastStand);
            if (status != QUEST_STATUS_INCOMPLETE)
                player->PrepareQuestMenu(me->GetGUID());

            if (status == QUEST_STATUS_INCOMPLETE)
                AddGossipItemFor(player, GossipOptionNpc::None, "Ничто не пройдёт мимо меня!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            if (!player)
                return false;

            uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
            ClearGossipMenuFor(player);

            if (action == GOSSIP_ACTION_INFO_DEF + 1 && player->GetQuestStatus(QuestLightsLastStand) == QUEST_STATUS_INCOMPLETE)
            {
                player->KilledMonsterCredit(KillCreditBeginRitual);
                if (!_ritualStarted)
                {
                    _ritualStarted = true;
                    _waveIndex = 0;
                    _spawnCounter = 0;

                    if (Creature* ember = me->SummonCreature(NpcSunsEmber,
                        Position(me->GetPositionX() + 8.0f, me->GetPositionY() + 6.0f, me->GetPositionZ(), 0.0f),
                        TEMPSUMMON_MANUAL_DESPAWN))
                        ember->SetFaction(35);

                    if (HasActiveRitualPlayers())
                    {
                        SpawnRitualWave(_waveIndex);
                        ++_waveIndex;
                    }

                    if (_waveIndex < RitualWaveCount)
                        events.ScheduleEvent(EVENT_RITUAL_WAVE, RitualWaveInterval);
                }
            }

            CloseGossipMenuFor(player);
            return true;
        }

        void UpdateAI(uint32 diff) override
        {
            if (!_ritualStarted)
                return;

            events.Update(diff);

            while (uint32 eventId = events.ExecuteEvent())
            {
                if (eventId != EVENT_RITUAL_WAVE)
                    continue;

                if (_waveIndex < RitualWaveCount && HasActiveRitualPlayers())
                {
                    SpawnRitualWave(_waveIndex);
                    ++_waveIndex;
                }

                if (_waveIndex < RitualWaveCount)
                    events.ScheduleEvent(EVENT_RITUAL_WAVE, RitualWaveInterval);
            }

            CreditRitualCompletion();
        }

    private:
        bool HasActiveRitualPlayers() const
        {
            bool active = false;
            if (Map* map = me->GetMap())
            {
                map->DoOnPlayers([&active](Player* player)
                {
                    if (!player || player->GetQuestStatus(QuestLightsLastStand) != QUEST_STATUS_INCOMPLETE)
                        return;
                    if (!player->IsQuestObjectiveComplete(QuestLightsLastStand, ObjectiveVoidForcesRepelled))
                        active = true;
                });
            }
            return active;
        }

        void SpawnRitualWave(uint32 waveIndex)
        {
            RitualWave const& wave = RitualWaves[waveIndex];
            uint32 const entries[4] = { NpcVoidbornIntruder, NpcVoidRunedDisruptor, NpcVoidmarkedBerserker, NpcVoidswarmReserve };
            uint8 const counts[4] = { wave.Voidborn, wave.Disruptor, wave.Berserker, wave.Reserve };

            for (uint32 type = 0; type < 4; ++type)
            {
                for (uint8 i = 0; i < counts[type]; ++i)
                {
                    RitualSpawnPoint const& point = RitualSpawnPoints[_spawnCounter % std::size(RitualSpawnPoints)];
                    ++_spawnCounter;

                    float z = me->GetMap()->GetHeight(me->GetPhaseShift(), point.X, point.Y, 5000.0f, true, 5000.0f);
                    if (z < -1000.0f || z > 1000.0f)
                        z = me->GetPositionZ();

                    if (Creature* summon = me->SummonCreature(entries[type], Position(point.X, point.Y, z, 0.0f), TEMPSUMMON_MANUAL_DESPAWN))
                    {
                        summon->SetFaction(16);
                        summon->SetReactState(REACT_AGGRESSIVE);
                    }
                }
            }
        }

        void CreditRitualCompletion()
        {
            if (Map* map = me->GetMap())
            {
                map->DoOnPlayers([](Player* player)
                {
                    if (!player || player->GetQuestStatus(QuestLightsLastStand) != QUEST_STATUS_INCOMPLETE)
                        return;
                    if (player->IsQuestObjectiveComplete(QuestLightsLastStand, ObjectiveVoidForcesRepelled) &&
                        !player->IsQuestObjectiveComplete(QuestLightsLastStand, ObjectiveRitualDone))
                        player->KilledMonsterCredit(KillCreditRitualDone);
                });
            }
        }

        EventMap events;
        bool _ritualStarted = false;
        uint32 _waveIndex = 0;
        uint32 _spawnCounter = 0;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_lady_liadrin_sunwellAI(creature);
    }
};

class npc_suns_ember : public CreatureScript
{
public:
    npc_suns_ember() : CreatureScript("npc_suns_ember") { }

    struct npc_suns_emberAI : public ScriptedAI
    {
        explicit npc_suns_emberAI(Creature* creature) : ScriptedAI(creature) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            if (player->GetQuestStatus(QuestLightsLastStand) == QUEST_STATUS_INCOMPLETE &&
                !player->IsQuestObjectiveComplete(QuestLightsLastStand, ObjectiveEmpoweredBySunsEmber))
                AddGossipItemFor(player, GossipOptionNpc::None, "Принять благословение Солнечного угля", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            if (!player)
                return false;

            uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
            ClearGossipMenuFor(player);

            if (action == GOSSIP_ACTION_INFO_DEF + 1 &&
                player->GetQuestStatus(QuestLightsLastStand) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(NpcSunsEmber);

            CloseGossipMenuFor(player);
            return true;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_suns_emberAI(creature);
    }
};

void AddSC_boss_imperatus()
{
    new boss_imperatus();
    new npc_lady_liadrin_sunwell();
    new npc_suns_ember();
}
