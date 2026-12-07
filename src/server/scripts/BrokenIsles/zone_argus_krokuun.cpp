/* This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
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

#include "ScriptMgr.h"
#include "Player.h"
#include "SpellMgr.h"
#include "ScriptedGossip.h"
#include "ScriptedCreature.h"
#include "ScriptedEscortAI.h"
#include "ObjectMgr.h"
#include "ObjectAccessor.h"
#include "Log.h"
#include "Conversation.h"
#include "CreatureTextMgr.h"
#include "PhasingHandler.h"
#include "DB2Stores.h"

 // Zone 8574
enum
{
    ZONE_KROKUUN                = 8574,
    AREA_KROKUUN_VINDICAAR      = 8574,

    MAP_ARGUS                   = 1669,
    MAP_VINDICAAR               = 1750,
};

// 251924
class spell_garothi_obliterator_fiery_mortars : public SpellScript
{
    PrepareSpellScript(spell_garothi_obliterator_fiery_mortars);

    void HandleDummy(SpellEffIndex /* effIndex */)
    {
        GetCaster()->CastSpell(GetHitUnit(), uint32(GetEffectValue()), true);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_garothi_obliterator_fiery_mortars::HandleDummy, EFFECT_0, SPELL_EFFECT_DUMMY);
    }
};

#define GOSSIP_VEREESA_READY "I'm ready."
enum
{
    QUEST_A_THE_HAND_OF_FATE = 47221,
    QUEST_THE_DREAMWAY = 40644,
    SPELL_ASSIGN_DRUID_SPELL_BAR = 204543,
    QUEST_H_THE_HAND_OF_FATE = 47835,
    KILLED_MONSTER_CREDIT_THE_HAND_OF_FATE = 121751,

    QUEST_A_TWO_IF_BY_SEA = 47222,
    SPELL_TELEPORT_AZUREMYST_ISLE = 243270,
    QUEST_H_TWO_IF_BY_SEA = 47867,
    KILLED_MONSTER_CREDIT_TWO_IF_BY_SEA = 121787,

    QUEST_THE_VINDICAAR = 47224,
    QUEST_INTO_THE_NIGHT = 48440,
    SPELL_PLAY_MOVIE_TO_ARGUS = 243785,

    DB_PHASE_THE_VINDICAAR = 8655,
    DB_PHASE_AFTER_THE_VINDICAAR = 8657,

    NPC_VINDICATOR_BOROS = 121756, //??????
    NPC_ARATOR_THE_REDEEMER = 121755, //???????
    NPC_VEREESA_WINDRUNNER = 121754,///Alliance
    NPC_LADY_LIADRIN_122065 = 122065,///Horde

    NPC_ILLIDAN_STORMRAGE_120978 = 120978,
    NPC_ILLIDAN_STORMRAGE_126408 = 126408,
    NPC_PROPHET_VELEN_120977 = 120977, ///???? map in 1750
    NPC_GRAND_ARTIFICER_ROMUUL_121263 = 121263,
    NPC_LOTHRAXION_121261 = 121261,
    NPC_PROPHET_VELEN_126307 = 126307,///???? map in 1669 ????  ????
};

enum
{
    TALK_01 = 0,
    TALK_02 = 1,
    TALK_03 = 2,
    TALK_04 = 3,
    TALK_05 = 4,
    TALK_06 = 5,
    TALK_07 = 6,
    TALK_08 = 7,

    EVENT_TALK_01 = 1,
    EVENT_TALK_02 = 2,
    EVENT_TALK_03 = 3,
    EVENT_TALK_04 = 4,
    EVENT_TALK_05 = 5,
    EVENT_TALK_06 = 6,
    EVENT_TALK_07 = 7,
    EVENT_TALK_08 = 8,
    EVENT_TALK_09 = 9
};

enum
{
    SAY_EVENT = 0,
    SAY_EVENT_2 = 1,
    SAY_EVENT_3 = 2
};

/*********************************\
 ** ARGUS INTRO - ALLIANCE SIDE **
\*********************************/

struct npc_vereesa_windrunner_121754 : public ScriptedAI
{
    npc_vereesa_windrunner_121754(Creature* creature) : ScriptedAI(creature) { }

    bool Intr = false;
    uint32 checkTimer = 4000;

