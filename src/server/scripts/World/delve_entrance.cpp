#include "ScriptMgr.h"
#include "Player.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "GossipDef.h"
#include "Group.h"
#include "Map.h"
#include "Chat.h"
#include "ScriptedGossip.h"
#include "WorldSession.h"
#include "delve_mode.h"
#include <string>
#include <unordered_map>

static std::unordered_map<ObjectGuid, uint8> s_pendingVariant;

extern void DelveRes_OnDelveStarted(Player* player, uint32 tier);

class delve_entrance_doorAI : public GameObjectAI
{
public:
    explicit delve_entrance_doorAI(GameObject* go) : GameObjectAI(go) { }

    bool OnGossipHello(Player* player) override
    {
        if (!player || !me)
            return false;

        if (Group* group = player->GetGroup())
        {
            if (group->GetLeaderGUID() != player->GetGUID())
            {
                ChatHandler(player->GetSession()).SendSysMessage("Выбор варианта и тира доступен только лидеру группы.");
                return true;
            }
        }

        ClearGossipMenuFor(player);
        AddGossipItemFor(player, GossipOptionNpc::None, "Вариант: Держать строй",
            GOSSIP_SENDER_MAIN, 100 + DELVE_VARIANT_HOLD_LINE);
        AddGossipItemFor(player, GossipOptionNpc::None, "Вариант: Марш чародейской дружины",
            GOSSIP_SENDER_MAIN, 100 + DELVE_VARIANT_MARCH);
        AddGossipItemFor(player, GossipOptionNpc::None, "Вариант: Чародейская бригада",
            GOSSIP_SENDER_MAIN, 100 + DELVE_VARIANT_BRIGADE);
        SendGossipMenuFor(player, 1, me->GetGUID());
        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (!player || !me)
            return false;

        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
        ClearGossipMenuFor(player);

        if (action >= 100 && action < 200)
        {
            uint8 variant = uint8(action - 100);
            if (variant != DELVE_VARIANT_HOLD_LINE && variant != DELVE_VARIANT_MARCH &&
                variant != DELVE_VARIANT_BRIGADE)
            {
                ChatHandler(player->GetSession()).SendSysMessage("Неизвестный вариант делва.");
                CloseGossipMenuFor(player);
                return true;
            }

            s_pendingVariant[player->GetGUID()] = variant;
            for (uint8 tier = 1; tier <= 11; ++tier)
                AddGossipItemFor(player, GossipOptionNpc::None, "Тир " + std::to_string(uint32(tier)),
                    GOSSIP_SENDER_MAIN, tier);
            SendGossipMenuFor(player, 1, me->GetGUID());
            return true;
        }

        if (action >= 1 && action <= 11)
        {
            auto pit = s_pendingVariant.find(player->GetGUID());
            if (pit == s_pendingVariant.end())
            {
                ChatHandler(player->GetSession()).SendSysMessage("Сначала выберите вариант.");
                CloseGossipMenuFor(player);
                return true;
            }

            uint8 variant = pit->second;
            s_pendingVariant.erase(pit);

            Map* map = player->GetMap();
            DelveMode_SetVariant(map, variant);
            HTL_Reset(map);
            March_Reset(map);

            DelveRes_OnDelveStarted(player, action);
            ChatHandler(player->GetSession()).PSendSysMessage("Дельва начата: вариант выбран, тир {}.", action);
            CloseGossipMenuFor(player);
            return true;
        }

        CloseGossipMenuFor(player);
        return true;
    }
};

class delve_entrance_door : public GameObjectScript
{
public:
    delve_entrance_door() : GameObjectScript("delve_entrance_door") { }

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new delve_entrance_doorAI(go);
    }
};

void AddSC_delve_entrance()
{
    new delve_entrance_door();
}
