#include "GameObject.h"
#include "GameObjectAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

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
    new npc_labyrinth_of_kindojan_grasping_vine();
}
