#include "EventMap.h"
#include "Map.h"
#include "Player.h"
#include "QuestDef.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace
{
constexpr uint32 NpcImperatus = 244088;
constexpr uint32 QuestLightsLastStand = 86852;
constexpr uint32 SummonEntries[] = { 241615, 241617, 244047 };
}

enum ImperatusEvents : uint32
{
    EVENT_SUMMON_ADDS = 1
};

class boss_imperatus : public CreatureScript
{
public:
    boss_imperatus() : CreatureScript("boss_imperatus") { }

    struct boss_imperatusAI : public ScriptedAI
    {
        explicit boss_imperatusAI(Creature* creature) : ScriptedAI(creature), _enraged(false) { }

        void Reset() override
        {
            _enraged = false;
            events.Reset();
        }

        void JustEngagedWith(Unit* /*who*/) override
        {
            events.ScheduleEvent(EVENT_SUMMON_ADDS, 12000ms);
        }

        void JustDied(Unit* /*killer*/) override
        {
            if (Map* map = me->GetMap())
            {
                map->DoOnPlayers([](Player* player)
                {
                    if (player && player->GetQuestStatus(QuestLightsLastStand) == QUEST_STATUS_INCOMPLETE)
                        player->KilledMonsterCredit(NpcImperatus);
                });
            }
        }

        void UpdateAI(uint32 diff) override
        {
            if (!UpdateVictim())
                return;

            events.Update(diff);

            while (uint32 eventId = events.ExecuteEvent())
            {
                if (eventId == EVENT_SUMMON_ADDS)
                {
                    SummonAdds();
                    events.Repeat(18000ms);
                }
            }

            if (!_enraged && me->GetHealthPct() < 30.0f)
            {
                _enraged = true;
                SummonAdds();
                events.RescheduleEvent(EVENT_SUMMON_ADDS, 10000ms);
            }

            me->DoMeleeAttackIfReady();
        }

    private:
        void SummonAdds()
        {
            for (uint32 i = 0; i < 3; ++i)
            {
                float dx = (i == 1 ? 3.0f : (i == 2 ? -3.0f : 0.0f));
                float dy = (i == 0 ? 3.0f : -2.0f);
                me->SummonCreature(SummonEntries[i], Position(me->GetPositionX() + dx, me->GetPositionY() + dy, me->GetPositionZ(), me->GetOrientation()));
            }
        }

        EventMap events;
        bool _enraged;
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
