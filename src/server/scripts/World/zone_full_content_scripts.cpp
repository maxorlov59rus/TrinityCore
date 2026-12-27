/*
 * Full content Midnight — C++ реализации скриптов контента кампаний/классов/Midnight.
 * Регион: World. Сгенерировано build_all_content_midnight.py 2026_12_27.
 * Репозиторий TrinityCore2 не изменялся.
 */

#include "CreatureAI.h"
#include "CreatureAIImpl.h"
#include "GameObjectAI.h"
#include "ScriptMgr.h"
#include "ScriptedCreature.h"

namespace Scripts::World::FullContent
{
struct npc_canon_maxima : public ScriptedAI
{
    explicit npc_canon_maxima(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_dance_battle_simon_sezdans : public ScriptedAI
{
    explicit npc_dance_battle_simon_sezdans(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_housing_house_upgrade : public ScriptedAI
{
    explicit npc_housing_house_upgrade(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_housing_steward : public ScriptedAI
{
    explicit npc_housing_steward(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_midnight_haniko : public ScriptedAI
{
    explicit npc_midnight_haniko(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_unquestionably_griftah : public ScriptedAI
{
    explicit npc_unquestionably_griftah(Creature* creature) : ScriptedAI(creature) { }
};

struct npc_ziggie_sparks : public ScriptedAI
{
    explicit npc_ziggie_sparks(Creature* creature) : ScriptedAI(creature) { }
};

}

void AddSC_full_content_World()
{
    using namespace Scripts::World::FullContent;

    RegisterCreatureAI(npc_canon_maxima);
    RegisterCreatureAI(npc_dance_battle_simon_sezdans);
    RegisterCreatureAI(npc_housing_house_upgrade);
    RegisterCreatureAI(npc_housing_steward);
    RegisterCreatureAI(npc_midnight_haniko);
    RegisterCreatureAI(npc_unquestionably_griftah);
    RegisterCreatureAI(npc_ziggie_sparks);
}
