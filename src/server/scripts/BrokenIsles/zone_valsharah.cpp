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

#include "ScriptMgr.h"
#include "MotionMaster.h"
#include "ObjectAccessor.h"
#include "Player.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "SceneMgr.h"
#include "SpellScript.h"
#include "TemporarySummon.h"

enum ValSharahData
{
    NPC_MALFURION_VALSHARA        = 91109,
    NPC_YSERA_VALSHARA            = 92742,
    NPC_YSERA_VEHICLE             = 92748,
    NPC_TYRANDE_SCENE             = 92744,
    NPC_SUBDUED_NIGHTWING         = 111359,
    NPC_SUBDUED_NIGHTWING_SUMMON  = 109827,

    SPELL_MALFURION_KILL_CREDIT   = 197680,
    SPELL_YSERA_VEHICLE           = 46598,
    SPELL_YSERAS_CORRUPTION_MOVIE = 228531,
    SPELL_KILL_CREDIT_SCENE       = 206723,
    SPELL_YSERA_POSTCORRUPTION    = 218440,

    QUEST_YSERA_CALL              = 38595,
    QUEST_TYRANDE_SCENE           = 38753,
    QUEST_SUBDUED_NIGHTWING       = 43702,

    SCENE_YSERAS_CORRUPTION       = 1194,
    SCENE_SCRIPT_PACKAGE          = 1560,
    MOVIE_YSERAS_CORRUPTION       = 473,
};

// 91109 - Malfurion Stormrage
struct npc_malfurion_valshara : public ScriptedAI
{
    npc_malfurion_valshara(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I am ready to aid you, Malfurion.", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuFor(player, 1, me->GetGUID());

        if (me->IsQuestGiver())
            player->PrepareQuestMenu(me->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
        ClearGossipMenuFor(player);

        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            player->KilledMonsterCredit(NPC_YSERA_VALSHARA);
            player->CastSpell(player, SPELL_MALFURION_KILL_CREDIT, true);
            CloseGossipMenuFor(player);
        }

        return true;
    }
};

// 92742 - Ysera
struct npc_ysera_valshara : public ScriptedAI
{
    npc_ysera_valshara(Creature* creature) : ScriptedAI(creature) { }

    void OnQuestAccept(Player* /*player*/, Quest const* quest) override
    {
        if (quest->GetQuestId() != QUEST_YSERA_CALL)
            return;

        me->Say("Cenarius's loss has left Malfurion unable to see reason.", LANG_UNIVERSAL);
        me->Say("Make haste to the World Tree. He may be headed there, all too ready to take reckless risks.", LANG_UNIVERSAL);
    }

    bool OnGossipHello(Player* player) override
    {
        if (me->IsQuestGiver())
            player->PrepareQuestMenu(me->GetGUID());

        AddGossipItemFor(player, GOSSIP_ICON_CHAT, "I am ready, Ysera. Let us find Malfurion!", GOSSIP_SENDER_MAIN, GOSSIP_ACTION_INFO_DEF + 1);
        SendGossipMenuFor(player, 26531, me->GetGUID());

        return true;
    }

    bool OnGossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId) override
    {
        uint32 const action = player->PlayerTalkClass->GetGossipOptionAction(gossipListId);
        ClearGossipMenuFor(player);

        if (action == GOSSIP_ACTION_INFO_DEF + 1)
        {
            if (Creature* ysera = player->SummonCreature(NPC_YSERA_VEHICLE, *me, TEMPSUMMON_TIMED_DESPAWN, 300000))
                player->CastSpell(ysera, SPELL_YSERA_VEHICLE, true);

            CloseGossipMenuFor(player);
        }

        return true;
    }
};

class movie_yseras_corruption : public PlayerScript
{
public:
    movie_yseras_corruption() : PlayerScript("movie_yseras_corruption") { }

    void OnMovieComplete(Player* player, uint32 movieId) override
    {
        if (movieId == MOVIE_YSERAS_CORRUPTION)
            player->CastSpell(player, SPELL_YSERA_POSTCORRUPTION, true);
    }
};

// 92744 - Tyrande (Val'sharah corruption scene)
struct npc_tyrande_scene : public ScriptedAI
{
    npc_tyrande_scene(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        _sceneStarted = false;
        _movieStarted = false;
        _sceneTimer = 0;
        _movieTimer = 0;
        _playerGuid.Clear();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (_sceneStarted || !who || who->GetTypeId() != TYPEID_PLAYER || !me->IsWithinDistInMap(who, 15.0f))
            return;

        Player* player = who->ToPlayer();
        if (player->GetQuestStatus(QUEST_TYRANDE_SCENE) != QUEST_STATUS_INCOMPLETE)
            return;

        _playerGuid = player->GetGUID();
        _sceneStarted = true;
        _sceneTimer = 100;
    }

    void UpdateAI(uint32 diff) override
    {
        if (_sceneStarted && !_movieStarted)
        {
            if (_sceneTimer <= diff)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                {
                    player->GetSceneMgr().PlayScene(SCENE_YSERAS_CORRUPTION);
                    player->CastSpell(player, SPELL_KILL_CREDIT_SCENE, true);

                    _movieTimer = 18000;
                    _movieStarted = true;
                }
            }
            else
                _sceneTimer -= diff;
        }

        if (_movieStarted)
        {
            if (_movieTimer <= diff)
            {
                if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
                {
                    player->CastSpell(player, SPELL_YSERAS_CORRUPTION_MOVIE, true);
                    _movieStarted = false;
                }
            }
            else
                _movieTimer -= diff;
        }
    }

private:
    bool _sceneStarted;
    bool _movieStarted;
    uint32 _sceneTimer;
    uint32 _movieTimer;
    ObjectGuid _playerGuid;
};

// 221420 - Return
class spell_return_valshara : public SpellScript
{
    PrepareSpellScript(spell_return_valshara);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        Unit* caster = GetCaster();
        if (!caster)
            return;

        if (Creature* creature = caster->FindNearestCreature(NPC_SUBDUED_NIGHTWING_SUMMON, 5.0f, true))
            creature->GetMotionMaster()->MovePoint(0, 3419.750f, 6120.740f, 210.012f);
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_return_valshara::HandleDummy, EFFECT_0, SPELL_EFFECT_FORCE_CAST);
    }
};

// 111359 - Subdued Nightwing
struct npc_subdued_nightwing : public ScriptedAI
{
    npc_subdued_nightwing(Creature* creature) : ScriptedAI(creature) { }

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(QUEST_SUBDUED_NIGHTWING) == QUEST_STATUS_INCOMPLETE)
            if (Creature* nightwing = player->SummonCreature(NPC_SUBDUED_NIGHTWING_SUMMON, *me, TEMPSUMMON_CORPSE_TIMED_DESPAWN, 300000))
                player->CastSpell(nightwing, SPELL_YSERA_VEHICLE, true);

        return true;
    }
};

void AddSC_valsharah()
{
    RegisterCreatureAI(npc_malfurion_valshara);
    RegisterCreatureAI(npc_ysera_valshara);
    RegisterCreatureAI(npc_tyrande_scene);
    RegisterCreatureAI(npc_subdued_nightwing);
    new movie_yseras_corruption();
    RegisterSpellScript(spell_return_valshara);
}
