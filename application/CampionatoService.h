#pragma once

#include "../Team.h"
#include "../campionato.h"
#include <vector>

void inizializzacampionato(std::vector<Team>& squadre, std::vector<Partita>& calendario);
void eseguisimulazione(std::vector<Team>& squadre, std::vector<Partita>& calendario);
std::vector<Team> ottieniclassifica(const std::vector<Team>& squadre);

bool caricastagione(int id_stagione, std::vector<Team>& squadre, std::vector<Partita>& calendario);
bool giocaprossimagiornata(int id_stagione, std::vector<Team>& squadre, std::vector<Partita>& calendario);
bool preparanuovastagione(const std::string& nome, const std::string& data, std::vector<Team>& squadre);
