#include "CampionatoService.h"
#include "../infrastructure/Database.h"

void inizializzacampionato(std::vector<Team>& squadre, std::vector<Partita>& calendario) {
    creacalendario(squadre, calendario);
}

void eseguisimulazione(std::vector<Team>& squadre, std::vector<Partita>& calendario) {
    simulacampionato(squadre, calendario);
}

std::vector<Team> ottieniclassifica(const std::vector<Team>& squadre) {
    return calcolaclassifica(squadre);
}

bool caricastagione(int id_stagione, std::vector<Team>& squadre, std::vector<Partita>& calendario) {
    if (!caricasquadrestagione(id_stagione, squadre) || squadre.size() < 2) return false;
    if (!caricacalendario(id_stagione, squadre, calendario)) return false;
    if (calendario.empty()) {
        inizializzacampionato(squadre, calendario);
        if (!salvacalendario(squadre, calendario, id_stagione)) return false;
    }
    ricostruiscistatistiche(squadre, calendario);
    return true;
}

bool giocaprossimagiornata(int id_stagione, std::vector<Team>& squadre, std::vector<Partita>& calendario) {
    auto squadre_nuove = squadre;
    auto calendario_nuovo = calendario;
    if (!simulaprossimagiornata(squadre_nuove, calendario_nuovo)) return false;
    std::vector<Partita> risultati;
    for (size_t i = 0; i < calendario_nuovo.size(); ++i)
        if (!calendario[i].partitaGiocata && calendario_nuovo[i].partitaGiocata)
            risultati.push_back(calendario_nuovo[i]);
    if (!salvarisultati(id_stagione, squadre_nuove, risultati)) return false;
    squadre = std::move(squadre_nuove);
    calendario = std::move(calendario_nuovo);
    return true;
}

bool preparanuovastagione(const std::string& nome, const std::string& data, std::vector<Team>& squadre) {
    if (squadre.size() < 2) return false;
    std::vector<Partita> calendario;
    inizializzacampionato(squadre, calendario);
    return creastagionecompleta(nome, data, squadre, calendario);
}
