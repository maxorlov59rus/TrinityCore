#include "Creature.h"
#include "DB2Stores.h"
#include "GameEventSender.h"
#include "GameObject.h"
#include "InstanceScript.h"
#include "Map.h"
#include "Player.h"
#include "QuestDef.h"
#include "ReputationMgr.h"
#include "ScriptMgr.h"
#include "Unit.h"

namespace
{
constexpr uint32 NpcDenzara = 266742;
constexpr uint32 NpcKindojan = 266500;

constexpr uint32 GameEventDenzaraDefeated = 106672;
constexpr uint32 GameEventKindojanDefeated = 105425;

constexpr uint32 LabyrinthEntranceSafeLocId = 100210;
constexpr float LabyrinthEntranceX = 790.900f;
constexpr float LabyrinthEntranceY = 1024.200f;
constexpr float LabyrinthEntranceZ = 790.565f;

// Journey ("Путешествия") — Лабиринт Киндо'джана
constexpr uint32 FactionLabyrinthOfKindojan = 2836;
constexpr int32 LabyrinthJourneyReputationChamber = 100;
constexpr int32 LabyrinthJourneyReputationKindojan = 500; // подтверждено гайдом: 500 очков за победу над Киндо'джаном

constexpr uint32 QuestUnspokenDangers = 98832;
constexpr uint32 CreditEnterLabyrinth = 274919;
constexpr uint32 CreditSoulJarScenario = 276206;
constexpr uint32 CreditSoulJarBossScenario = 276207;

constexpr float KindojanSpawnX = 527.639f;
constexpr float KindojanSpawnY = 893.29f;

enum LabyrinthEncounters : uint32
{
    DATA_JUNALA = 0,
    DATA_SULLIED_REVENANT,
    DATA_SHAKURO,
    DATA_DENZARA,
    DATA_DRILL_SERGEANT,
    DATA_UNDEAD_TROLLBUNAL,
    DATA_GRUKK,
    DATA_TREASURE_HUNTER_TALTROIS,
    DATA_SHADOWHUNTER_JODIN,
    DATA_KING_OF_SOULS,
    DATA_CYNTHRA_BUTTONSMASHER,
    DATA_KINDOJAN,
    ENCOUNTER_COUNT
};

static constexpr DungeonEncounterData const labyrinthEncounters[] =
{
    { DATA_JUNALA, {{ 3526 }} },
    { DATA_SULLIED_REVENANT, {{ 3527 }} },
    { DATA_SHAKURO, {{ 3528 }} },
    { DATA_DENZARA, {{ 3556 }} },
    { DATA_DRILL_SERGEANT, {{ 3622 }} },
    { DATA_UNDEAD_TROLLBUNAL, {{ 3632 }} },
    { DATA_GRUKK, {{ 3636 }} },
    { DATA_TREASURE_HUNTER_TALTROIS, {{ 3642 }} },
    { DATA_SHADOWHUNTER_JODIN, {{ 3646 }} },
    { DATA_KING_OF_SOULS, {{ 3648 }} },
    { DATA_CYNTHRA_BUTTONSMASHER, {{ 3653 }} },
    { DATA_KINDOJAN, {{ 3548 }} }
};

void TriggerScenarioEventForPlayers(Map* map, uint32 gameEventId)
{
    map->DoOnPlayers([gameEventId](Player* player)
    {
        GameEvents::TriggerForPlayer(gameEventId, player);
    });
}

void CreditForPlayers(Map* map, uint32 credit)
{
    map->DoOnPlayers([credit](Player* player)
    {
        if (player)
            player->KilledMonsterCredit(credit);
    });
}

void AwardLabyrinthJourneyReputation(Map* map, int32 amount)
{
    if (!amount)
        return;

    FactionEntry const* faction = sFactionStore.LookupEntry(FactionLabyrinthOfKindojan);
    if (!faction)
        return;

    map->DoOnPlayers([faction, amount](Player* player)
    {
        if (player)
            player->GetReputationMgr().ModifyReputation(faction, amount);
    });
}

constexpr uint32 LabyrinthDiscoveryQuests[] = { 97131, 98602, 98603, 98604, 98605, 98606, 98607, 98608, 98609, 98610, 98611, 98612, 98613, 98614, 98615, 98616, 98617, 98618, 98619, 98620, 98621, 98622, 98623, 98624, 98625, 98626, 98627, 98628, 98629, 98630, 98631, 98632, 98633, 98634, 98635, 98636, 98637, 98638, 98639, 98640, 98641, 98648, 98649, 98650 };

void CastCriteriaSpellForPlayers(Map* map, uint32 spellId)
{
    map->DoOnPlayers([spellId](Player* player)
    {
        if (player)
            player->CastSpell(player, spellId, true);
    });
}

void TriggerCriteriaEventForPlayers(Map* map, uint32 eventId)
{
    map->DoOnPlayers([eventId](Player* player)
    {
        if (player)
            player->UpdateCriteria(CriteriaType::AnyoneTriggerGameEventScenario, eventId);
    });
}

void CompleteLabyrinthDiscoveryQuests(Map* map)
{
    map->DoOnPlayers([](Player* player)
    {
        if (!player)
            return;

        for (uint32 questId : LabyrinthDiscoveryQuests)
            player->UpdateCriteria(CriteriaType::CompleteQuest, questId);
    });
}
}