    void Reset() override
    {
        Intr = false;
        checkTimer = 4000;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        if (!player)
            return false;

        CloseGossipMenuFor(player);

        if (player->GetQuestStatus(QUEST_A_TWO_IF_BY_SEA) != QUEST_STATUS_NONE)
        {
            player->KilledMonsterCredit(KILLED_MONSTER_CREDIT_TWO_IF_BY_SEA);
            player->TeleportTo(MAP_VINDICAAR, -4235.34f, -11335.4f, 8.85f, 4.432787f);
        }

        return true;
    }

    void OnQuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() == QUEST_THE_DREAMWAY)
            player->RemoveAurasDueToSpell(SPELL_ASSIGN_DRUID_SPELL_BAR);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!who || !who->IsInWorld())
            return;

        if (!me->IsWithinDist(who, 15.0f, false))
            return;

        Player* player = who->GetCharmerOrOwnerPlayerOrPlayerItself();

        if (!player)
            return;

        if (player->GetQuestStatus(QUEST_A_THE_HAND_OF_FATE) != QUEST_STATUS_NONE)
        {
            if (!player->GetQuestObjectiveData(QUEST_A_THE_HAND_OF_FATE, 0))
            {
                if (!Intr)
                    Intr = true;

                player->KilledMonsterCredit(KILLED_MONSTER_CREDIT_THE_HAND_OF_FATE);
            }
        }
    }

    void UpdateAI(uint32 diff) override
    {
        if (checkTimer <= diff)
        {
            if (Intr)
            {
                Talk(SAY_EVENT);

                if (Creature* arator_the_redeemer = me->FindNearestCreature(NPC_ARATOR_THE_REDEEMER, me->GetVisibilityRange()))
                {
                    _scheduler.Schedule(4s, [arator_the_redeemer](TaskContext /*context*/)
                    {
                        arator_the_redeemer->AI()->Talk(SAY_EVENT);
                    });
                }

                if (Creature* vindicator_boros = me->FindNearestCreature(NPC_VINDICATOR_BOROS, me->GetVisibilityRange()))
                {
                    _scheduler.Schedule(5s, [vindicator_boros](TaskContext /*context*/)
                    {
                        vindicator_boros->AI()->Talk(SAY_EVENT);
                    });
                }

                Intr = false;
            }
            checkTimer = 4000;
        }
        else
            checkTimer -= diff;

        _scheduler.Update(diff);
    }

private:
    TaskScheduler _scheduler;
};

enum QuestLightsExodus
{
    QUEST_LIGHTS_EXODUS = 47223,

    EVENT_STEP_01 = 1,
    EVENT_STEP_02 = 2,
    EVENT_STEP_03 = 3,
    EVENT_STEP_04 = 4,
    EVENT_STEP_05 = 5,
    EVENT_STEP_06 = 6,

    ACTION_START_ANIMATION = 1,

    SAY_BOROS_TEXT_01 = 1,
};

struct npc_vindicator_boros_121756 : public EscortAI
{
    npc_vindicator_boros_121756(Creature* creature) : EscortAI(creature) { }

    void Reset() override
    {
        events.Reset();
        _playerGUID = ObjectGuid::Empty;
        EscortAI::Reset();
    }

    void DoAction(int32 action) override
    {
        if (action == ACTION_START_ANIMATION)
            events.ScheduleEvent(EVENT_STEP_01, 1s);
    }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_LIGHTS_EXODUS)
        {
            _playerGUID = player->GetGUID();
            DoAction(ACTION_START_ANIMATION);
        }
    }

    void WaypointReached(uint32 point, uint32 /*pathId*/) override
    {
        if (point == 5)
            events.ScheduleEvent(EVENT_STEP_04, 1s);
    }

    void UpdateAI(uint32 diff) override
    {
        EscortAI::UpdateAI(diff);

        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_STEP_01:
                    if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGUID))
                        me->SetFacingToObject(player);
                    events.ScheduleEvent(EVENT_STEP_02, 3s);
                    break;
                case EVENT_STEP_02:
                    Talk(SAY_BOROS_TEXT_01);
                    events.ScheduleEvent(EVENT_STEP_03, 2s);
                    break;
                case EVENT_STEP_03:
                    AddWaypoint(1, -4242.758301f, -11345.727539f, 8.943564f, 0.f);
                    AddWaypoint(2, -4247.899902f, -11348.519742f, 10.034762f, 0.f);
                    AddWaypoint(3, -4258.516602f, -11349.978516f, 4.728858f, 0.f);
                    AddWaypoint(4, -4264.603027f, -11354.836914f, 4.856225f, 0.f);
                    AddWaypoint(5, -4261.898926f, -11360.919922f, 5.132911f, 0.f);

                    Start(false, _playerGUID, nullptr, false, false);
                    break;
                case EVENT_STEP_04:
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap events;
    ObjectGuid _playerGUID;
};

