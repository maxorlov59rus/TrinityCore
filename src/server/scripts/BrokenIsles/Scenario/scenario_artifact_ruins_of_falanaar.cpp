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

#include "Creature.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "InstanceScenario.h"
#include "InstanceScript.h"
#include "Log.h"
#include "Map.h"
#include "PhasingHandler.h"
#include "Player.h"
#include "SceneMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "Spell.h"

enum
{
    DATA_ROF = 0,
    DATA_STAGE_1 = 1,
    DATA_STAGE_2 = 2,
    DATA_STAGE_3 = 3,
    DATA_STAGE_4 = 4,
    DATA_STAGE_5 = 5,
    DATA_STAGE_6 = 6,
    DATA_STAGE_7 = 7,
    DATA_STAGE_8 = 8,
    DATA_MAX_ENCOUNTERS = 9,
    NORMAL_PHASE = 169,
    QUEST_1 = 1,
    DRUID_FERAL_ACQUISTION_ARTIFACT_LOOTED_SCENE = 1631,
    DRUID_FERAL_ACQUISTION_ARTIFACT_SECOND_DOOR_SCENE = 1736,
    DRUID_FERAL_ACQUISTION_ARTIFACT_3_SCENE = 1646,
};

enum
{
    ScenarioID = 1108,
    NPC_VERSTOK_DARKBOUGH = 108003,
    NPC_WEBBED_VICTIM_108028 = 108028,
    NPC_VERSTOK_DARKBOUGH2 = 108053,
    GO_DOOR_1 = 25064,
    GO_LEGION_GATE = 249494,
    GO_RUNIED_SWITCH = 250638,
    GO_PLATFORM = 250824,
};

struct scenario_artifact_ruins_of_falanaar : public InstanceMapScript
{
    scenario_artifact_ruins_of_falanaar() : InstanceMapScript("scenario_artifact_ruins_of_falanaar", 1612) { }

    struct scenario_artifact_ruins_of_falanaar_InstanceMapScript : public InstanceScript
    {
    scenario_artifact_ruins_of_falanaar_InstanceMapScript(InstanceMap* map) : InstanceScript(map) {  }

    void Create() override
    {
        InstanceScript::Create();

        SetBossNumber(DATA_MAX_ENCOUNTERS);
        SetData(DATA_ROF, NOT_STARTED);
        for (uint8 i = 1; i < 8; ++i)
            SetData(i, NOT_STARTED);

        isComplete = false;
        StepID = 1;
        FirstCount = 0;
        m_playerGUID = ObjectGuid::Empty;
    }

    //ServerToClient: SMSG_NEW_WORLD(0x25A9) Length : 36 ConnIdx : 1 Time : 09 / 10 / 2016 13:05 : 52.368 Number : 13838
    //Map : 1612 (-Unknown - )
    //Position : X : 1940.97 Y : 5558.38 Z : 60.66 O : 4.746947
    void OnPlayerEnter(Player* player) override
    {
        InstanceScript::OnPlayerEnter(player);
        TC_LOG_ERROR("server.worldserver", "====================scenario_artifact_ruins_of_falanaar  ====================== ");
        if (player->GetMapId() == 1612)
        {
            m_playerGUID = player->GetGUID();
            PhasingHandler::AddPhase(player, NORMAL_PHASE, false);
        }
    }

    void OnCreatureCreate(Creature* creature) override
    {
        InstanceScript::OnCreatureCreate(creature);
        switch (creature->GetEntry())
        {
        case NPC_VERSTOK_DARKBOUGH:
        {
            verstokGUID = creature->GetGUID();
            break;
        }
        case NPC_WEBBED_VICTIM_108028:
        {
            victimGUID = creature->GetGUID();
            break;
        }
        case NPC_VERSTOK_DARKBOUGH2:
        {
            verstok2GUID = creature->GetGUID();
            break;
        }
        }
    }

    void OnGameObjectCreate(GameObject* go) override
    {
        InstanceScript::OnGameObjectCreate(go);

        switch (go->GetEntry())
        {
        case GO_DOOR_1:
        {
            firstdoorGUID = go->GetGUID();
            break;
        }
        case GO_RUNIED_SWITCH:
        {
            go->SetGoState(GO_STATE_ACTIVE);
            break;
        }
        case GO_LEGION_GATE:
        {
            legionGUID = go->GetGUID();
            break;
        }
        }
    }

    void NextStep()
    {
        TC_LOG_ERROR("server.worldserver", "====================scenario_artifact_ruins_of_falanaar  NextStep  %u====================== ", StepID);
        if (StepID < DATA_STAGE_8)
        {
            ++StepID;
            if (InstanceScenario* scenario = instance->GetInstanceScenario())
                scenario->CompleteStep(scenario->GetStep());
        }
        else if (StepID == DATA_STAGE_8)
        {
            if (!isComplete)
                if (InstanceScenario* scenario = instance->GetInstanceScenario())
                    scenario->CompleteStep(scenario->GetStep());

            ///COMPLETE SCENARIO
            if (InstanceScenario* scenario = instance->GetInstanceScenario())
                scenario->CompleteScenario();
        }

    }

