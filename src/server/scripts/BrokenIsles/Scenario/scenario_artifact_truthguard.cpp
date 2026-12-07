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
#include "Map.h"
#include "MotionMaster.h"
#include "PhasingHandler.h"
#include "Player.h"
#include "SceneMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "TaskScheduler.h"
#include "TemporarySummon.h"

enum
{
    DATA_Stormheim     = 0,
    DATA_STAGE_1 = 1,
    DATA_STAGE_2 = 2,
    DATA_STAGE_3 = 3,
    DATA_STAGE_4 = 4,
    DATA_STAGE_5 = 5,
    DATA_STAGE_6 = 6,
    DATA_MAX_ENCOUNTERS = 7,
    NORMAL_PHASE = 169,
    NPC_ORIK_TRUEHEART = 105910,
    QUEST_TRUTHGUARD = 42017,
    SPELL_TRUTHGUARD_LOOTED_SCENE = 1259,
};

enum CriteriaTrees
{
    //CLASS_PALADIN
    CRITERIA_TREE_YOU_VE_ARRIVED_AT_SHIELD_S_REST_MEET_UP_WITH_ORIK_AND_PREPARE_TO_ENTER_THE_TOMB = 47433,
    CRITERIA_TREE_INSIDE_THE_TOMB_LIES_THE_SHRINE_OF_THE_TRUTHGUARD_OVERCOME_ANY_DEFENSES_AND_FIND_THE_SHRINE = 47435,
    CRITERIA_TREE_THE_DOOR_TO_THE_SHRINE_IS_THE_FIRST_TRIAL_SURVIVE_ITS_TEST = 47505,
    CRITERIA_TREE_THE_WAY_IS_OPEN_AND_THE_SHRINE_AWAITS_THE_SHIELD_IS_BELOW_SOMEWHERE_FIND_IT = 47521,
    CRITERIA_TREE_YRGRIM_WIELDER_OF_THE_TRUTHGUARD_HAS_CHALLENGED_YOU_TO_A_TRIAL_BY_COMBAT_COMPLETE_THE_TRIAL_TO_EARN_HIS_RESPECT = 47523,
    CRITERIA_TREE_THE_TRIAL_IS_OVER_TAKE_UP_THE_TRUTHGUARD = 47525,
    //CLASS_HUNTER
    CRITERIA_TREE_SPEAK_WITH_GRIF_AND_MEET_HIS_VRYKUL_GUIDE_PRUSTAGA = 47167,
    CRITERIA_TREE_FIND_THE_ENTRANCE_TO_THE_TOMB_OF_WARLORD_VOLUND_INSIDE_THE_TOMB_OF_ANCIENT_KINGS = 47215,
    CRITERIA_TREE_ASSIST_PRUSTAGA_IN_OPENING_THE_DOOR_TO_VOLUND_S_TOMB = 47217,
    CRITERIA_TREE_SCOUR_VOLUND_S_HOARD_FOR_A_SIGN_OF_TITANSTRIKE = 47178,
    CRITERIA_TREE_WARLORD_VOLUND_SEEKS_TO_STOP_YOU_FROM_CLAIMING_TITANSTRIKE = 47556,
    CRITERIA_TREE_USE_THE_TELEPORTATION_PAD_TO_JOIN_MIMIRON_IN_ULDUAR = 47558,
    //CLASS_WARRIOR
    CRITERIA_TREE_FIND_MAGNAR_S_TOMB_WITH_HRUTHNIR = 45335,
    CRITERIA_TREE_DEFEAT_THE_LEGION_FORCES = 45337,
    CRITERIA_TREE_FIND_MAGNAR_S_RESTING_PLACE_WITHIN_THE_TOMB = 44568,
    CRITERIA_TREE_DEFEND_HRUTHNIR_FROM_MAGNAR_S_FORCES = 44570,
    CRITERIA_TREE_DEFEAT_MAGNAR_ICEBREAKER = 45762,
    CRITERIA_TREE_THE_SWORD_AND_SHIELD_ARE_YOURS_CLAIM_THEM = 44572,
};

enum
{
    ScenarioID = 1108,
};

class scenario_artifact_truthguard : public InstanceMapScript
{
public:
    scenario_artifact_truthguard() : InstanceMapScript("scenario_artifact_truthguard", 1495) { }

    struct scenario_paladin_truthguard : public InstanceScript
    {
        scenario_paladin_truthguard(InstanceMap* map) : InstanceScript(map) { }

