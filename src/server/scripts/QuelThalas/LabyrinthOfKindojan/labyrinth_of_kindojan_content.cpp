#include "Chat.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "Map.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

#include <algorithm>
#include <vector>

namespace
{
constexpr uint32 QuestVoicesInStone = 97241;
constexpr uint32 NpcLoaFigurineCredit = 268619;
constexpr uint32 SpellGraspingVines = 1289615;
constexpr uint32 SpellVineBurst = 1290485;
}

class go_labyrinth_of_kindojan_loa_figurine : public GameObjectScript
{
public:
    go_labyrinth_of_kindojan_loa_figurine() : GameObjectScript("go_labyrinth_of_kindojan_loa_figurine") { }

    struct go_labyrinth_of_kindojan_loa_figurineAI : public GameObjectAI
    {
        explicit go_labyrinth_of_kindojan_loa_figurineAI(GameObject* go) : GameObjectAI(go) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            if (player->GetQuestStatus(QuestVoicesInStone) != QUEST_STATUS_INCOMPLETE)
                return false;

            if (std::find(_creditedPlayers.begin(), _creditedPlayers.end(), player->GetGUID()) == _creditedPlayers.end())
                AddGossipItemFor(player, GossipOptionNpc::None, "Забрать статуэтку лоа", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            SendGossipMenuFor(player, me->GetEntry(), me->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            if (!player)
                return false;

            uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
            ClearGossipMenuFor(player);

            if (action == GOSSIP_ACTION_INFO_DEF + 1 &&
                player->GetQuestStatus(QuestVoicesInStone) == QUEST_STATUS_INCOMPLETE &&
                std::find(_creditedPlayers.begin(), _creditedPlayers.end(), player->GetGUID()) == _creditedPlayers.end())
            {
                _creditedPlayers.push_back(player->GetGUID());
                player->KilledMonsterCredit(NpcLoaFigurineCredit);
            }

            CloseGossipMenuFor(player);
            return true;
        }

    private:
        std::vector<ObjectGuid> _creditedPlayers;
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_labyrinth_of_kindojan_loa_figurineAI(go);
    }
};

class go_labyrinth_of_kindojan_hexmask : public GameObjectScript
{
public:
    go_labyrinth_of_kindojan_hexmask() : GameObjectScript("go_labyrinth_of_kindojan_hexmask") { }

    struct go_labyrinth_of_kindojan_hexmaskAI : public GameObjectAI
    {
        explicit go_labyrinth_of_kindojan_hexmaskAI(GameObject* go) : GameObjectAI(go) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            if (std::find(_collected.begin(), _collected.end(), player->GetGUID()) == _collected.end())
                AddGossipItemFor(player, GossipOptionNpc::None, "Взять маску сглаза", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);

            SendGossipMenuFor(player, me->GetEntry(), me->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            if (!player)
                return false;

            uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
            ClearGossipMenuFor(player);
            if (action == GOSSIP_ACTION_INFO_DEF + 1 &&
                std::find(_collected.begin(), _collected.end(), player->GetGUID()) == _collected.end())
            {
                uint32 const spellId = MaskSpell(me->GetGUID(), me->GetEntry());
                _collected.push_back(player->GetGUID());
                player->CastSpell(player, spellId, true);
            }

            CloseGossipMenuFor(player);
            return true;
        }

    private:
        static uint32 MaskSpell(ObjectGuid const& guid, uint32 entry)
        {
            uint32 const index = (guid.GetCounter() + entry) % 3;
            if (index == 0)
                return 1308804; // Fiery Hexmask
            if (index == 1)
                return 1309122; // Frozen Hexmask
            return 1308968;     // Thundering Hexmask
        }

