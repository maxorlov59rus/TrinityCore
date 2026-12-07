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


#include "ScriptMgr.h"
#include "ScriptedCreature.h"
#include "ScriptedGossip.h"
#include "ScriptedEscortAI.h"
#include "SpellScript.h"
#include "SpellMgr.h"
#include "Player.h"
#include "QuestPackets.h"
#include "ScenePackets.h"
#include "GameObjectAI.h"
#include "ObjectAccessor.h"
#include "SpellAuras.h"
#include "LFGMgr.h"
#include "MotionMaster.h"
#include "ObjectMgr.h"

// 240600 - Volatile Barrel
struct go_volatile_barrel_stormheim : public GameObjectAI
{
    go_volatile_barrel_stormheim(GameObject* go) : GameObjectAI(go){}

    bool OnGossipHello(Player* player) override
    {
        SpellInfo const* spellInfo = sSpellMgr->GetSpellInfo(181981, DIFFICULTY_NONE);

        player->SetPower(POWER_ALTERNATE_POWER, player->GetPower(POWER_ALTERNATE_POWER) + sSpellMgr->GetSpellInfo(181981, DIFFICULTY_NONE)->GetEffect(EFFECT_0).BasePoints);

        for (int32 i = 0; i < sSpellMgr->GetSpellInfo(181981, DIFFICULTY_NONE)->GetEffect(EFFECT_0).BasePoints; ++i)
            player->KilledMonsterCredit(91693, ObjectGuid::Empty);

        if (player->GetPower(POWER_ALTERNATE_POWER) >= 100)
            player->CastSpell(player, 181981, true);

        return true;
    }
};

struct npc_grapple_point : public ScriptedAI
{
    npc_grapple_point(Creature* creature) : ScriptedAI(creature){}

    bool OnGossipHello(Player* player) override
    {
        if (player->GetQuestStatus(38613) == QUEST_STATUS_INCOMPLETE)
        {
            player->CastSpell(me,182467, true);
            player->GetMotionMaster()->MoveJump(182467, me->GetPosition(), 15.0f, {}, {}, {}, false);
            player->KilledMonsterCredit(91484, ObjectGuid::Empty);
        }
        return true;
    }
};

// 181981
class spell_pump_SpellScript : public SpellScript
{

    PrepareSpellScript(spell_pump_SpellScript);

    void HandleEnergize(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
        {
            caster->EnergizeBySpell(caster, GetSpellInfo(), GetSpellInfo()->GetEffect(EFFECT_0).BasePoints, POWER_ALTERNATE_POWER);
            if (Quest const* quest = sObjectMgr->GetQuestTemplate(38358))
                for (QuestObjective const& obj : quest->GetObjectives())
                    if (obj.ObjectID == 91590)
                    {
                        caster->ToPlayer()->SetQuestObjectiveData(obj, 1);
                        caster->ToPlayer()->SendQuestUpdateAddCredit(quest, ObjectGuid::Empty, obj, 1);
                    }

            if (caster->GetPower(POWER_ALTERNATE_POWER) >= 100)
                caster->ToPlayer()->KilledMonsterCredit(91590, ObjectGuid::Empty);

            if (caster->ToPlayer()->CanCompleteQuest(38358))
                caster->ToPlayer()->CompleteQuest(38358);
        }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_pump_SpellScript::HandleEnergize, EFFECT_0, SPELL_EFFECT_KILL_CREDIT);
    }
};

struct npc_apothecary_withers_91590 : public ScriptedAI
{
    npc_apothecary_withers_91590(Creature* creature) : ScriptedAI(creature) { }

void QuestAccept(Player* player, Quest const* quest)
    {
        if (quest->GetQuestId() ==38358)
            player->CastSpell(player,181970, true);
    }

    void QuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*item*/)
    {
        if (quest->GetQuestId() ==38358)
            player->RemoveAurasDueToSpell(181970);
    }
};

// 180645/transponder_pack
class spell_transponder_pack_180645_AuraScript : public AuraScript
{
    PrepareAuraScript(spell_transponder_pack_180645_AuraScript);

    void OnPeriodic(AuraEffect const* /*aurEff*/)
    {
        if (Unit* caster = GetCaster())
        {
            if (caster->ToPlayer()->GetQuestStatus(38058) == QUEST_STATUS_INCOMPLETE)
            {
                if (caster->GetPower(POWER_ALTERNATE_POWER) > caster->ToPlayer()->GetQuestObjectiveData(38058, 1))
                    for (int32 i = 0; i < (std::min(caster->GetPower(POWER_ALTERNATE_POWER), 100) - caster->ToPlayer()->GetQuestObjectiveData(38058, 1)); ++i)
                        caster->ToPlayer()->KilledMonsterCredit(90903, ObjectGuid::Empty);

                if (caster->GetPower(POWER_ALTERNATE_POWER) >= 100)
                    caster->ToPlayer()->KilledMonsterCredit(90866, ObjectGuid::Empty);

                if (caster->ToPlayer()->CanCompleteQuest(38058))
                {
                    caster->ToPlayer()->CompleteQuest(38058);
                    caster->ToPlayer()->SetPower(POWER_ALTERNATE_POWER, 0);
                }
            }
        }
    }

