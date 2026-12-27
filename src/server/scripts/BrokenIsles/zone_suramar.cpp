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
/*
 * Suramar quest scripts (Legion zone 7637) for TrinityCore master.
 * Adapted from Community Legion zone_suramar.cpp to current RegisterCreatureAI API.
 */

#include "Creature.h"
#include "CreatureAI.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"

enum SuramarSpells : uint32
{
    SPELL_MASQUERADE        = 211135,
    SPELL_LEARN_MASQUERADE  = 211086
};

enum SuramarQuests : uint32
{
    QUEST_MASQUERADE        = 42079,
    QUEST_MAKE_YOUR_MARK    = 42792,
    QUEST_THE_GONDOLIER     = 41878,
    QUEST_A_WAY_BACK_IN     = 40401,
    QUEST_TAPPING_LEYLINES  = 40010
};

class Player_Spell_Masquerade : public PlayerScript
{
public:
    Player_Spell_Masquerade() : PlayerScript("Player_Spell_Masquerade") { }

    void OnLogin(Player* player, bool /*firstLogin*/) override
    {
        UseSpellMasquerade(player, player->GetAreaId(), true);
    }

    void OnUpdateZone(Player* player, uint32 /*newZone*/, uint32 newArea) override
    {
        UseSpellMasquerade(player, newArea, false);
    }

private:
    void UseSpellMasquerade(Player* player, uint32 area, bool trigger)
    {
        switch (area)
        {
            case 8149: case 8148: case 8150: case 7963: case 8351:
            case 8352: case 8353: case 8355: case 8378: case 8379:
            case 8380: case 8381: case 8386: case 8385: case 8384:
            case 8383: case 8382: case 8395: case 8397: case 8398:
            case 8431: case 8436: case 8441: case 8434: case 8345:
            case 8461: case 8487: case 8496:
                break;
            default:
                return;
        }

        if (!player->HasAura(SPELL_LEARN_MASQUERADE))
            return;
        if (player->GetQuestStatus(QUEST_MASQUERADE) != QUEST_STATUS_REWARDED)
            return;

        if (trigger)
            player->RemoveAurasDueToSpell(SPELL_MASQUERADE);
        if (!player->HasAura(SPELL_MASQUERADE))
            player->CastSpell(player, SPELL_MASQUERADE, true);
    }
};

struct npc_cyrille_107350 : ScriptedAI
{
    explicit npc_cyrille_107350(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (player->GetQuestStatus(QUEST_MAKE_YOUR_MARK) == QUEST_STATUS_INCOMPLETE && gossipListId == 0)
        {
            player->KilledMonsterCredit(107350);
            CloseGossipMenuFor(player);
            Talk(0);
        }
        return true;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (me->IsWithinDistInMap(player, 15.0f) && player->GetQuestStatus(QUEST_MAKE_YOUR_MARK) == QUEST_STATUS_INCOMPLETE)
                me->SetNpcFlag(NPCFlags(UNIT_NPC_FLAG_SPELLCLICK));
    }
};

struct npc_lorin_107349 : ScriptedAI
{
    explicit npc_lorin_107349(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (player->GetQuestStatus(QUEST_MAKE_YOUR_MARK) == QUEST_STATUS_INCOMPLETE && gossipListId == 0)
        {
            player->KilledMonsterCredit(107349);
            CloseGossipMenuFor(player);
            Talk(0);
        }
        return true;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (me->IsWithinDistInMap(player, 15.0f) && player->GetQuestStatus(QUEST_MAKE_YOUR_MARK) == QUEST_STATUS_INCOMPLETE)
                me->SetNpcFlag(NPCFlags(UNIT_NPC_FLAG_SPELLCLICK));
    }
};

struct npc_sylessa_107348 : ScriptedAI
{
    explicit npc_sylessa_107348(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (player->GetQuestStatus(QUEST_MAKE_YOUR_MARK) == QUEST_STATUS_INCOMPLETE && gossipListId == 0)
        {
            player->KilledMonsterCredit(107348);
            CloseGossipMenuFor(player);
            Talk(0);
        }
        return true;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (me->IsWithinDistInMap(player, 15.0f) && player->GetQuestStatus(QUEST_MAKE_YOUR_MARK) == QUEST_STATUS_INCOMPLETE)
                me->SetNpcFlag(NPCFlags(UNIT_NPC_FLAG_SPELLCLICK));
    }
};

struct npc_gondolier_107225 : ScriptedAI
{
    explicit npc_gondolier_107225(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (player->GetQuestStatus(QUEST_THE_GONDOLIER) == QUEST_STATUS_INCOMPLETE && gossipListId == 0)
        {
            player->KilledMonsterCredit(107225);
            CloseGossipMenuFor(player);
            Talk(0);
        }
        return true;
    }
};

struct npc_zoneexplorer_113893 : ScriptedAI
{
    explicit npc_zoneexplorer_113893(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (player->GetQuestStatus(QUEST_TAPPING_LEYLINES) == QUEST_STATUS_INCOMPLETE && me->IsWithinDistInMap(player, 12.0f))
                player->KilledMonsterCredit(113893);
    }
};

struct npc_zoneexplorer_113894 : ScriptedAI
{
    explicit npc_zoneexplorer_113894(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (player->GetQuestStatus(QUEST_TAPPING_LEYLINES) == QUEST_STATUS_INCOMPLETE && me->IsWithinDistInMap(player, 2.0f))
                player->KilledMonsterCredit(113894);
    }
};

struct npc_gossip_102600 : ScriptedAI
{
    explicit npc_gossip_102600(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_TAPPING_LEYLINES) == QUEST_STATUS_INCOMPLETE)
            player->KilledMonsterCredit(102600);
        return true;
    }
};

struct npc_astoril : ScriptedAI
{
    explicit npc_astoril(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        if (player->GetQuestStatus(QUEST_A_WAY_BACK_IN) == QUEST_STATUS_INCOMPLETE && gossipListId == 0)
        {
            player->KilledMonsterCredit(100226);
            CloseGossipMenuFor(player);
        }
        return true;
    }
};

void AddSC_suramar()
{
    new Player_Spell_Masquerade();
    RegisterCreatureAI(npc_cyrille_107350);
    RegisterCreatureAI(npc_lorin_107349);
    RegisterCreatureAI(npc_sylessa_107348);
    RegisterCreatureAI(npc_gondolier_107225);
    RegisterCreatureAI(npc_zoneexplorer_113893);
    RegisterCreatureAI(npc_zoneexplorer_113894);
    RegisterCreatureAI(npc_gossip_102600);
    RegisterCreatureAI(npc_astoril);
}