        void Create() override
        {
            InstanceScript::Create();

            SetBossNumber(DATA_MAX_ENCOUNTERS);
            SetData(DATA_Stormheim, NOT_STARTED);
            for (uint8 i = 1; i < 6; ++i)
                SetData(i, NOT_STARTED);
            StepID = DATA_STAGE_1;
            isComplete = false;
            FirstCount = 0;
            m_playerGUID = ObjectGuid::Empty;
        }

        void OnPlayerEnter(Player* player) override
        {
            InstanceScript::OnPlayerEnter(player);
            if (player->GetMapId() == 1495)
            {
                m_playerGUID = player->GetGUID();
                PhasingHandler::AddPhase(player, NORMAL_PHASE, false);
            }
        }

        void NextStep()
        {
            TC_LOG_ERROR("server.worldserver", " === scenario_paladin_truthguard  NextStep  %u === ", StepID);
            if (StepID < DATA_STAGE_6)
            {
                ++StepID;
                if (InstanceScenario* scenario = instance->GetInstanceScenario())
                    scenario->CompleteStep(scenario->GetStep());
            }
            else if (StepID == DATA_STAGE_6)
            {
                if (!isComplete)
                    if (InstanceScenario* scenario = instance->GetInstanceScenario())
                        scenario->CompleteStep(scenario->GetStep());

                // COMPLETE SCENARIO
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
                NextStep();
            }
            else if (type == DATA_STAGE_3 && data == DONE)
            {
                NextStep();
            }
            else if (type == DATA_STAGE_4 && data == DONE)
            {
                NextStep();
            }
            else if (type == DATA_STAGE_5 && data == DONE)
            {
                NextStep();
            }
            else if (type == DATA_STAGE_6 && data == DONE)
            {
                NextStep();
                instance->DoOnPlayers([this](Player* player)
                {
                    player->GetSceneMgr().PlayScene(SPELL_TRUTHGUARD_LOOTED_SCENE);
                });
            }
        }

    private:
        uint8 StepID;
        bool isComplete;
        ObjectGuid m_playerGUID;
        uint8 FirstCount;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new scenario_paladin_truthguard(map);
    }
};

struct npc_orik_trueheart_105910 : public ScriptedAI
{
    npc_orik_trueheart_105910(Creature* creature) : ScriptedAI(creature) { instance = creature->GetInstanceScript(); }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (who->IsWithinDist(player, 15.0f, false))
            {
                if (instance->GetData(DATA_STAGE_1) == NOT_STARTED)
                {
                    IsLock = true;
                    Talk(0);
                    me->m_Events.AddEventAtOffset([this]()
                    {
                        if (Creature* kato = me->FindNearestCreature(105694, 25.0f, true))
                            kato->AI()->Talk(0);
                    }, Milliseconds(6000));
                    me->m_Events.AddEventAtOffset([this]()
                    {
                        Talk(1);
                    }, Milliseconds(12000));
                    me->m_Events.AddEventAtOffset([this, player]()
                    {
                        Talk(2, player);
                        if (instance->GetData(DATA_STAGE_1) == NOT_STARTED)
                            instance->SetData(DATA_STAGE_1, DONE);
                        me->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, me->GetFollowAngle());
                        if (Creature* kato = me->FindNearestCreature(105694, 25.0f, true))
                            kato->GetMotionMaster()->MoveFollow(player, PET_FOLLOW_DIST, kato->GetFollowAngle());
                    }, Milliseconds(18000));
                }
            }
        }
    }
private:
    InstanceScript* instance;
    bool IsLock = false;
};

class go_truthguard_249420 : public GameObjectScript
{
public:
    go_truthguard_249420() : GameObjectScript("go_truthguard") { }

    class go_truthguard_249420_AI : public GameObjectAI
    {
    public:
        go_truthguard_249420_AI(GameObject* go) : GameObjectAI(go), isloot(false) { }

        void OnLootStateChanged(uint32 state, Unit* unit) override
        {
            if (state == GO_ACTIVATED && unit && !isloot)
            {
                isloot = true;
                if (Player* player = unit->ToPlayer())
                    if (!player->GetQuestObjectiveData(QUEST_TRUTHGUARD, 1))
                        player->KilledMonsterCredit(105891);

                if (InstanceScript* instance = me->GetInstanceScript())
                    instance->SetData(DATA_STAGE_6, DONE);
            }
        }

    private:
        bool isloot;
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_truthguard_249420_AI(go);
    }
};

//spell summon 209953
//spell npc105968 210976
//spell 204224
void AddSC_scenario_artifact_truthguard()
{
    new scenario_artifact_truthguard();
    RegisterCreatureAI(npc_orik_trueheart_105910);
    new go_truthguard_249420();
}
