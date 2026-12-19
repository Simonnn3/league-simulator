#include "Team.h"
#include "campionato.h" 
#include <cstdlib>
#include <algorithm>
#include <utility>

using namespace std;

void creacalendario(const vector<Team>& squadre, vector<Partita>& Calendario) {
    Calendario.clear();
    if (squadre.size() < 2) return;

    vector<int> indiciSquadre;

    for (int i = 0; i < squadre.size(); i++) {
        indiciSquadre.push_back(i);
    }

    if (indiciSquadre.size() % 2 != 0) {
        indiciSquadre.push_back(-1);
    }

    int numeroSquadre = indiciSquadre.size();
    int giornateAndata = numeroSquadre - 1;
    int partitePerGiornata = numeroSquadre / 2;

    for (int giornata = 1; giornata <= giornateAndata; giornata++) {

        for (int i = 0; i < partitePerGiornata; i++) {
            int casa = indiciSquadre[i];
            int trasferta = indiciSquadre[numeroSquadre - 1 - i];

            if (casa == -1 || trasferta == -1) {
                continue;
            }

            Partita nuovaPartita;
            nuovaPartita.squadraCasa = casa;
            nuovaPartita.squadraTrasferta = trasferta;
            nuovaPartita.giornata = giornata;
            nuovaPartita.partitaGiocata = false;

            Calendario.push_back(nuovaPartita);
        }

        int ultimaSquadra = indiciSquadre.back();

        for (int i = numeroSquadre - 1; i > 1; i--) {
            indiciSquadre[i] = indiciSquadre[i - 1];
        }

        indiciSquadre[1] = ultimaSquadra;
    }

    int numeroPartiteAndata = Calendario.size();

    for (int i = 0; i < numeroPartiteAndata; i++) {
        Partita ritorno;

        ritorno.squadraCasa = Calendario[i].squadraTrasferta;
        ritorno.squadraTrasferta = Calendario[i].squadraCasa;
        ritorno.giornata = Calendario[i].giornata + giornateAndata;
        ritorno.partitaGiocata = false;

        Calendario.push_back(ritorno);
    }
}

static void applicarisultato(Team& squadra1, Team& squadra2, int golsquadra1, int golsquadra2) {
    squadra1.partitegiocate++;
    squadra2.partitegiocate++;

    squadra1.golfatti += golsquadra1;
    squadra2.golfatti += golsquadra2;

    squadra1.golsubiti += golsquadra2;
    squadra2.golsubiti += golsquadra1;

    if (golsquadra1 > golsquadra2){
        squadra1.partitevinte++;
        squadra1.puntifatti += 3;
        squadra2.partiteperse++;
    }
    else if (golsquadra1 < golsquadra2){
        squadra2.partitevinte++;
        squadra2.puntifatti += 3;
        squadra1.partiteperse++;
    }
    else{
        squadra1.partitepareggiate++;
        squadra1.puntifatti += 1;
        squadra2.partitepareggiate++;
        squadra2.puntifatti += 1;
    };
}

pair<int, int> giocapartita(Team& squadra1, Team& squadra2) {
    int golsquadra1 = max(0, rand() % 21 + (squadra1.attacco - squadra2.difesa) / 10);
    int golsquadra2 = max(0, rand() % 21 + (squadra2.attacco - squadra1.difesa) / 10);
    applicarisultato(squadra1, squadra2, golsquadra1, golsquadra2);
    return {golsquadra1, golsquadra2};
}

void ricostruiscistatistiche(vector<Team>& squadre, const vector<Partita>& calendario) {
    for (Team& squadra : squadre) {
        squadra.partitegiocate = squadra.partitevinte = squadra.partitepareggiate = 0;
        squadra.partiteperse = squadra.puntifatti = squadra.golfatti = squadra.golsubiti = 0;
    }
    for (const Partita& partita : calendario) {
        if (partita.partitaGiocata)
            applicarisultato(squadre[partita.squadraCasa], squadre[partita.squadraTrasferta],
                partita.golCasa, partita.golTrasferta);
    }
}

bool simulaprossimagiornata(vector<Team>& squadre, vector<Partita>& calendario) {
    int prossima = 0;
    for (const Partita& partita : calendario)
        if (!partita.partitaGiocata && (prossima == 0 || partita.giornata < prossima))
            prossima = partita.giornata;
    if (prossima == 0) return false;
    for (Partita& partita : calendario) {
        if (partita.giornata != prossima || partita.partitaGiocata) continue;
        auto risultato = giocapartita(squadre[partita.squadraCasa], squadre[partita.squadraTrasferta]);
        partita.golCasa = risultato.first;
        partita.golTrasferta = risultato.second;
        partita.partitaGiocata = true;
    }
    return true;
}

void simulacampionato(vector<Team>& squadre, vector<Partita>& Calendario) {
    int numeroGiornate = 0;

    for (const Partita& partita : Calendario) {
        if (partita.giornata > numeroGiornate) {
            numeroGiornate = partita.giornata;
        }
    }

    for (int giornata = 1; giornata <= numeroGiornate; giornata++) {

        for (Partita& partita : Calendario) {
            if (partita.giornata == giornata && !partita.partitaGiocata) {
                auto risultato = giocapartita(
                    squadre[partita.squadraCasa], squadre[partita.squadraTrasferta]
                );

                partita.golCasa = risultato.first;
                partita.golTrasferta = risultato.second;

                partita.partitaGiocata = true;
            }
        }
    } 
}

std::vector<Team> calcolaclassifica(const std::vector<Team>& squadre){
     vector<Team> classifica;

    for (const Team& squadra : squadre){
        classifica.push_back(squadra);
    }

    sort(classifica.begin(), classifica.end(), [](const Team& a, const Team& b) {
        if (a.puntifatti != b.puntifatti) return a.puntifatti > b.puntifatti;
        if (a.golfatti - a.golsubiti != b.golfatti - b.golsubiti)
            return a.golfatti - a.golsubiti > b.golfatti - b.golsubiti;
        if (a.golfatti != b.golfatti) return a.golfatti > b.golfatti;
        return a.nome < b.nome;
    });

    return classifica;
}