        std::vector<ObjectGuid> _collected;
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_labyrinth_of_kindojan_hexmaskAI(go);
    }
};

namespace
{
struct LabyrinthLoreInfo
{
    uint32 Entry;
    char const* Option;
    char const* Text;
    uint32 SpellId;
    uint32 ItemId;
    uint32 CurrencyId;
    uint32 CurrencyAmount;
};

static constexpr LabyrinthLoreInfo LabyrinthLoreObjects[] =
{
    { 649464, "Прочитать надпись", "На каменной табличке высечены строки о лоа, что когда-то хранили эти залы. Буквы стёрты временем, но слова всё ещё отзываются тихим гудением в камне.", 0, 0, 2803, 25 },
    { 649467, "Прочитать надпись", "На каменной табличке высечены строки о лоа, что когда-то хранили эти залы. Буквы стёрты временем, но слова всё ещё отзываются тихим гудением в камне.", 0, 0, 2803, 25 },
    { 649468, "Прочитать надпись", "На каменной табличке высечены строки о лоа, что когда-то хранили эти залы. Буквы стёрты временем, но слова всё ещё отзываются тихим гудением в камне.", 0, 0, 2803, 25 },
    { 649469, "Прочитать надпись", "На каменной табличке высечены строки о лоа, что когда-то хранили эти залы. Буквы стёрты временем, но слова всё ещё отзываются тихим гудением в камне.", 0, 0, 2803, 25 },
    { 667550, "Осмотреть статую", "Статуя древнего лоа покрыта тёмным налётом. В трещинах камня тлеет слабый свет — память о том, кому она была посвящена.", 0, 0, 2803, 50 },
    { 693668, "Собрать осколки", "Осколки скрижали разбросаны по полу. На уцелевших фрагментах видны обрывки древнего ритуала, которыми аманийцы когда-то сковывали духов.", 0, 0, 2803, 25 },
    { 693664, "Осмотреть череп", "На черепе вырезан узор из переплетённых линий. При прикосновении он едва заметно теплеет — древняя защита всё ещё хранит его.", 0, 0, 2803, 25 },
    { 693666, "Коснуться пламени", "Пламя не обжигает и не даёт тени. В его глубине мерцают образы далёких залов Лабиринта.", 0, 0, 2803, 25 },
};

LabyrinthLoreInfo const* GetLabyrinthLoreInfo(uint32 entry)
{
    for (LabyrinthLoreInfo const& info : LabyrinthLoreObjects)
        if (info.Entry == entry)
            return &info;
    return nullptr;
}
}

class go_labyrinth_of_kindojan_lore_object : public GameObjectScript
{
public:
    go_labyrinth_of_kindojan_lore_object() : GameObjectScript("go_labyrinth_of_kindojan_lore_object") { }

    struct go_labyrinth_of_kindojan_lore_objectAI : public GameObjectAI
    {
        explicit go_labyrinth_of_kindojan_lore_objectAI(GameObject* go) : GameObjectAI(go) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            LabyrinthLoreInfo const* info = GetLabyrinthLoreInfo(me->GetEntry());
            if (!info)
                return false;

            AddGossipItemFor(player, GossipOptionNpc::None, info->Option, GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            SendGossipMenuFor(player, me->GetEntry(), me->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            if (!player)
                return false;

            uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
            ClearGossipMenuFor(player);

            if (action == GOSSIP_ACTION_INFO_DEF + 1)
            {
                if (LabyrinthLoreInfo const* info = GetLabyrinthLoreInfo(me->GetEntry()))
                {
                    bool firstVisit = std::find(_inspected.begin(), _inspected.end(), player->GetGUID()) == _inspected.end();
                    if (firstVisit)
                    {
                        _inspected.push_back(player->GetGUID());
                        if (info->SpellId)
                            player->CastSpell(player, info->SpellId, true);
                        if (info->ItemId)
                            player->AddItem(info->ItemId, 1);
                        if (info->CurrencyId && info->CurrencyAmount)
                            player->ModifyCurrency(info->CurrencyId, int32(info->CurrencyAmount), CurrencyGainSource::Script);
                    }

                    ChatHandler(player->GetSession()).PSendSysMessage("%s", info->Text);
                }
            }

            CloseGossipMenuFor(player);
            return true;
        }

    private:
        std::vector<ObjectGuid> _inspected;
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_labyrinth_of_kindojan_lore_objectAI(go);
    }
};

class go_labyrinth_of_kindojan_locked_door : public GameObjectScript
{
public:
    go_labyrinth_of_kindojan_locked_door() : GameObjectScript("go_labyrinth_of_kindojan_locked_door") { }

