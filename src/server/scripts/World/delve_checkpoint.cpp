#include "ScriptMgr.h"
#include "Player.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GossipDef.h"
#include "Chat.h"
#include "ScriptedGossip.h"

extern bool DelveRes_SetCheckpoint(Player* player, float x, float y, float z);
extern bool DelveRes_OnCheckpointReached(Player* player, ObjectGuid checkpointGuid);

class go_delve_checkpointAI : public GameObjectAI
{
public:
    explicit go_delve_checkpointAI(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (!player || !me)
            return false;

        bool checkpointSet = DelveRes_SetCheckpoint(player, me->GetPositionX(), me->GetPositionY(), me->GetPositionZ());
        bool lifeGranted = DelveRes_OnCheckpointReached(player, me->GetGUID());

        if (checkpointSet || lifeGranted)
        {
            ChatHandler(player->GetSession()).PSendSysMessage(
                "Чекпойнт достигнут.{}",
                lifeGranted ? " Запас возрождений пополнен на 1." : "");
        }

        return true;
    }
};

class go_delve_checkpoint : public GameObjectScript
{
public:
    go_delve_checkpoint() : GameObjectScript("go_delve_checkpoint") { }

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_delve_checkpointAI(go);
    }
};

class go_explorers_suppliesAI : public GameObjectAI
{
public:
    explicit go_explorers_suppliesAI(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (!player || !me)
            return false;

        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GossipOptionNpc::None, "Полностью починить снаряжение",
            GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuFor(player, 1, me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (!player)
            return false;

        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
        ClearGossipMenuFor(player);

        if (action == GOSSIP_ACTION_INFO_DEF + 1)
            player->DurabilityRepairAll(false, 0.0f, false);

        CloseGossipMenuFor(player);
        return true;
    }
};

class go_explorers_supplies : public GameObjectScript
{
public:
    go_explorers_supplies() : GameObjectScript("go_explorers_supplies") { }

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_explorers_suppliesAI(go);
    }
};

void AddSC_delve_checkpoint()
{
    new go_delve_checkpoint();
    new go_explorers_supplies();
}