struct npc_lady_liadrin_122065 : public ScriptedAI
{
    npc_lady_liadrin_122065(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        m_playerGUID = ObjectGuid::Empty;
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 /*gossipListId*/) override
    {
        CloseGossipMenuFor(player);

        if (player->GetQuestStatus(QUEST_H_TWO_IF_BY_SEA) != QUEST_STATUS_NONE)
        {
            player->KilledMonsterCredit(KILLED_MONSTER_CREDIT_TWO_IF_BY_SEA);
            player->TeleportTo(MAP_VINDICAAR, -4295.41f, -11368.2f, 10.64f, 5.764124f);///SMSG_CUSTOM_LOAD_SCREEN TeleportSpellID: 247215 LoadingScreenID: 1377
        }

        return true;
    }

    void AddPlayer()
    {
        if (!HasPlayer(m_playerGUID))
            pList.insert(m_playerGUID);
    }

    bool HasPlayer(ObjectGuid guid)
    {
        return (pList.find(guid) != pList.end());
    }

    void RemovePlayer()
    {
        if (HasPlayer(m_playerGUID))
            pList.erase(m_playerGUID);
        m_playerGUID = ObjectGuid::Empty;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!who || !who->IsInWorld())
            return;

        if (!me->IsWithinDist(who, 15.0f, false))
        {
            RemovePlayer();
            return;
        }

        Player* player = who->GetCharmerOrOwnerPlayerOrPlayerItself();

        if (!player)
            return;

        if (!HasPlayer(player->GetGUID()) && (player->GetQuestStatus(QUEST_H_THE_HAND_OF_FATE) != QUEST_STATUS_NONE) && !player->GetQuestObjectiveData(QUEST_H_THE_HAND_OF_FATE, 0))
        {
            m_playerGUID = player->GetGUID();
            AddPlayer();
            Conversation::CreateConversation(5335, player, player->GetPosition(), { player->GetGUID() });
            player->KilledMonsterCredit(KILLED_MONSTER_CREDIT_THE_HAND_OF_FATE); // QUEST_THE_HAND_OF_FATE storageIndex 0 KillCredit

            if (Creature* boros = me->FindNearestCreature(NPC_VINDICATOR_BOROS, 15.0f))
                boros->AI()->Talk(1);

            _scheduler.Schedule(3s, 4s, [this](TaskContext /*context*/)
            {
                me->AI()->Talk(0);
            });

            _scheduler.Schedule(5s, 6s, [this](TaskContext /*context*/)
            {
                me->AI()->Talk(1);
            });

            m_playerGUID = ObjectGuid::Empty;
        }
    }

private:
    TaskScheduler _scheduler;
    std::set<ObjectGuid> pList;
    ObjectGuid   m_playerGUID;
};

// npc_lightforged_beacon_122045
struct npc_lightforged_beacon_122045 : public ScriptedAI
{
    npc_lightforged_beacon_122045(Creature* creature) : ScriptedAI(creature) { }

    void OnSpellClick(Unit* who, bool /*spellClickHandled*/) override
    {
        if (!who || !who->IsInWorld())
            return;

        Player* player = who->GetCharmerOrOwnerPlayerOrPlayerItself();

        if (!player || player->IsBeingTeleported())
            return;

        player->KilledMonsterCredit(120981);
        player->TeleportTo(MAP_VINDICAAR, -3961.16f, -11977.3f, 158.64f, 2.645221f);
    }
};

enum
{
    MOVIE_TO_ARGUS = 678,
    SPELL_TO_ARGUS = 241454,
};

class play_to_argus_cast_to_argus : public PlayerScript
{
public:
    play_to_argus_cast_to_argus() : PlayerScript("play_to_argus_cast_to_argus") { }

