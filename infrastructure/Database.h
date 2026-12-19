#pragma once

#include <sqlite3.h>
#include "../Team.h"
#include "../campionato.h"

bool apridatabase();
void chiudidatabase();
bool creaschema();

bool salvasquadre(std::vector<Team>& squadre);
bool caricasquadre(std::vector<Team>& squadre);

bool creastagione(const std::string& nome, const std::string& data_inizio, int& id_stagione);
bool salvastagionesquadre(const std::vector<Team>& squadre, int id_stagione);
bool salvacalendario(const std::vector<Team>& squadre, const std::vector<Partita>& calendario, int id_stagione);

struct Stagione {
    int id;
    std::string nome;
    std::string data_inizio;
};

bool caricastagioni(std::vector<Stagione>& stagioni);
bool caricasquadrestagione(int id_stagione, std::vector<Team>& squadre);
bool caricacalendario(int id_stagione, const std::vector<Team>& squadre, std::vector<Partita>& calendario);
bool salvarisultati(int id_stagione, const std::vector<Team>& squadre, const std::vector<Partita>& calendario);
bool creastagionecompleta(const std::string& nome, const std::string& data_inizio,
    std::vector<Team>& squadre, const std::vector<Partita>& calendario);
