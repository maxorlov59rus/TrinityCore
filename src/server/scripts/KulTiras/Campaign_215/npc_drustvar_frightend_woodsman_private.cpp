// npc_drustvar_frightend_woodsman_private — каркас C++-скрипта TrinityCore (12.x)
// Кампания 215 «Battle for Azeroth»; ScriptName: npc_drustvar_frightend_woodsman_private
// Привязки: существо 126159 Испуганный дровосек
// TODO: реализовать механику (см. листы «Механики_треша», «Спеллы», «Механики_боссов» xlsx).
// Сгенерировано build_server_impl.py 2026_12_26; репозиторий TrinityCore2 не изменялся.

#include "ScriptMgr.h"
#include "ScriptedCreature.h"

class npc_drustvar_frightend_woodsman_private : public CreatureScript
{
public:
    npc_drustvar_frightend_woodsman_private() : CreatureScript("npc_drustvar_frightend_woodsman_private") { }

    struct npc_drustvar_frightend_woodsman_privateAI : public ScriptedAI
    {
        explicit npc_drustvar_frightend_woodsman_privateAI(Creature* creature) : ScriptedAI(creature) { }

        void Reset() override { }
    };

    CreatureAI* GetAI(Creature* creature) const override
    {
        return new npc_drustvar_frightend_woodsman_privateAI(creature);
    }
};

void AddSC_npc_drustvar_frightend_woodsman_private()
{
    new npc_drustvar_frightend_woodsman_private();
}
