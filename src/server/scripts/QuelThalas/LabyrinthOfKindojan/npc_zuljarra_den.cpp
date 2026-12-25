#include "Player.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

enum ZuljarraDenGossip : uint32
{
    GOSSIP_ACTION_STORY = GOSSIP_ACTION_INFO_DEF + 1,
    GOSSIP_ACTION_TRIAL = GOSSIP_ACTION_INFO_DEF + 2,
    GOSSIP_ACTION_OFFERING = GOSSIP_ACTION_INFO_DEF + 3
};

class npc_zuljarra_den : public CreatureScript
{
public:
    npc_zuljarra_den() : CreatureScript("npc_zuljarra_den") { }

    struct npc_zuljarra_denAI : public ScriptedAI
    {
        explicit npc_zuljarra_denAI(Creature* creature) : ScriptedAI(creature) { }

        bool OnGossipHello(Player* player) override
        {
            if (!player)
                return false;

            AddGossipItemFor(player, GossipOptionNpc::None, "Расскажи мне о Лабиринте.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_STORY);
            AddGossipItemFor(player, GossipOptionNpc::None, "Я готов начать испытание.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_TRIAL);
            AddGossipItemFor(player, GossipOptionNpc::None, "Прими мои подношения.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_OFFERING);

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
                case GOSSIP_ACTION_STORY:
                    Talk(0);
                    break;
                case GOSSIP_ACTION_TRIAL:
                    Talk(1);
                    CloseGossipMenuFor(player);
                    break;
                case GOSSIP_ACTION_OFFERING:
                    Talk(2);
                    CloseGossipMenuFor(player);
                    break;
                default:
                    break;
            }

            return true;
        }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_zuljarra_denAI(creature);
    }
};

void AddSC_npc_zuljarra_den()
{
    new npc_zuljarra_den();
}