    void Register() override
    {
        OnEffectPeriodic += AuraEffectPeriodicFn(spell_transponder_pack_180645_AuraScript::OnPeriodic, EFFECT_1, SPELL_AURA_PERIODIC_DUMMY);
    }
};


struct npc_titan_console_96139 : public ScriptedAI
{
    npc_titan_console_96139(Creature* creature) : ScriptedAI(creature) {  }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 15.0f, false))
            {
                if (player->GetQuestStatus(39592) != QUEST_STATUS_NONE && player->GetQuestStatus(39592) == QUEST_STATUS_INCOMPLETE)
                {
                   // IsLock = true;
                    Talk(0);
                    {                        Talk(1);
                    }
                   // SetUnlock(120000);
                }
            }
        }
    }
};
//96122
//243802 Powered Console
struct go_powered_console_stormheim_243802 : public GameObjectAI
{
    go_powered_console_stormheim_243802(GameObject* go) : GameObjectAI(go) { }
    bool OnGossipHello(Player* player) override
{
    if (Creature* drugen = player->SummonCreature(96067, Position(3333.486f, 2230.95f, 315.7818f, 4.712389f), TEMPSUMMON_MANUAL_DESPAWN))
    {
        if (Creature* npc = player->SummonCreature(96144, Position(3333.486f, 2230.95f, 315.7818f, 4.712389f), TEMPSUMMON_MANUAL_DESPAWN))
        {
            drugen->CastSpell(drugen, 190758, true);
            drugen->CastSpell(drugen, 190549, true);

            npc->CastSpell(npc, 190715, true);
            drugen->DespawnOrUnsummon(Milliseconds(30000));
            npc->DespawnOrUnsummon(Milliseconds(30000));
        }
    }

    player->CastSpell(player, 197658, true);
    {    player->CastSpell(player, 197659, true);

    }
    {    player->CastSpell(player, 197660, true);

    }
    {    player->CastSpell(player, 197661, true);

    }
    {    player->CastSpell(player, 197662, true);

    }
    {    player->CastSpell(player, 197663, true);

    }
    return true;
}
};;
//243817
struct go_powered_console_stormheim_243817 : public GameObjectAI
{
    go_powered_console_stormheim_243817(GameObject* go) : GameObjectAI(go) { }
    bool OnGossipHello(Player* player) override
{
    if (Creature* npc = player->SummonCreature(96176, Position(3546.223f, 2163.617f, 233.61f, 3.11f), TEMPSUMMON_MANUAL_DESPAWN))
    {
        npc->AI()->Talk(0);
        npc->DespawnOrUnsummon(Milliseconds(30000));
    }
    if (Creature* yotnar = player->FindNearestCreature(96175, 100.0f, true))
    {
        {    yotnar->AI()->Talk(0);

        }
        {    yotnar->AI()->Talk(1);

        }
        {    yotnar->AI()->Talk(2);
    player->CastSpell(player, 190908, true);
    
    yotnar->SetReactState(REACT_AGGRESSIVE);
    yotnar->RemoveUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC));

        }
    }
    return true;
}
};;

struct npc_yotnar_96258 : public ScriptedAI
{
    npc_yotnar_96258(Creature* creature) : ScriptedAI(creature) { }

    bool GossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId)
    {
        CloseGossipMenuFor(player);
        player->TalkedToCreature(me->GetEntry(), me->GetGUID());

        if (player->GetQuestStatus(39597) != QUEST_STATUS_NONE)
        {
            player->KilledMonsterCredit(96285);
            Talk(2);
            {    Talk(3);

            }
        }

        return true;
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 25.0f, false))
            {
                if (/*!IsLock && */player->GetQuestStatus(39594) != QUEST_STATUS_NONE && player->GetQuestStatus(39594) == QUEST_STATUS_COMPLETE)
                {
                   // IsLock = true;
                    Talk(0);
                    {    Talk(1);

                    }
                   // SetUnlock(60000);
                }
            }
        }
    }
};

struct npc_yotnar_96175 : public ScriptedAI
{
    npc_yotnar_96175(Creature* creature) : ScriptedAI(creature) { }