    void SetData(uint32 type, uint32 data) override
    {
        if (data == NOT_STARTED)
        {
            InstanceScript::SetData(type, data);
            return;
        }

        InstanceScript::SetData(type, data);

        if (type == DATA_STAGE_1 && data == DONE)
        {
            NextStep();
        }
        else if (type == DATA_STAGE_2 && data == DONE)
        {
            ++FirstCount;
            TC_LOG_ERROR("server.worldserver", "====================scenario_artifact_ruins_of_falanaar  DATA_STAGE_2  %u====================== ", FirstCount);
            if (FirstCount == 2)
            {
                //open door 250632
                DoRespawnGameObject(firstdoorGUID);
                NextStep();
            }
        }
        else if (type == DATA_STAGE_3 && data == DONE)
        {
            NextStep();
            if (Creature* verstok = instance->GetCreature(verstokGUID))
                verstok->AI()->DoAction(1);
        }
        else if (type == DATA_STAGE_4 && data == DONE)
        {
            DoRespawnGameObject(legionGUID);
            NextStep();
        }
        else if (type == DATA_STAGE_5 && data == DONE)
        {
            instance->DoOnPlayers([this](Player* player)
            {
                player->GetSceneMgr().PlaySceneByPackageId(DRUID_FERAL_ACQUISTION_ARTIFACT_3_SCENE, SceneFlag::None);
            });
            NextStep();
        }
        else if (type == DATA_STAGE_6 && data == DONE)
        {
            NextStep();
            if (Creature* victim = instance->GetCreature(victimGUID))
                victim->DespawnOrUnsummon(1s);
            if (Creature* verstok2 = instance->GetCreature(verstok2GUID))
                verstok2->AI()->DoAction(1);

        }
        else if (type == DATA_STAGE_7 && data == DONE)
        {
            NextStep();
            instance->DoOnPlayers([this](Player* player)
            {
                player->GetSceneMgr().PlaySceneByPackageId(DRUID_FERAL_ACQUISTION_ARTIFACT_LOOTED_SCENE, SceneFlag::None);
            });
        }
        else if (type == DATA_STAGE_8 && data == DONE)
        {
            NextStep();
        }
    }

private:
    bool isComplete;
    ObjectGuid m_playerGUID;
    ObjectGuid verstokGUID;
    ObjectGuid firstdoorGUID;
    ObjectGuid seconddoorGUID;
    ObjectGuid legionGUID;
    ObjectGuid victimGUID;
    ObjectGuid verstok2GUID;
    uint8 StepID;
    uint8 FirstCount;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new scenario_artifact_ruins_of_falanaar_InstanceMapScript(map);
    }
};

class reach_to_stage_2 : public PlayerScript
{
public:
    reach_to_stage_2() : PlayerScript("reach_to_stage_2") {}

    void OnUpdateZone(Player* player, uint32 /*newZone*/, uint32 newArea) override
    {
        if (newArea == 8189)
            if (InstanceScript * instance = player->GetInstanceScript())
                if (instance->GetData(DATA_STAGE_1) == NOT_STARTED)
                    instance->SetData(DATA_STAGE_1, DONE);
    }
};

struct npc_ravenous_withered_107790 : public ScriptedAI
{
    npc_ravenous_withered_107790(Creature* creature) : ScriptedAI(creature) { Initialize(); }

    void Initialize()
    {
        isused = false;
        instance = me->GetInstanceScript();
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (me->IsWithinDist(who, 10.0f, false) && !isused)
            {
                isused = true;
                if (GameObject* go = player->FindNearestGameObject(250638, 15.0f))
                    player->CastSpell(go, 116401, true);

                instance->SetData(DATA_STAGE_2, DONE);
            }
    }
private:
    bool isused;
    InstanceScript * instance;
};

///250638   spell=116401 on go
class go_ruined_switch : public GameObjectScript
{
public:
    go_ruined_switch() : GameObjectScript("go_ruined_switch") { }

    class go_ruined_switch_AI : public GameObjectAI
    {
    public:
        go_ruined_switch_AI(GameObject* go) : GameObjectAI(go), isused(false) { }

        bool OnGossipHello(Player* /*player*/) override
        {
            TC_LOG_ERROR("server.worldserver", "====================go_ruined_switch  OnGossipHello  ========= ");
            if (InstanceScript * instance = me->GetInstanceScript())
            {
                if (!isused)
                {
                    isused = true;
                    instance->SetData(DATA_STAGE_2, DONE);
                }
            }

            return false;
        }

