#include "EventMap.h"
#include "Map.h"
#include "Player.h"
#include "QuestDef.h"
#include "SceneMgr.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace
{
constexpr uint32 NpcImperatus = 244088;
constexpr uint32 QuestLightsLastStand = 86852;
constexpr uint32 ScenePackageTheSunwell = 4582;

// Confirmed on Warcraft Wiki (warcraft.wiki.gg/wiki/Imperatus):
// Null Seekers, Umbral Beam, Void Overflow.
constexpr uint32 SPELL_NULL_SEEKERS  = 1269990;
constexpr uint32 SPELL_UMBRAL_BEAM   = 1269936;
constexpr uint32 SPELL_VOID_OVERFLOW = 1270084;
}

enum ImperatusEvents : uint32
{
    EVENT_NULL_SEEKERS = 1,
    EVENT_UMBRAL_BEAM,
    EVENT_VOID_OVERFLOW
};

class boss_imperatus : public CreatureScript
{
public:
    boss_imperatus() : CreatureScript("boss_imperatus") { }

    struct boss_imperatusAI : public ScriptedAI
    {
        explicit boss_imperatusAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override
        {
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_NULL_SEEKERS, 8000ms);
            events.ScheduleEvent(EVENT_UMBRAL_BEAM, 12000ms);
            events.ScheduleEvent(EVENT_VOID_OVERFLOW, 16000ms);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Map* map = me->GetMap())
            {
                map->DoOnPlayers([](Player* player)
                {
                    if (player && player->GetQuestStatus(QuestLightsLastStand) == QUEST_STATUS_INCOMPLETE)
                    {
                        player->KilledMonsterCredit(NpcImperatus);
                        player->GetSceneMgr().PlaySceneByPackageId(ScenePackageTheSunwell, SceneFlag::PlayerNonInteractablePhased, nullptr);
                    }
                });
            }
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
                    case EVENT_NULL_SEEKERS:
                        DoCastSelf(SPELL_NULL_SEEKERS);
                        events.Repeat(16000ms);
                        break;
                    case EVENT_UMBRAL_BEAM:
                        DoCastVictim(SPELL_UMBRAL_BEAM);
                        events.Repeat(22000ms);
                        break;
                    case EVENT_VOID_OVERFLOW:
                        if (Unit* target = SelectTarget(SelectTargetMethod::Random, 0, 0.0f, true))
                            DoCast(target, SPELL_VOID_OVERFLOW);
                        events.Repeat(26000ms);
                        break;
                    default:
                        break;
                }
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        EventMap events;
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new boss_imperatusAI(creature);
    }
};

void AddSC_boss_imperatus()
{
    new boss_imperatus();
}
