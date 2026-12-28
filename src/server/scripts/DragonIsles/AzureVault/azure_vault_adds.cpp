/*
 * This file is part of the TrinityCore Project. See AUTHORS file for Copyright information
 * GNU GPL v2 or later
 */

#include "Creature.h"
#include "GameObject.h"
#include "GameObjectAI.h"
#include "ScriptedCreature.h"
#include "ScriptMgr.h"
#include "azure_vault.h"

// Azure Vault adds - shared combat AI (entry-specific mechanics are layered on top)
struct npc_azure_vault_add : public ScriptedAI
{
    npc_azure_vault_add(Creature* creature) : ScriptedAI(creature) { }
};

class go_azure_vault_object : public GameObjectScript
{
public:
    go_azure_vault_object() : GameObjectScript("go_azure_vault_object") { }

    struct go_azure_vault_objectAI : public GameObjectAI
    {
        go_azure_vault_objectAI(GameObject* go) : GameObjectAI(go) { }
    };

    GameObjectAI* GetAI(GameObject* go) const override
    {
        return new go_azure_vault_objectAI(go);
    }
};

void AddSC_azure_vault_adds()
{
    RegisterAzureVaultCreatureAI(npc_azure_vault_add);
    new go_azure_vault_object();
}