    struct go_labyrinth_of_kindojan_locked_doorAI : public GameObjectAI
    {
        explicit go_labyrinth_of_kindojan_locked_doorAI(GameObject* go) : GameObjectAI(go) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;
            if (me->GetGoState() == GO_STATE_ACTIVE)
                return false;

            if (player->HasItemCount(282402, 1, true))
                AddGossipItemFor(player, GossipOptionNpc::None, "Отпереть древним аманийским ключом", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
            else
                AddGossipItemFor(player, GossipOptionNpc::None, "Дверь заперта. Нужен Древний аманийский ключ.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 2);

            SendGossipMenuFor(player, me->GetEntry(), me->GetGUID());
            return true;
        }

        bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
        {
            if (!player)
                return false;

            uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
            ClearGossipMenuFor(player);
            if (action == GOSSIP_ACTION_INFO_DEF + 1 && me->GetGoState() != GO_STATE_ACTIVE &&
                player->HasItemCount(282402, 1, true))
            {
                player->DestroyItemCount(282402, 1, true);
                me->SetGoState(GO_STATE_ACTIVE);
                Map* map = me->GetMap();
                if (map)
                    map->DoOnPlayers([](Player* p)
                    {
                        if (p)
                            p->UpdateCriteria(CriteriaType::AnyoneTriggerGameEventScenario, 107923);
                    });
            }
            CloseGossipMenuFor(player);
            return true;
        }
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_labyrinth_of_kindojan_locked_doorAI(go);
    }
};

class npc_labyrinth_of_kindojan_keykeeper : public CreatureScript
{
public:
    npc_labyrinth_of_kindojan_keykeeper() : CreatureScript("npc_labyrinth_of_kindojan_keykeeper") { }

    struct npc_labyrinth_of_kindojan_keykeeperAI : public ScriptedAI
    {
        explicit npc_labyrinth_of_kindojan_keykeeperAI(Creature* creature) : ScriptedAI(creature) { }

        void JustDied(Unit* /*killer*/) override
        {
            if (Map* map = me->GetMap())
            {
                map->DoOnPlayers([](Player* player)
                {
                    if (player)
                        player->AddItem(282402, 1);
                });
            }
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_labyrinth_of_kindojan_keykeeperAI(creature);
    }
};

class npc_labyrinth_of_kindojan_grasping_vine : public CreatureScript
{
public:
    npc_labyrinth_of_kindojan_grasping_vine() : CreatureScript("npc_labyrinth_of_kindojan_grasping_vine") { }

    struct npc_labyrinth_of_kindojan_grasping_vineAI : public ScriptedAI
    {
        explicit npc_labyrinth_of_kindojan_grasping_vineAI(Creature* creature) : ScriptedAI(creature) { }

        void JustEngagedWith(Unit* /*who*/) override
        {
            DoCastSelf(SpellGraspingVines);
        }

        void JustDied(Unit* /*killer*/) override
        {
            DoCastSelf(SpellVineBurst, true);
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_labyrinth_of_kindojan_grasping_vineAI(creature);
    }
};

void AddSC_labyrinth_of_kindojan_content()
{
    new go_labyrinth_of_kindojan_loa_figurine();
    new go_labyrinth_of_kindojan_hexmask();
    new go_labyrinth_of_kindojan_lore_object();
    new go_labyrinth_of_kindojan_locked_door();
    new npc_labyrinth_of_kindojan_keykeeper();
    new npc_labyrinth_of_kindojan_grasping_vine();
}