    private:
        bool isused;
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_ruined_switch_AI(go);
    }
};
///250824
class go_platform : public GameObjectScript
{
public:
    go_platform() : GameObjectScript("go_platform") { }

    class go_platform_AI : public GameObjectAI
    {
    public:
        go_platform_AI(GameObject* go) : GameObjectAI(go), isused(false) { }

        bool OnGossipHello(Player* player) override
        {
            if (InstanceScript * instance = me->GetInstanceScript())
            {
                if (!isused)
                {
                    isused = true;
                    me->GetMap()->DoOnPlayers([this](Player* target)
                    {
                        target->GetSceneMgr().PlaySceneByPackageId(DRUID_FERAL_ACQUISTION_ARTIFACT_SECOND_DOOR_SCENE, SceneFlag::None);
                    });
                    //jumpto or tele to
                    if (Creature* target = me->FindNearestCreature(107944, 50.0f, true))
                    {
                        //player->NearTeleportTo(target->GetPosition());
                        player->m_Events.AddEventAtOffset([player, target]()
                        {
                            player->TeleportTo(1612, target->GetPositionX(), target->GetPositionY(), target->GetPositionZ(), target->GetOrientation());
                        }, Milliseconds(2000));
                    }
                    //instance->SetData(DATA_STAGE_1, DONE);
                }
            }

            return false;
        }

    private:
        bool isused;
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_platform_AI(go);
    }
};

struct npc_clear_platform_107937 : public ScriptedAI
{
    npc_clear_platform_107937(Creature* creature) : ScriptedAI(creature) { Initialize(); }

    void Initialize()
    {
        instance = me->GetInstanceScript();

    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (me->IsWithinDist(who, 10.0f, false))
                if (instance->GetData(DATA_STAGE_3) == NOT_STARTED)
                    instance->SetData(DATA_STAGE_3, DONE);
    }
private:
    InstanceScript * instance;
};

struct npc_verstok_darkbough_108003 : public BossAI
{
    npc_verstok_darkbough_108003(Creature* creature) : BossAI(creature, DATA_ROF)
    {
        hp25 = false;
    }

    void Reset() override
    {
        _Reset();
        me->RemoveUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC));
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_UNINTERACTIBLE));
        events.ScheduleEvent(EVENT_SWIPE, 2000ms);
        events.ScheduleEvent(EVENT_ASHAMANES_FRENZY, Milliseconds(urand(4800, 6100)));

        hp25 = false;
    }
    enum
    {
        ACTION_INTRO = 1,
        ACTION_LEAVE = 2,
        SPELL_SWIPE = 217373, EVENT_SWIPE = 1,
        SPELL_ASHAMANES_FRENZY = 217364, EVENT_ASHAMANES_FRENZY = 2,
        SPELL_MAIM = 214429, EVENT_MAIM = 3,
        SPELL_STEALTH = 229112,
    };

    void DoAction(int32 action) override
    {
        if (action == ACTION_INTRO)
        {
            events.Reset();
            me->AI()->Talk(0);
            Position pos = me->GetNearPosition(20.0f, 0.0f);
            me->GetMotionMaster()->MovePoint(0, pos, true);
            me->RemoveUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC));
            me->SetUnitFlag(UnitFlags(UNIT_FLAG_UNINTERACTIBLE));
        }
        else if (action == ACTION_LEAVE)
        {
            events.Reset();
            me->CastSpell(me->GetVictim(), SPELL_MAIM, true);
            me->AI()->Talk(2);

            if (instance->GetData(DATA_STAGE_4) == NOT_STARTED)
                instance->SetData(DATA_STAGE_4, DONE);
            events.ScheduleEvent(EVENT_MAIM, 1000ms);
            me->DespawnOrUnsummon(4s);
        }
    }

    void DamageTaken(Unit* /*attacker*/, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
        if (me->HealthBelowPctDamaged(25, damage))
        {
            damage = 0;
            if (!hp25)
            {
                hp25 = true;
                DoAction(ACTION_LEAVE);
            }

        }
    }

    void JustEngagedWith(Unit* /*who*/) override
    {
        me->setActive(true);

        events.ScheduleEvent(EVENT_SWIPE, 2000ms);
        events.ScheduleEvent(EVENT_ASHAMANES_FRENZY, Milliseconds(urand(4800, 6100)));

        Talk(1);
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
            case EVENT_SWIPE:
            {
                if (Unit* target1 = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                    me->CastSpell(target1, SPELL_SWIPE, false);

                events.Repeat(4500ms, 5000ms);
                break;
            }
            case EVENT_ASHAMANES_FRENZY:
            {
                if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                    me->CastSpell(target, SPELL_ASHAMANES_FRENZY);

                events.Repeat(20200ms, 22200ms);
                break;
            }
            case EVENT_MAIM:
            {
                //me->CombatStop(true);
                me->GetMotionMaster()->MoveJump(0, Position(2301.8098f, 5429.521973f, 14.534f, 3.13f), 20.0f, 20.0f);

                if (GameObject* go = me->FindNearestGameObject(GO_LEGION_GATE, 50.0f))
                    go->UseDoorOrButton();
                me->SetUnitFlag(UnitFlags(UNIT_FLAG_UNINTERACTIBLE | UNIT_FLAG_IMMUNE_TO_PC));

                me->CastSpell(me, SPELL_STEALTH, true);
                break;
            }
            }
        }

        me->DoMeleeAttackIfReady();
    }

