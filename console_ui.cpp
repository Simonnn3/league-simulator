#include "console_ui.h"
#include <iostream>

using namespace std;

void stampasquadra(const vector<Team>& squadre){
      for (const Team& squadra : squadre){
        cout << squadra.nome << endl;
        cout << "Attacco: " << squadra.attacco << endl;
        cout << "Difesa: " << squadra.difesa << endl << endl;
    }
}

void stampacalendario (const vector<Team>& squadre, const vector<Partita>& Calendario){
    int numeroGiornate = 0;

    for (const Partita& partita : Calendario) {
        if (partita.giornata > numeroGiornate) {
            numeroGiornate = partita.giornata;
        }
    }

    for (int giornata = 1; giornata <= numeroGiornate; giornata++) {
        cout << endl << "GIORNATA " << giornata << ":" << endl;

        for (const Partita& partita : Calendario) {
            if (partita.giornata == giornata) {
                cout << squadre[partita.squadraCasa].nome << " - " << squadre[partita.squadraTrasferta].nome;

                if (partita.partitaGiocata) {
                    cout << ": " << partita.golCasa << " - " << partita.golTrasferta;
                }

                cout << endl;
            }
        }
    }
}

void stampaclassifica(const vector<Team>& classifica){
    
    cout << "CLASSIFICA" << endl;
    cout << "Pos  Squadra                 G  V  N  P  GF GS  Pt" << endl;

     for (int i = 0; i < classifica.size(); i++) {
        const Team& s = classifica[i];
        cout << i + 1 << ". " << s.nome << " | " << s.partitegiocate << " | "
             << s.partitevinte << " | " << s.partitepareggiate << " | " << s.partiteperse
             << " | " << s.golfatti << ":" << s.golsubiti << " | " << s.puntifatti << " pt" << endl;
    }
}

void stampagiornata(const vector<Team>& squadre, const vector<Partita>& calendario, int giornata) {
    cout << "GIORNATA " << giornata << endl;
    for (const Partita& p : calendario) {
        if (p.giornata != giornata) continue;
        cout << squadre[p.squadraCasa].nome << " - " << squadre[p.squadraTrasferta].nome;
        if (p.partitaGiocata) cout << " : " << p.golCasa << " - " << p.golTrasferta;
        else cout << " (da giocare)";
        cout << endl;
    }
}