class instance_labyrinth_of_kindojan : public InstanceMapScript
{
public:
    instance_labyrinth_of_kindojan() : InstanceMapScript("instance_labyrinth_of_kindojan", 3043) { }

    struct instance_labyrinth_of_kindojan_InstanceMapScript : public InstanceScript
    {
        instance_labyrinth_of_kindojan_InstanceMapScript(InstanceMap* map) : InstanceScript(map), _kindojanSpawned(false)
        {
            SetBossNumber(ENCOUNTER_COUNT);
            LoadDungeonEncounterData(labyrinthEncounters);
            SetEntranceLocation(LabyrinthEntranceSafeLocId);
        }

        void OnPlayerEnter(Player* player) override
        {
            if (!player)
                return;

            float x = player->GetPositionX();
            float y = player->GetPositionY();
            float groundZ = instance->GetHeight(player->GetPhaseShift(), x, y, 5000.0f, true, 5000.0f);
            if (groundZ <= -100000.0f)
            {
                x = LabyrinthEntranceX;
                y = LabyrinthEntranceY;
                groundZ = LabyrinthEntranceZ;
            }
            player->NearTeleportTo(x, y, groundZ, player->GetOrientation());

            if (player->GetQuestStatus(QuestUnspokenDangers) == QUEST_STATUS_INCOMPLETE)
                player->KilledMonsterCredit(CreditEnterLabyrinth);
        }