    enum yotnar_96175_Spells
    {
        SPELL_ACTIVATE_GUARDIAN_ORB = 195765,
        SPELL_LIGHTFORGED_DEFENSE_MATRIX = 195799,
    };

    void Reset() override
    {
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC));
    }

    void DamageTaken(Unit* done_by, uint32& damage, DamageEffectType /*damageType*/, SpellInfo const* /*spellInfo*/) override
    {
     //   if (me->HealthWillBeBelowPctDamaged(10, damage))
        {
            damage = 0;
            me->SetHealth(me->GetMaxHealth());
            me->AttackStop();
            events.Reset();
            me->SetReactState(REACT_PASSIVE);
            me->SetUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC));
            Talk(3);
            me->GetMotionMaster()->MoveTargetedHome();
            {                Talk(4);
            }
            {                Talk(5);
            }

            std::list<Player*> list;
            me->GetPlayerListInGrid(list, 100.0f);
            if (!list.empty())
                for (Player* player : list)
                    player->KilledMonsterCredit(me->GetEntry());
        }
    }

    void JustEngagedWith(Unit* /*attacker*/) override
    {
        events.ScheduleEvent(SPELL_ACTIVATE_GUARDIAN_ORB, 5s);
        events.ScheduleEvent(SPELL_LIGHTFORGED_DEFENSE_MATRIX, 5s);
    }

    void UpdateAI(uint32 diff) override
    {
        if (!UpdateVictim())
            return;
        if (me->HasUnitState(UNIT_STATE_CASTING))
            return;
        events.Update(diff);
        switch (events.ExecuteEvent())
        {
        case SPELL_ACTIVATE_GUARDIAN_ORB:
        {
            DoCast(SPELL_ACTIVATE_GUARDIAN_ORB);
            events.Repeat(15s);
            break;
        }
        case SPELL_LIGHTFORGED_DEFENSE_MATRIX:
        {
            DoCast(SPELL_LIGHTFORGED_DEFENSE_MATRIX);
            events.Repeat(15s);
            break;
        }
        }
        me->DoMeleeAttackIfReady();
    }
private:
    EventMap events;
};

struct npc_vault_guardian_96282 : public ScriptedAI
{
    npc_vault_guardian_96282(Creature* creature) : ScriptedAI(creature) { }

    void Reset() override
    {
        SetCombatMovement(false);
        me->SetReactState(REACT_PASSIVE);
        me->SetUnitFlag(UnitFlags(UNIT_FLAG_IMMUNE_TO_PC | UNIT_FLAG_IMMUNE_TO_NPC));
        me->AddUnitState(UNIT_STATE_CANNOT_TURN);
    }
};

class stormheimOnCastSpellByPlayers : public PlayerScript
{
public:
    stormheimOnCastSpellByPlayers() : PlayerScript("stormheimOnCastSpellByPlayers") { }

    void OnSpellCast(Player* player, Spell* spell, bool /*skipCheck*/) override
    {
        //printf("spell = %d\n", spell->GetSpellInfo()->Id);
    }

    void OnQuestAccept(Player* player, Quest const* quest)
    {
        if (quest->GetQuestId() == 38612)
            player->CompleteQuest(38612);
    }
};

struct npc_grapple_point_92017 : public ScriptedAI
{
    npc_grapple_point_92017(Creature* creature) : ScriptedAI(creature) {  }

    void Reset() override
    {
        me->SetDisplayId(62719);
        me->SetUnitFlag(UnitFlags(UNIT_NPC_FLAG_SPELLCLICK));
        me->setActive(true);
    }

void OnSpellClick(Unit* clicker, bool /*result*/)
    {
        if (Player* player = clicker->ToPlayer())
        {
            player->SetFacingToObject(me);
            if (player->GetQuestStatus(38613) != QUEST_STATUS_NONE)
                player->KilledMonsterCredit(91484);
            if (player->GetQuestStatus(38618) != QUEST_STATUS_NONE || player->GetQuestStatus(38412) != QUEST_STATUS_NONE)
                player->KilledMonsterCredit(91728);
            player->CastSpell(player, 182546, true);
            {                player->CastSpell(me,182549, true);
                player->GetMotionMaster()->MoveJump(182549, me->GetPosition(), 20.0f, {}, {}, {}, false);
            }
}
    }
};

struct npc_dread_rider_cullen_92566 : public ScriptedAI
{
    npc_dread_rider_cullen_92566(Creature* creature) : ScriptedAI(creature) {  }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 15.0f, false))
            {
                if (/*!IsLock && */player->GetQuestStatus(38612) != QUEST_STATUS_NONE)
                {
                    //IsLock = true;
                    Talk(0);
                   // SetUnlock(120000);
                }
            }
        }
    }
};

