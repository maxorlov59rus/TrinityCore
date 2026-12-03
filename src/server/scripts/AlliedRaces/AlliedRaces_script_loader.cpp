/*
 * Project Aurora for Trinity Core — 2026. Авторские права защищены.
 * AlliedRaces/AlliedRaces_script_loader.cpp — лоадер модуля AlliedRaces.
 *
 * Скрипты модуля собираются CollectAndAddSourceFiles из файлов верхнего уровня
 * каталога модуля; этот файл обязан лежать здесь, а не в подкаталоге, иначе
 * AddAlliedRacesScripts() остаётся неразрешённым символом при линковке.
 */

void AddSC_AlliedRaces();
void AddSC_AlliedRacesGossip();
void AddSC_AlliedRacesQuests();
void AddSC_AlliedRacesStart();
void AddSC_AlliedRacesIntroQuests();
void AddSC_SoloDungeon();
void AddSC_PlayerBalance();

void AddAlliedRacesScripts()
{
    AddSC_AlliedRaces();
    AddSC_AlliedRacesGossip();
    AddSC_AlliedRacesQuests();
    AddSC_AlliedRacesStart();
    AddSC_AlliedRacesIntroQuests();
    AddSC_SoloDungeon();
    AddSC_PlayerBalance();
}