        void OnUnitDeath(Unit* unit) override
        {
            if (!unit)
                return;

            switch (unit->GetEntry())
            {
                case 264183:
                    SetBossState(DATA_JUNALA, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 264203:
                    SetBossState(DATA_SULLIED_REVENANT, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 262930:
                    SetBossState(DATA_SHAKURO, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case NpcDenzara:
                    SetBossState(DATA_DENZARA, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    TriggerScenarioEventForPlayers(instance, GameEventDenzaraDefeated);
                    CreditForPlayers(instance, CreditSoulJarScenario);
                    SpawnKindojan(unit);
                    break;
                case 273713:
                    SetBossState(DATA_DRILL_SERGEANT, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 272655:
                    SetBossState(DATA_UNDEAD_TROLLBUNAL, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 274331:
                    SetBossState(DATA_GRUKK, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 274554:
                    SetBossState(DATA_TREASURE_HUNTER_TALTROIS, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 275050:
                    SetBossState(DATA_SHADOWHUNTER_JODIN, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 269822:
                    SetBossState(DATA_KING_OF_SOULS, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 275274:
                    SetBossState(DATA_CYNTHRA_BUTTONSMASHER, DONE);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationChamber);
                    break;
                case 271605:
                    CastCriteriaSpellForPlayers(instance, 1308804); // Fire Mask familiar
                    break;
                case 271711:
                    CastCriteriaSpellForPlayers(instance, 1308968); // Thunder Mask familiar
                    break;
                case 271714:
                    CastCriteriaSpellForPlayers(instance, 1309122); // Ice Mask familiar
                    break;
                case NpcKindojan:
                    SetBossState(DATA_KINDOJAN, DONE);
                    TriggerScenarioEventForPlayers(instance, GameEventKindojanDefeated);
                    CreditForPlayers(instance, CreditSoulJarBossScenario);
                    AwardLabyrinthJourneyReputation(instance, LabyrinthJourneyReputationKindojan);
                    TriggerCriteriaEventForPlayers(instance, 106965);
                    CastCriteriaSpellForPlayers(instance, 1314979);
                    CastCriteriaSpellForPlayers(instance, 1314984);
                    CastCriteriaSpellForPlayers(instance, 1315026);
                    CompleteLabyrinthDiscoveryQuests(instance);
                    break;
                default:
                    break;
            }
        }

        void OnCreatureCreate(Creature* creature) override
        {
            if (!creature)
                return;

            float const groundZ = instance->GetHeight(creature->GetPhaseShift(), creature->GetPositionX(), creature->GetPositionY(), 5000.0f, true, 5000.0f);
            if (groundZ > -100000.0f)
                creature->NearTeleportTo(creature->GetPositionX(), creature->GetPositionY(), groundZ, creature->GetOrientation());
        }

        void OnGameObjectCreate(GameObject* go) override
        {
            if (!go)
                return;

            float const groundZ = instance->GetHeight(go->GetPhaseShift(), go->GetPositionX(), go->GetPositionY(), 5000.0f, true, 5000.0f);
            if (groundZ > -100000.0f)
                go->Relocate(go->GetPositionX(), go->GetPositionY(), groundZ, go->GetOrientation());
        }

        void SpawnKindojan(Unit* denzara)
        {
            if (_kindojanSpawned || !denzara)
                return;

            float groundZ = instance->GetHeight(denzara->GetPhaseShift(), KindojanSpawnX, KindojanSpawnY, 5000.0f, true, 5000.0f);
            if (groundZ <= -100000.0f)
                groundZ = denzara->GetPositionZ();

            if (instance->SummonCreature(NpcKindojan, Position(KindojanSpawnX, KindojanSpawnY, groundZ, denzara->GetOrientation())))
                _kindojanSpawned = true;
        }

    private:
        bool _kindojanSpawned;
    };

    InstanceScript* GetInstanceScript(InstanceMap* map) const override
    {
        return new instance_labyrinth_of_kindojan_InstanceMapScript(map);
    }
};

class achievement_labyrinth_solo_kindojan : public AchievementCriteriaScript
{
public:
    achievement_labyrinth_solo_kindojan() : AchievementCriteriaScript("achievement_labyrinth_solo_kindojan") { }
    bool OnCheck(Player* source, Unit* /*target*/) override
    {
        return source && source->ModifierTreeSatisfied(462093);
    }
};

class achievement_labyrinth_kindojan_events : public AchievementCriteriaScript
{
public:
    achievement_labyrinth_kindojan_events() : AchievementCriteriaScript("achievement_labyrinth_kindojan_events") { }
    bool OnCheck(Player* source, Unit* /*target*/) override
    {
        return source && source->ModifierTreeSatisfied(464528);
    }
};

class achievement_labyrinth_lock_and_key : public AchievementCriteriaScript
{
public:
    achievement_labyrinth_lock_and_key() : AchievementCriteriaScript("achievement_labyrinth_lock_and_key") { }
    bool OnCheck(Player* source, Unit* /*target*/) override
    {
        return source && source->GetMapId() == 3043;
    }
};

void AddSC_instance_labyrinth_of_kindojan()
{
    new instance_labyrinth_of_kindojan();
    new achievement_labyrinth_solo_kindojan();
    new achievement_labyrinth_kindojan_events();
    new achievement_labyrinth_lock_and_key();
}