struct npc_vethir_91249 : public ScriptedAI
{
    npc_vethir_91249(Creature* creature) : ScriptedAI(creature) {  }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 15.0f, false))
            {
                if (player->GetQuestStatus(38618) != QUEST_STATUS_NONE || player->GetQuestStatus(38412) != QUEST_STATUS_NONE)
                    player->KilledMonsterCredit(91729);
            }
        }
    }
};

struct npc_vethir_96465 : public ScriptedAI
{
    npc_vethir_96465(Creature* creature) : ScriptedAI(creature){}

    Position const Path01[3] =
    {
        { 1977.46f,2551.438f, 499.0977f },
        {2007.181f,2538.161f, 505.5903f },
        {2080.953f, 2639.094f, 676.9411f },
    };
    using Path01Size = std::extent<decltype(Path01)>;

    bool GossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId)
    {
        CloseGossipMenuFor(player);
        player->TalkedToCreature(me->GetEntry(), me->GetGUID());
        if (player->GetQuestStatus(39652) != QUEST_STATUS_NONE || player->GetQuestStatus(39652) == QUEST_STATUS_REWARDED)
        {
            player->SummonCreature(96465, me->GetPosition());
            {    player->RemoveAurasDueToSpell(46598);
    player->KilledMonsterCredit(96466);
    player->ExitVehicle();

            }
        }

        return true;
    }

    void PassengerBoarded(Unit* who, int8 seatId, bool apply) override
    {
        if (apply)
        {
            me->SetCanFly(true);
            me->SetCanFly(true);
            me->SetWalk(false);
            me->SetSpeed(MOVE_FLIGHT, 25);
            me->GetMotionMaster()->MovePath(1, false);
            me->DespawnOrUnsummon(Milliseconds(20000));
        }
    }

void IsSummonedBy(WorldObject* summoner) override
    {
        if (summoner)
            summoner->CastSpell(me,46598);
    }
};

struct npc_thrymjaris_97061 : public ScriptedAI
{
    npc_thrymjaris_97061(Creature* creature) : ScriptedAI(creature) {  }

    bool GossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId)
    {
        CloseGossipMenuFor(player);
        player->TalkedToCreature(me->GetEntry(), me->GetGUID());
        if (player->GetQuestStatus(39652) != QUEST_STATUS_NONE)
        {
            Talk(0);
            {                Talk(1);
            }
            {                Talk(2);
                player->KilledMonsterCredit(96467);
            }
        }

        return true;
    }
};
//92218  
struct npc_thrymjaris_92218 : public ScriptedAI
{
    npc_thrymjaris_92218(Creature* creature) : ScriptedAI(creature){}

    void QuestAccept(Player* player, Quest const* quest)
    {
        if (quest->GetQuestId() == 38624)
            Talk(0);
    }
};

struct npc_vethir_92302 : public ScriptedAI
{
    npc_vethir_92302(Creature* creature) : ScriptedAI(creature) {  }

    Position const Path_92302[3] =
    {
        { 2140.182f, 2582.83f, 650.22f },
        { 2447.208f, 2420.543f, 330.0511f },
        { 2740.932f, 2588.307f, 293.2005f },
    };
    using Path_92302Size = std::extent<decltype(Path_92302)>;

    Position const Path02[4] =
    {
        { 3077.25f, 2280.743f, 226.4515f },
        { 3077.25f, 2280.743f, 226.4515f },
        { 3077.25f, 2280.743f, 236.4515f },
        { 3052.059f, 2302.337f, 263.388f },
    };
    using Path02Size = std::extent<decltype(Path02)>;

    void Reset() override
    {
        _playerGuid = ObjectGuid::Empty;
    }