    void OnMovieComplete(Player* player, uint32 movieId) override
    {
        if (movieId == MOVIE_TO_ARGUS)
        {
            player->CastSpell(player, SPELL_TO_ARGUS, true);
            player->TeleportTo(MAP_ARGUS, 459.02f, 1450.02f, 757.57f, 0.4366814f);
        }
    }
};

enum {
    CONVERSATION_NEAR_TO_VELEN = 5063,
    CONVERSATION_ACCEPT_INTO_THE_NIGHT = 5711,
    MENU_ID_TO_ARGUS = 21013,
    OPTION_ID_TO_ARGUS = 0,
    NPC_TEXT_TO_ARGUS = 31708,
};

// npc_prophet_velen_120977
struct npc_prophet_velen_120977 : public ScriptedAI
{
    npc_prophet_velen_120977(Creature* creature) : ScriptedAI(creature) { Initialize(); }

    bool OnGossipHello(Player* player) override
    {
        TC_LOG_ERROR("server.worldserver", "OnGossipHello ");
        if (player->GetQuestStatus(QUEST_LIGHTS_EXODUS) == QUEST_STATUS_COMPLETE)
        {
            if (me->IsQuestGiver())
                player->PrepareQuestMenu(me->GetGUID());
            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        }
        else if (player->GetMapId() == MAP_VINDICAAR && (player->GetQuestStatus(QUEST_INTO_THE_NIGHT) == QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(QUEST_INTO_THE_NIGHT) == QUEST_STATUS_COMPLETE || player->GetQuestStatus(QUEST_INTO_THE_NIGHT) == QUEST_STATUS_REWARDED))
        {
            ClearGossipMenuFor(player);
            AddGossipItemFor(player, GossipOptionNpc::None, GOSSIP_VEREESA_READY, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            SendGossipMenuFor(player, NPC_TEXT_TO_ARGUS, me->GetGUID());
        }
        else
        {
            if (me->IsQuestGiver())
                player->PrepareQuestMenu(me->GetGUID());
            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
        }

        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 action) override
    {
        if (!player)
            return false;

        switch (action)
        {
            case GOSSIP_ACTION_INFO_DEF + 1:
                CloseGossipMenuFor(player);
                player->CastSpell(player, SPELL_PLAY_MOVIE_TO_ARGUS, true);
                break;
            default:
                break;
        }

        return true;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!who || !who->IsInWorld())
            return;

        if (!me->IsWithinDist(who, me->GetVisibilityRange(), false))
            return;

        Player* player = who->GetCharmerOrOwnerPlayerOrPlayerItself();

        if (!player)
            return;

        if (player->GetQuestStatus(QUEST_LIGHTS_EXODUS) != QUEST_STATUS_NONE)
        {
            if (!Intr)
            {
                Intr = true;
                Conversation::CreateConversation(CONVERSATION_NEAR_TO_VELEN, player, *player, { player->GetGUID() });
            }

            if (!NearIntr)
            {
                events.Reset();
                events.ScheduleEvent(EVENT_TALK_01, 2s);
            }
        }

        if (player->GetQuestStatus(QUEST_THE_VINDICAAR) != QUEST_STATUS_NONE)
        {
            if (!NearIntr3)
            {
                NearIntr3 = true;
                events.Reset();
                events.ScheduleEvent(EVENT_TALK_07, 1s);
            }
        }

        if (player->GetQuestStatus(QUEST_INTO_THE_NIGHT) != QUEST_STATUS_NONE)
        {
            if (!NearIntr2)
            {
                Conversation::CreateConversation(CONVERSATION_ACCEPT_INTO_THE_NIGHT, player, *player, { player->GetGUID() });
                NearIntr2 = true;
                events.Reset();
                events.ScheduleEvent(EVENT_TALK_09, 1s);
            }
        }
    }

    void DoAction(int32 param) override
    {
        if (param == EVENT_TALK_04)
            events.ScheduleEvent(EVENT_TALK_04, 1s);
    }