private:
    bool hp25;
};

struct npc_webmistress_shinaris_108027 : public ScriptedAI
{
    npc_webmistress_shinaris_108027(Creature* creature) : ScriptedAI(creature) { Initialize(); }

    void Initialize()
    {
        instance = me->GetInstanceScript();
    }

    void JustDied(Unit* /*killer*/) override
    {
        if (instance->GetData(DATA_STAGE_6) == NOT_STARTED)
            instance->SetData(DATA_STAGE_6, DONE);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (me->IsWithinDist(who, 60.0f, false))
                if ((instance->GetData(DATA_STAGE_4) == DONE) && (instance->GetData(DATA_STAGE_5) == NOT_STARTED))
                    instance->SetData(DATA_STAGE_5, DONE);
    }
private:
    InstanceScript * instance;
};

struct npc_verstok_darkbough_108053 : public ScriptedAI
{
    npc_verstok_darkbough_108053(Creature* creature) : ScriptedAI(creature) { Initialize(); }

    void DoAction(int32 param) override
    {
        switch (param)
        {
        case 1:
            me->Say(113191);

            me->m_Events.AddEventAtOffset([this]()
            {
                me->Say(113193);
            }, Milliseconds(3000));

            me->m_Events.AddEventAtOffset([this]()
            {
                //summon fang
                me->SummonCreature(107385, Position(2063.92f, 5403.93f, -34.7028f, 0.715101f));

                me->SummonGameObject(250386, Position(2063.78f, 5403.75f, -34.7747f, 0.7151f), QuaternionData(), Seconds(WEEK));
            }, Milliseconds(6000));

            break;
        }
    }

    void Initialize()
    {
        instance = me->GetInstanceScript();
    }
private:
    InstanceScript * instance;
};

///250386
class go_fangs_of_ashamane : public GameObjectScript
{
public:
    go_fangs_of_ashamane() : GameObjectScript("go_fangs_of_ashamane") { }

    class go_fangs_of_ashamane_AI : public GameObjectAI
    {
    public:
        go_fangs_of_ashamane_AI(GameObject* go) : GameObjectAI(go), isloot(false) { }

        void OnLootStateChanged(uint32 state, Unit* unit) override
        {
            if (state == GO_ACTIVATED && unit && !isloot)
            {
                isloot = true;
                if(Player* player= unit->ToPlayer())
                    if(!player->GetQuestObjectiveData(42430,1))
                        player->KilledMonsterCredit(107750);

                if (InstanceScript * instance = me->GetInstanceScript())
                    instance->SetData(DATA_STAGE_7, DONE);
            }
        }

    private:
        bool isloot;
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_fangs_of_ashamane_AI(go);
    }
};

struct npc_ebonfang_108115 : public ScriptedAI
{
    npc_ebonfang_108115(Creature* creature) : ScriptedAI(creature) { }

    void OnSpellClick(Unit* clicker, bool /*spellClickHandled*/) override
    {
        if (InstanceScript * instance = me->GetInstanceScript())
            if (instance->GetData(DATA_STAGE_8) == NOT_STARTED)
                instance->SetData(DATA_STAGE_8, DONE);
        if (Player* player = clicker->ToPlayer())
            player->m_Events.AddEventAtOffset([player]()
            {
                player->TeleportTo(1220, 3975.49f, 7389.64f, 23.91f, 1.575509f);
            }, Milliseconds(1000));
    }
};

void AddSC_scenario_artifact_ruins_of_falanaar()
{
    new scenario_artifact_ruins_of_falanaar();

    new reach_to_stage_2();
    RegisterCreatureAI(npc_ravenous_withered_107790);
    new go_ruined_switch();
    new go_platform();
    RegisterCreatureAI(npc_clear_platform_107937);
    RegisterCreatureAI(npc_verstok_darkbough_108003);
    RegisterCreatureAI(npc_webmistress_shinaris_108027);
    RegisterCreatureAI(npc_verstok_darkbough_108053);
    new go_fangs_of_ashamane();
    RegisterCreatureAI(npc_ebonfang_108115);
}