    void IsSummonedBy(WorldObject* summoner) override
    {
        if (summoner)
        {
            _playerGuid = summoner->ToPlayer()->GetGUID();
            me->SetCanFly(true);
            me->SetCanFly(true);
            me->SetWalk(false);
            //summoner->CastSpell(me, 46598);
            me->SetSpeed(MOVE_FLIGHT, 25);
            me->GetMotionMaster()->Clear();
            Talk(1);
            if (summoner->ToPlayer()->GetQuestStatus(38624) != QUEST_STATUS_NONE || summoner->ToPlayer()->GetQuestStatus(41950) != QUEST_STATUS_NONE || summoner->ToPlayer()->GetQuestStatus(41451) != QUEST_STATUS_NONE)
            {
                me->GetMotionMaster()->MovePath(1, false);
                summoner->ToUnit()->EnterVehicle(me, 0);
                {    if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
    {
    if (!player->IsInWorld())
    return;
    
    if (player->GetQuestStatus(38624) != QUEST_STATUS_NONE && player->GetQuestObjectiveData(38624, 3) == 150)
    {
    player->KilledMonsterCredit(91768);
    Talk(2);
    events.Reset();
    me->GetMotionMaster()->Clear();
    me->GetMotionMaster()->MovePath(99, false);
    return;
    }
    else if (player->GetQuestStatus(41950) != QUEST_STATUS_NONE && player->GetQuestObjectiveData(41950, 3) == 50)
    {
    player->KilledMonsterCredit(91768);
    Talk(2);
    events.Reset();
    me->GetMotionMaster()->Clear();
    me->GetMotionMaster()->MovePath(99, false);
    return;
    }
    else if (player->GetQuestStatus(41451) != QUEST_STATUS_NONE && player->GetQuestObjectiveData(41451, 0) == 15 && player->GetQuestObjectiveData(41451, 2) == 4)
    {
    events.Reset();
    me->GetMotionMaster()->Clear();
    me->GetMotionMaster()->MovePath(99, false);
    return;
    }
    
    if (player->GetQuestStatus(38624) != QUEST_STATUS_NONE && player->GetQuestObjectiveData(38624, 3) < 150)
    {
    Talk(1);
    me->SetCanFly(true);
    me->SetCanFly(true);
    me->SetWalk(false);
    me->GetMotionMaster()->Clear();
    me->GetMotionMaster()->MovePath(1, false);
    }
    else if (player->GetQuestStatus(41950) != QUEST_STATUS_NONE && player->GetQuestObjectiveData(41950, 3) < 50)
    {
    Talk(1);
    me->SetCanFly(true);
    me->SetCanFly(true);
    me->SetWalk(false);
    me->GetMotionMaster()->Clear();
    me->GetMotionMaster()->MovePath(1, false);
    }
    else if (player->GetQuestStatus(41451) != QUEST_STATUS_NONE && player->GetQuestObjectiveData(41451, 0) != 15 && player->GetQuestObjectiveData(41451, 2) != 4)
    {
    Talk(1);
    me->SetCanFly(true);
    me->SetCanFly(true);
    me->SetWalk(false);
    me->GetMotionMaster()->Clear();
    me->GetMotionMaster()->MovePath(1, false);
    }
    }

                }
            }
            else
            {
                me->SetSpeed(MOVE_FLIGHT, 36);
                me->GetMotionMaster()->Clear();
                me->GetMotionMaster()->MovePath(99, false);
                summoner->ToUnit()->EnterVehicle(me, 0);
                me->DespawnOrUnsummon(Milliseconds(40000));
                Talk(2);
            }

        }
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player1 = who->ToPlayer())
        {
            if (Player* player = ObjectAccessor::GetPlayer(*me, _playerGuid))
            {
                if (me->GetDistance2d(player) > 15.0f)
                {
                    me->DespawnOrUnsummon();
                }
            }
        }
    }
    EventMap events;
    ObjectGuid _playerGuid;
};

struct npc_vethir_91767 : public ScriptedAI
{
    npc_vethir_91767(Creature* creature) : ScriptedAI(creature) {  }

    void OnSpellClick(Unit* clicker, bool /*result*/)
    {
        if (Player* player = clicker->ToPlayer())
        {
            if (player->GetQuestStatus(38624) == QUEST_STATUS_INCOMPLETE || player->GetQuestStatus(41950) == QUEST_STATUS_INCOMPLETE)
            {
                player->TalkedToCreature(me->GetEntry(), me->GetGUID());
                player->KilledMonsterCredit(me->GetEntry());
                player->KilledMonsterCredit(105490);
            }
        }
    }
};
//251257 Tideskorn Harpoon Launcher kill 113891
struct go_tideskorn_harpoon_launcher_251257 : public GameObjectAI
{
    go_tideskorn_harpoon_launcher_251257(GameObject* go) : GameObjectAI(go){}

bool GossipHello(Player* player)
{
    if (!player || !me)
        return false;

    if (player->GetQuestStatus(41451) != QUEST_STATUS_NONE)
        player->KilledMonsterCredit(113891);
    return false;
}
};;

struct npc_havi_92539 : public ScriptedAI
{
    npc_havi_92539(Creature* creature) : ScriptedAI(creature) {  }

    void QuestAccept(Player* player, Quest const* quest)
    {
        if (quest->GetQuestId() == 39804)
        {
            Talk(0);
            {                Talk(1);
            }
            {                Talk(2);
            }
            {                Talk(3);
            }
        }
        if (quest->GetQuestId() == 40078)
        {
            Talk(4);
            {                Talk(5);
            }
            {                Talk(6);
            }
        }
    }

