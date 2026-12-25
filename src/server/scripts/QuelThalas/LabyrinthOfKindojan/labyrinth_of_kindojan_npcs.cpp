#include "EventMap.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

#include <cstdlib>
#include <vector>

namespace
{
constexpr uint32 EVENT_CAST = 1;

constexpr uint32 QuestUnspokenDangers = 98832;
constexpr uint32 QuestLikeABird = 98833;
constexpr uint32 QuestPathForward = 98834;

constexpr uint32 CreditEnterLabyrinth = 274919;
constexpr uint32 CreditFollowValeera = 248567;
constexpr uint32 CreditPathChosen = 274925;
constexpr uint32 CreditKinduru = 273571;

enum QuestGossipActions : uint32
{
    ACTION_ENTER = GOSSIP_ACTION_INFO_DEF + 1,
    ACTION_FOLLOW,
    ACTION_PATH,
    ACTION_KINDURU,
    ACTION_WAHDIU
};
}

class npc_labyrinth_of_kindojan_npc : public CreatureScript
{
public:
    npc_labyrinth_of_kindojan_npc() : CreatureScript("npc_labyrinth_of_kindojan_npc") { }

    struct npc_labyrinth_of_kindojan_npcAI : public ScriptedAI
    {
        explicit npc_labyrinth_of_kindojan_npcAI(Creature* creature) : ScriptedAI(creature)
        {
            switch (me->GetEntry())
            {
                case 263876: _spells = { 418237, 325386 }; break;
                case 263877: _spells = { 1283638, 1283783, 325386 }; break;
                case 263898: _spells = { 419223, 325386 }; break;
                case 268094: _spells = { 1299959, 1300045 }; break;
                case 268152: _spells = { 1300120, 1300206 }; break;
                case 268157: _spells = { 1300105 }; break;
                case 268237: _spells = { 1299561, 1299646 }; break;
                case 269188: _spells = { 279039, 1236870, 1236871 }; break;
                case 270594: _spells = { 1258498, 1306965, 1307329, 1318983, 325386 }; break;
                case 273788: _spells = { 395841, 395842, 1293457, 1314932, 288865 }; break;
                case 271605: _spells = { 1308806, 1308810, 1308818, 434481 }; break;
                case 271711: _spells = { 1308974, 1308975, 434481 }; break;
                case 271714: _spells = { 1308984, 1308990, 1308993, 434481 }; break;
                case 262907: _spells = { 1311679, 317898 }; break;
                case 262908: _spells = { 1236870, 1311679, 317898 }; break;
                case 262923: _spells = { 1260567, 121308, 1311679 }; break;
                case 262933: _spells = { 1293457, 1315567, 1315568, 317898 }; break;
                case 264919: _spells = { 443232, 1237772, 1238689, 1311679 }; break;
                case 265703: _spells = { 1315375, 1320703 }; break;
                case 265738: _spells = { 1271667, 1295669 }; break;
                case 265826: _spells = { 1295797, 1295912 }; break;
                default: break;
            }
        }

        void Reset() override
        {
            _events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            if (!_spells.empty())
                _events.ScheduleEvent(EVENT_CAST, 3000ms);
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            _events.Update(diff);

            if (me->HasUnitState(UNIT_STATE_CASTING))
                return;

            while (uint32 eventId = _events.ExecuteEvent())
            {
                if (eventId == EVENT_CAST && !_spells.empty())
                {
                    DoCastVictim(_spells[std::rand() % _spells.size()]);
                    _events.ScheduleEvent(EVENT_CAST, 4000ms + Milliseconds(std::rand() % 4000));
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        EventMap _events;
        std::vector<uint32> _spells;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_labyrinth_of_kindojan_npcAI(creature);
    }
};

class npc_labyrinth_of_kindojan_quest : public CreatureScript
{
public:
    npc_labyrinth_of_kindojan_quest() : CreatureScript("npc_labyrinth_of_kindojan_quest") { }

    struct npc_labyrinth_of_kindojan_questAI : public ScriptedAI
    {
        explicit npc_labyrinth_of_kindojan_questAI(Creature* creature) : ScriptedAI(creature) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            player->PrepareQuestMenu(me->GetGUID());

            switch (me->GetEntry())
            {
                case 274915: // Valira Sanguinar
                    if (player->GetQuestStatus(QuestUnspokenDangers) == QUEST_STATUS_INCOMPLETE)
                        AddGossipItemFor(player, GossipOptionNpc::None, "Я готов войти в Лабиринт.", GOSSIP_SENDER_MAIN, ACTION_ENTER);
                    break;
                case 248567: // Valeera Sanguinar
                    if (player->GetQuestStatus(QuestUnspokenDangers) == QUEST_STATUS_INCOMPLETE)
                        AddGossipItemFor(player, GossipOptionNpc::None, "Следовать за Валерией.", GOSSIP_SENDER_MAIN, ACTION_FOLLOW);
                    if (player->GetQuestStatus(QuestLikeABird) == QUEST_STATUS_INCOMPLETE ||
                        player->GetQuestStatus(QuestPathForward) == QUEST_STATUS_INCOMPLETE)
                        AddGossipItemFor(player, GossipOptionNpc::None, "Выбрать путь.", GOSSIP_SENDER_MAIN, ACTION_PATH);
                    break;
                case 273571:
                case 273203: // Kinduru
                    if (player->GetQuestStatus(QuestPathForward) == QUEST_STATUS_INCOMPLETE)
                        AddGossipItemFor(player, GossipOptionNpc::None, "Я готов идти дальше.", GOSSIP_SENDER_MAIN, ACTION_KINDURU);
                    break;
                case 264886: // Wah'du
                    AddGossipItemFor(player, GossipOptionNpc::None, "Что мне сделать?", GOSSIP_SENDER_MAIN, ACTION_WAHDIU);
                    break;
                default:
                    break;
            }

            SendGossipMenuFor(player, player->GetGossipTextId(me), me->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            if (!player)
                return false;

            uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
            ClearGossipMenuFor(player);

            switch (action)
            {
                case ACTION_ENTER:
                    if (player->GetQuestStatus(QuestUnspokenDangers) == QUEST_STATUS_INCOMPLETE)
                        player->KilledMonsterCredit(CreditEnterLabyrinth);
                    break;
                case ACTION_FOLLOW:
                    if (player->GetQuestStatus(QuestUnspokenDangers) == QUEST_STATUS_INCOMPLETE)
                        player->KilledMonsterCredit(CreditFollowValeera);
                    break;
                case ACTION_PATH:
                    if (player->GetQuestStatus(QuestLikeABird) == QUEST_STATUS_INCOMPLETE ||
                        player->GetQuestStatus(QuestPathForward) == QUEST_STATUS_INCOMPLETE)
                        player->KilledMonsterCredit(CreditPathChosen);
                    break;
                case ACTION_KINDURU:
                    if (player->GetQuestStatus(QuestPathForward) == QUEST_STATUS_INCOMPLETE)
                        player->KilledMonsterCredit(CreditKinduru);
                    break;
                default:
                    break;
            }

            CloseGossipMenuFor(player);
            return true;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_labyrinth_of_kindojan_questAI(creature);
    }
};

void AddSC_labyrinth_of_kindojan_npcs()
{
    new npc_labyrinth_of_kindojan_npc();
    new npc_labyrinth_of_kindojan_quest();
}