    void OnQuestAccept(Player* /*player*/, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_THE_VINDICAAR)
        {
            events.Reset();
            events.ScheduleEvent(EVENT_TALK_03, 1s);
        }
        else if (quest->GetQuestId() == QUEST_INTO_THE_NIGHT)
        {
            events.Reset();
            events.ScheduleEvent(EVENT_TALK_08, 1s);
        }
    }

    void Initialize()
    {
        events.Reset();
        Intr = false;
        NearIntr = false;
        NearIntr2 = false;
        NearIntr3 = false;
    }

    void UpdateAI(uint32 diff) override
    {
        ScriptedAI::UpdateAI(diff);
        events.Update(diff);
        _scheduler.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TALK_01:
                    TC_LOG_ERROR("server.worldserver", "EVENT_TALK_01");
                    //ILLIDAN SAY
                    if (Creature* illidan_stormrage = me->FindNearestCreature(NPC_ILLIDAN_STORMRAGE_120978, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(1s, 2s, [illidan_stormrage](TaskContext /*context*/)
                        {
                            illidan_stormrage->AI()->Talk(TALK_01);
                        });
                    }
                    events.ScheduleEvent(EVENT_TALK_02, 3s);
                    break;
                case EVENT_TALK_02:
                    Talk(TALK_01);
                    break;
                case EVENT_TALK_03:
                    Talk(TALK_02);
                    break;
                case EVENT_TALK_04:
                    Talk(TALK_03);
                    events.ScheduleEvent(EVENT_TALK_05, 8s);
                    break;
                case EVENT_TALK_05:
                    Talk(TALK_04);
                    PhasingHandler::AddPhase(me, DB_PHASE_AFTER_THE_VINDICAAR, true);
                    events.ScheduleEvent(EVENT_TALK_06, 3s);
                    break;
                case EVENT_TALK_06:
                    Talk(TALK_05);
                    PhasingHandler::RemovePhase(me, DB_PHASE_AFTER_THE_VINDICAAR, true);
                    break;
                case EVENT_TALK_07:
                    if (Creature* lothraxion = me->FindNearestCreature(NPC_LOTHRAXION_121261, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(1s, 2s, [lothraxion](TaskContext /*context*/)
                        {
                            lothraxion->AI()->Talk(SAY_EVENT);
                        });
                    }

                    _scheduler.Schedule(2s, 3s, [this](TaskContext /*context*/)
                    {
                        Talk(TALK_06);
                    });

                    if (Creature* grand_artificer_romuul = me->FindNearestCreature(NPC_GRAND_ARTIFICER_ROMUUL_121263, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(3s, 4s, [grand_artificer_romuul](TaskContext /*context*/)
                        {
                            grand_artificer_romuul->AI()->Talk(SAY_EVENT);
                        });
                    }
                    break;
                case EVENT_TALK_08:
                    Talk(TALK_07);
                    break;
                case EVENT_TALK_09:
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap events;
    TaskScheduler _scheduler;

    bool Intr;
    bool NearIntr;
    bool NearIntr2;
    bool NearIntr3;
};

enum
{
    EVENT_UPDATE_PHASES = 1,
};

struct npc_light_crystal_122052 : public ScriptedAI
{
    npc_light_crystal_122052(Creature* creature) : ScriptedAI(creature) { }

    void OnSpellClick(Unit* who, bool /*spellClickHandled*/) override
    {
        if (!who || !who->IsInWorld())
            return;

        if (!who->ToPlayer())
            return;

        //quest accept ?? ??????,  . ????????
        //3s ?? ???????????????????????.
        //11s ?? ?????????????????.????????????.
        //13s ???
        //14s ?? ?????.???,???,???,?????????!
        if (Creature* prophet_velen = me->FindNearestCreature(NPC_PROPHET_VELEN_120977, me->GetVisibilityRange()))
        {
            _scheduler.Schedule(1s, 2s, [prophet_velen](TaskContext /*context*/)
            {
                prophet_velen->AI()->DoAction(4);
            });
        }

        events.ScheduleEvent(EVENT_UPDATE_PHASES, 13s);
    }

    void UpdateAI(uint32 diff) override
    {
        _scheduler.Update(diff);
        events.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_UPDATE_PHASES:
                {
                    std::list<Player*> players;
                    me->GetPlayerListInGrid(players, me->GetVisibilityRange());
                    for (Player* player : players)
                    {
                        if (player->GetQuestStatus(QUEST_THE_VINDICAAR) == QUEST_STATUS_INCOMPLETE && player->GetQuestObjectiveData(QUEST_THE_VINDICAAR, 2))
                        {
                            TC_LOG_ERROR("server.worldserver", "EVENT_UPDATE_PHASES");
                            PhasingHandler::AddPhase(player, DB_PHASE_AFTER_THE_VINDICAAR, true);
                            PhasingHandler::RemovePhase(player, DB_PHASE_THE_VINDICAAR, true);
                        }
                    }
                    break;
                }
                default:
                    break;
            }
        }
    }

private:
    EventMap events;
    TaskScheduler _scheduler;
};

///NPC_PROPHET_VELEN_126307
struct npc_prophet_velen_126307 : public ScriptedAI
{
    npc_prophet_velen_126307(Creature* creature) : ScriptedAI(creature) { Initialize(); }

    void OnQuestAccept(Player* player, Quest const* quest) override
    {
        if (quest->GetQuestId() == QUEST_INTO_THE_NIGHT)
            Conversation::CreateConversation(CONVERSATION_ACCEPT_INTO_THE_NIGHT, player, *player, { player->GetGUID() });
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (!who || !who->IsInWorld())
            return;

        if (!me->IsWithinDist(who, me->GetVisibilityRange(), false))
            return;

        Player* player = who->GetCharmerOrOwnerPlayerOrPlayerItself();

        if (!player)
            return;

        if (player->GetQuestStatus(QUEST_INTO_THE_NIGHT) != QUEST_STATUS_NONE)
        {
            if (!Intr)
            {
                Intr = true;
                events.Reset();
                events.ScheduleEvent(EVENT_TALK_01, 1s);
            }
        }
    }

    void DoAction(int32 param) override
    {
        if (param == EVENT_TALK_04)
            events.ScheduleEvent(EVENT_TALK_04, 1s);
    }

    void Initialize()
    {
        events.Reset();
        Intr = false;
        NearIntr = false;
        NearIntr2 = false;
        NearIntr3 = false;
    }

    void UpdateAI(uint32 diff) override
    {
        ScriptedAI::UpdateAI(diff);
        events.Update(diff);
        _scheduler.Update(diff);

        while (uint32 eventId = events.ExecuteEvent())
        {
            switch (eventId)
            {
                case EVENT_TALK_01:
                    if (Creature* illidan_stormrage = me->FindNearestCreature(NPC_ILLIDAN_STORMRAGE_126408, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(1s, 2s, [illidan_stormrage](TaskContext /*context*/)
                        {
                            illidan_stormrage->AI()->Talk(TALK_01);
                        });
                    }

                    _scheduler.Schedule(2s, 3s, [this](TaskContext /*context*/)
                    {
                        Talk(TALK_01);
                    });

                    if (Creature* grand_artificer_romuul = me->FindNearestCreature(NPC_GRAND_ARTIFICER_ROMUUL_121263, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(3s, 4s, [grand_artificer_romuul](TaskContext /*context*/)
                        {
                            grand_artificer_romuul->AI()->Talk(TALK_02);
                        });
                    }
                    break;
                case EVENT_TALK_02:
                    Talk(TALK_01);
                    break;
                case EVENT_TALK_03:
                    Talk(TALK_02);
                    break;
                case EVENT_TALK_04:
                    Talk(TALK_03);
                    events.ScheduleEvent(EVENT_TALK_05, 8s);
                    break;
                case EVENT_TALK_05:
                    Talk(TALK_04);
                    PhasingHandler::AddPhase(me, DB_PHASE_AFTER_THE_VINDICAAR, true);
                    events.ScheduleEvent(EVENT_TALK_06, 3s);
                    break;
                case EVENT_TALK_06:
                    Talk(TALK_05);
                    PhasingHandler::RemovePhase(me, DB_PHASE_AFTER_THE_VINDICAAR, true);
                    break;
                case EVENT_TALK_07:
                    if (Creature* lothraxion = me->FindNearestCreature(NPC_LOTHRAXION_121261, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(1s, 2s, [lothraxion](TaskContext /*context*/)
                        {
                            lothraxion->AI()->Talk(SAY_EVENT);
                        });
                    }

                    _scheduler.Schedule(2s, 3s, [this](TaskContext /*context*/)
                    {
                        Talk(TALK_06);
                    });

                    if (Creature* grand_artificer_romuul = me->FindNearestCreature(NPC_GRAND_ARTIFICER_ROMUUL_121263, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(3s, 4s, [grand_artificer_romuul](TaskContext /*context*/)
                        {
                            grand_artificer_romuul->AI()->Talk(SAY_EVENT);
                        });
                    }
                    break;
                case EVENT_TALK_08:
                    Talk(TALK_07);
                    break;
                case EVENT_TALK_09:
                    if (Creature* illidan_stormrage = me->FindNearestCreature(NPC_ILLIDAN_STORMRAGE_126408, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(1s, 2s, [illidan_stormrage](TaskContext /*context*/)
                        {
                            illidan_stormrage->AI()->Talk(TALK_01);
                        });
                    }

                    _scheduler.Schedule(2s, 3s, [this](TaskContext /*context*/)
                    {
                        Talk(TALK_08);
                    });

                    if (Creature* grand_artificer_romuul = me->FindNearestCreature(NPC_GRAND_ARTIFICER_ROMUUL_121263, me->GetVisibilityRange()))
                    {
                        _scheduler.Schedule(3s, 4s, [grand_artificer_romuul](TaskContext /*context*/)
                        {
                            grand_artificer_romuul->AI()->Talk(TALK_02);
                        });
                    }
                    break;
                default:
                    break;
            }
        }
    }

private:
    EventMap events;
    TaskScheduler _scheduler;

    bool Intr;
    bool NearIntr;
    bool NearIntr2;
    bool NearIntr3;
};

// 125820
struct npc_imp_mother_laglath : public ScriptedAI
{
    npc_imp_mother_laglath(Creature* creature) : ScriptedAI(creature) { }

    enum SpellData
    {
        SPELL_ELDER_WRATH = 251683,
        SPELL_MATRON_RAGE = 251689,
        SPELL_WRATH_BOLT = 251703
    };

    void Reset() override
    {
        _scheduler.CancelAll();
        _scheduler.SetValidator([this]
        {
            return !me->HasUnitState(UNIT_STATE_CASTING);
        });

        _scheduler.Schedule(20s, [this](TaskContext context)
        {
            me->CastSpell((Unit*)nullptr, SPELL_MATRON_RAGE, false);
            context.Repeat();
        })
            .Schedule(3s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0))
                me->CastSpell(target, SPELL_WRATH_BOLT, false);
            context.Repeat();
        })
            .Schedule(1s, [this](TaskContext context)
        {
            if (Unit* target = SelectTarget(SelectTargetMethod::MinDistance, 0))
                if (me->IsWithinCombatRange(target, 5.f))
                    me->CastSpell(target, SPELL_ELDER_WRATH, false);

            context.Repeat();
        });
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;

        _scheduler.Update(diff);

        me->DoMeleeAttackIfReady();
    }

private:
    TaskScheduler _scheduler;
};

struct npc_quest_48560 : public ScriptedAI
{
    npc_quest_48560(Creature* creature) : ScriptedAI(creature) { }

    enum
    {
        QUEST_FORGED_FOR_BATTLE = 48560,
        ACHIEVEMENT_FORGED_FOR_BATTLE = 12072,
    };

    void OnQuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*opt*/) override
    {
        if (quest->GetQuestId() == QUEST_FORGED_FOR_BATTLE)
        {
            if (AchievementEntry const* forgedForBattle = sAchievementStore.LookupEntry(ACHIEVEMENT_FORGED_FOR_BATTLE))
                player->CompletedAchievement(forgedForBattle);
        }
    }
};

void AddSC_zone_argus_krokuun()
{
    RegisterSpellScript(spell_garothi_obliterator_fiery_mortars);

    new play_to_argus_cast_to_argus();

    RegisterCreatureAI(npc_vereesa_windrunner_121754);
    RegisterCreatureAI(npc_lady_liadrin_122065);
    RegisterCreatureAI(npc_vindicator_boros_121756);
    RegisterCreatureAI(npc_quest_48560);
    RegisterCreatureAI(npc_lightforged_beacon_122045);
    RegisterCreatureAI(npc_prophet_velen_120977);
    RegisterCreatureAI(npc_light_crystal_122052);
    RegisterCreatureAI(npc_prophet_velen_126307);
    RegisterCreatureAI(npc_imp_mother_laglath);
}