    void QuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*item*/)
    {
        if (quest->GetQuestId() == 40078)
            Talk(7);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 15.0f, false))
            {
                if (/*!IsLock && */player->GetQuestStatus(39803) != QUEST_STATUS_NONE)
                {
                   // IsLock = true;
                    me->Say(98439);
                    {                        me->Say(98440);
                    }
                    {                        me->Say(98441);
                    }
                    {                        me->Say(98442);
                    }
                   // SetUnlock(120000);
                }
            }
        }
    }
};

struct npc_ironhorn_buck_98230 : public ScriptedAI
{
    npc_ironhorn_buck_98230(Creature* creature) : ScriptedAI(creature) {  }

    void Reset() override
    {
        me->SetUnitFlag(UnitFlags(UNIT_NPC_FLAG_SPELLCLICK));
    }

    void OnSpellClick(Unit* clicker, bool /*result*/)
    {
        if (Player* player = clicker->ToPlayer())
            if (player->GetQuestStatus(39804) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(97340);
    }
};

struct npc_vydhar_93231 : public ScriptedAI
{
    npc_vydhar_93231(Creature* creature) : ScriptedAI(creature) {  }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 15.0f, false))
            {
                if (/*!IsLock && */player->GetQuestStatus(39796) != QUEST_STATUS_NONE)
                {
                   // IsLock = true;
                    Talk(0);
                  //  SetUnlock(120000);
                }
            }
        }
    }
};

struct npc_runestone_93343 : public ScriptedAI
{
    npc_runestone_93343(Creature* creature) : ScriptedAI(creature) {  }

    void Reset() override
    {
        me->SetUnitFlag(UnitFlags(UNIT_NPC_FLAG_SPELLCLICK));
    }

    void OnSpellClick(Unit* clicker, bool /*result*/)
    {
        if (Player* player = clicker->ToPlayer())
        {
            if (player->GetQuestStatus(38778) == QUEST_STATUS_INCOMPLETE)
            {
                player->KilledMonsterCredit(93196);
                switch (me->GetEntry())
                {
                case 93182:
                    player->KilledMonsterCredit(93185);
                    break;
                case 93343:
                    player->KilledMonsterCredit(93341);
                    break;
                case 93342:
                    player->KilledMonsterCredit(93340);
                    break;
                default:
                    break;
                }
            }
        }
    }
};
//191993/returning-spirit
class spell_returning_spirit_quest_39791 : public SpellScript
{
    PrepareSpellScript(spell_returning_spirit_quest_39791);

    void HandleDummy(SpellEffIndex /*effIndex*/)
    {
        if (Unit* caster = GetCaster())
            if (Unit* target = GetExplTargetUnit())
                if (target->GetEntry() == 93094)
                {
                    target->RemoveAura(191995);
                    caster->ToPlayer()->KilledMonsterCredit(97254);
                    target->KillSelf();
                }
    }

    void Register() override
    {
        OnEffectHitTarget += SpellEffectFn(spell_returning_spirit_quest_39791::HandleDummy, EFFECT_0, SPELL_EFFECT_APPLY_AURA);
    }
};
//244450 Rune of Reformation
struct go_rune_of_reformation_244450 : public GameObjectAI
{
    go_rune_of_reformation_244450(GameObject* go) : GameObjectAI(go){}

bool GossipHello(Player* player)
{
    if (!player || !me)
        return false;

    if (player->GetQuestStatus(38815) != QUEST_STATUS_NONE)
        player->KilledMonsterCredit(97281);
    return false;
}
};;

struct npc_lady_sylvanas_windrunner_97695 : public ScriptedAI
{
    npc_lady_sylvanas_windrunner_97695(Creature* creature) : ScriptedAI(creature) {  }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 15.0f, false))
            {
                if (/*!IsLock && */player->GetQuestStatus(39848) != QUEST_STATUS_NONE)
                {
                   // IsLock = true;
                    player->KilledMonsterCredit(97696);
                    Talk(0);
                    {                        Talk(1);
                    }
                    {                        Talk(2);
                    }
                 //   SetUnlock(120000);
                }

                if (/*!IsLock && */player->GetQuestStatus(38882) != QUEST_STATUS_NONE)
                {
                  //  IsLock = true;
                    player->KilledMonsterCredit(94915);
                    player->CastSpell(player, 205552, true);

                    {
                        player->CastSpell(player, 205553, true);
}
                    player->CastSpell(player, 205551, true);//495
                  //  SetUnlock(120000);
                }
            }
        }
    }
};
//244559 Helya's Altar    98487
struct go_helyas_altar_244559 : public GameObjectAI
{
    go_helyas_altar_244559(GameObject* go) : GameObjectAI(go) { }

bool OnGossipSelect(Player* player, uint32 /*sender*/, uint32 /*action*/) override
{
    if (!player || !me)
        return false;

    if (player->GetQuestStatus(39848) != QUEST_STATUS_NONE)
    {
        if (Creature* helyas = player->FindNearestCreature(91387, 200.0f, true))
            helyas->Say(98487);
        player->KilledMonsterCredit(97479);
    }

    if (player->GetQuestStatus(39855) != QUEST_STATUS_NONE)
    {
        if (Creature* ashildir = player->FindNearestCreature(97664, 200.0f, true))
        {
            ashildir->AI()->Talk(0);
            {    ashildir->AI()->Talk(1);

            }
            {    ashildir->AI()->Talk(2);

            }
            {    player->CastSpell(player, 212919, true);
    player->KilledMonsterCredit(97487);

            }
            {    player->CastSpell(player, 192669, true);

            }
            {    player->CastSpell(player, 192670, true);

            }
        }
    }

    return false;
}

void OnQuestAccept(Player* player, Quest const* quest) override
{
    if (quest->GetQuestId() == 39857)
        if (Creature* helyas = player->FindNearestCreature(91387, 200.0f, true))
            helyas->Say(98489);
    }
};;
//97480 97558
struct npc_ashildir_97480 : public ScriptedAI
{
    npc_ashildir_97480(Creature* creature) : ScriptedAI(creature){}

    void QuestReward(Player* player, Quest const* quest, LootItemType /*type*/, uint32 /*item*/)
    {
        if (quest->GetQuestId() == 39853)
            me->Say(98494);
    }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 15.0f, false))
            {
                if (/*!IsLock && */player->GetQuestStatus(39857) != QUEST_STATUS_NONE && me->GetEntry() == 97480)
                {
                   // IsLock = true;
                    Talk(0);
                   // SetUnlock(120000);
                }
            }
        }
    }
};

struct npc_drowning_valkyra_97469 : public ScriptedAI
{
    npc_drowning_valkyra_97469(Creature* creature) : ScriptedAI(creature) {  }

    void Reset() override
    {
        me->SetUnitFlag(UnitFlags(UNIT_NPC_FLAG_SPELLCLICK));
    }

    void OnSpellClick(Unit* clicker, bool /*result*/)
    {
        if (Player* player = clicker->ToPlayer())
        {
            if (player->GetQuestStatus(39851) == QUEST_STATUS_INCOMPLETE)
            {
                if (me->HasAura(192388))
                    me->RemoveAurasDueToSpell(192388);
                player->KilledMonsterCredit(97472);

                Talk(0);
                {                    Talk(1);
                }
                {                    Talk(2);
                  //  me->GetMotionMaster()->MoveAwayAndDespawn(20.0f, 10000);
                }
            }
        }
    }
};

struct npc_forsaken_catapult_95212 : public ScriptedAI
{
    npc_forsaken_catapult_95212(Creature* creature) : ScriptedAI(creature) {  }

    void Reset() override
    {
        me->SetUnitFlag(UnitFlags(UNIT_NPC_FLAG_SPELLCLICK));
    }

void OnSpellClick(Unit* clicker, bool /*result*/)
    {
        if (Player* player = clicker->ToPlayer())
            player->CastSpell(player,189100, true);
    }
};

struct npc_lady_sylvanas_windrunner_94227 : public ScriptedAI
{
    npc_lady_sylvanas_windrunner_94227(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
        {
            if (me->IsWithinDist(player, 15.0f, false))
            {
                if (/*!IsLock &&*/ player->GetQuestStatus(39154) != QUEST_STATUS_NONE)
                {
                   // IsLock = true;
                    if (Creature* areiel = player->FindNearestCreature(92803, 50.0f, true))
                    {
                        me->Say(97224);
                        {                            areiel->Say(97225);
                        }
                        {                            me->Say(97226);
                        }
                        {                            areiel->Say(97227);
                        }
                    }
                    //SetUnlock(120000);
                }
            }
        }
    }
};

//251561,251560,251559,251558,251557,242673
struct go_engraved_shield_quest_38878 : public GameObjectAI
{
    go_engraved_shield_quest_38878(GameObject* go) : GameObjectAI(go) { }

bool GossipHello(Player* player)
{
    if (player->GetQuestStatus(38878) != QUEST_STATUS_NONE)
        player->KilledMonsterCredit(109346);
    return false;
}
};;

struct npc_statue_94393 : public ScriptedAI
{
    npc_statue_94393(Creature* creature) : ScriptedAI(creature){}

    bool GossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId)
    {
        CloseGossipMenuFor(player);
        player->TalkedToCreature(me->GetEntry(), me->GetGUID());
        if (player->GetQuestStatus(39155) != QUEST_STATUS_NONE)
        {
            player->CastSpell(player, 187829, true);
            me->CastSpell(me, 187830, true);
            //187830 94764
            if (Creature* ashildir = player->FindNearestCreature(94764, 50.0f, true))
            {
                ashildir->AI()->Talk(0, player);
                {    ashildir->AI()->Talk(1, player);

                }
                {    ashildir->AI()->Talk(2, player);

                }
                {    ashildir->AI()->Talk(3, player);
    player->KilledMonsterCredit(94477);

                }
                {    ashildir->DespawnOrUnsummon();

                }
            }
            //187860 94769
        }

        return true;
    }
};

struct npc_vethir_97979 : public ScriptedAI
{
    npc_vethir_97979(Creature* creature) : ScriptedAI(creature) { }

    void MoveInLineOfSight(Unit* who) override
    {
        if (Player* player = who->ToPlayer())
            if (me->IsWithinDist(player, 15.0f, false))
                if (player->GetQuestStatus(40002) != QUEST_STATUS_NONE && player->HasItemCount(129106, 1))
                    player->KilledMonsterCredit(97981);
    }
};

struct npc_vethir_97986 : public ScriptedAI
{
    npc_vethir_97986(Creature* creature) : ScriptedAI(creature){}

    bool GossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId)
    {
        CloseGossipMenuFor(player);
        player->TalkedToCreature(me->GetEntry(), me->GetGUID());
        player->TeleportTo(WorldLocation(1220, Position(2479.33f, 951.14f, 596.141f, 3.905f)));

        return true;
    }
};

struct npc_vethir_98190 : public ScriptedAI
{
    npc_vethir_98190(Creature* creature) : ScriptedAI(creature) {  }

    bool GossipSelect(Player* player, uint32 /*menuId*/, uint32 gossipListId)
    {
        CloseGossipMenuFor(player);
        player->TalkedToCreature(me->GetEntry(), me->GetGUID());
        player->TeleportTo(WorldLocation(1220, Position(2518.36f, 977.15f, 233.274f, 3.97f)));

        return true;
    }
};

void AddSC_stormheim()
{
    RegisterGameObjectAI(go_volatile_barrel_stormheim);
    RegisterCreatureAI(npc_grapple_point);
    RegisterSpellScript(spell_pump_SpellScript);
    
    RegisterCreatureAI(npc_apothecary_withers_91590);
    RegisterSpellScript(spell_transponder_pack_180645_AuraScript);

    RegisterCreatureAI(npc_titan_console_96139);
    RegisterGameObjectAI(go_powered_console_stormheim_243802);
    RegisterGameObjectAI(go_powered_console_stormheim_243817);
    RegisterCreatureAI(npc_yotnar_96258);
    RegisterCreatureAI(npc_yotnar_96175);

    RegisterCreatureAI(npc_vault_guardian_96282);
    new stormheimOnCastSpellByPlayers();
    RegisterCreatureAI(npc_grapple_point_92017);
    RegisterCreatureAI(npc_dread_rider_cullen_92566);
    RegisterCreatureAI(npc_vethir_91249);
    RegisterCreatureAI(npc_vethir_96465);
    RegisterCreatureAI(npc_thrymjaris_97061);
    RegisterCreatureAI(npc_thrymjaris_92218);
    RegisterCreatureAI(npc_vethir_92302);
    RegisterCreatureAI(npc_vethir_91767);
    RegisterGameObjectAI(go_tideskorn_harpoon_launcher_251257);
    RegisterCreatureAI(npc_havi_92539);
    RegisterCreatureAI(npc_ironhorn_buck_98230);
    RegisterCreatureAI(npc_vydhar_93231);
    RegisterCreatureAI(npc_runestone_93343);
    RegisterSpellScript(spell_returning_spirit_quest_39791);
    RegisterGameObjectAI(go_rune_of_reformation_244450);
    RegisterCreatureAI(npc_lady_sylvanas_windrunner_97695);
    RegisterGameObjectAI(go_helyas_altar_244559);
    RegisterCreatureAI(npc_ashildir_97480);
    RegisterCreatureAI(npc_drowning_valkyra_97469);
    RegisterCreatureAI(npc_forsaken_catapult_95212);
    RegisterCreatureAI(npc_lady_sylvanas_windrunner_94227);
    RegisterGameObjectAI(go_engraved_shield_quest_38878);
    RegisterCreatureAI(npc_statue_94393);
    RegisterCreatureAI(npc_vethir_97979);

    RegisterCreatureAI(npc_vethir_97986);
    RegisterCreatureAI(npc_vethir_98190);
}
