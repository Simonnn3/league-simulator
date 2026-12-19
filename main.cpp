#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <vector>
#include "console_ui.h"
#include "application/CampionatoService.h"
#include "infrastructure/Database.h"

using namespace std;

static int leggiNumero() {
    string linea;
    if (!getline(cin, linea)) return -1;
    istringstream input(linea);
    int numero;
    char extra;
    if (!(input >> numero) || (input >> extra)) return -2;
    return numero;
}

static vector<string> squadrePredefinite() {
    return {"AN Brescia", "RN Savona", "Pro Recco", "Trieste PN", "CN Posillipo",
        "CC Napoli", "CC Ortigia", "SS Lazio", "Chiavari Nuoto", "Olympic Roma",
        "Roma Vis Nova", "SC Quinto", "Telimar Palermo", "De Akker Bologna"};
}

static string nomeStagioneCorrente() {
    time_t ora = time(nullptr);
    tm data = *localtime(&ora);
    int anno = data.tm_year + 1900 - (data.tm_mon < 8 ? 1 : 0);
    return to_string(anno) + "/" + to_string(anno + 1);
}

static bool creanuova() {
    string nome, data, elenco;
    cout << "Nome stagione [" << nomeStagioneCorrente() << "]: ";
    if (!getline(cin, nome)) return false;
    if (nome.empty()) nome = nomeStagioneCorrente();
    vector<Stagione> stagioni;
    if (!caricastagioni(stagioni)) return false;
    for (const Stagione& s : stagioni) {
        if (s.nome == nome) {
            cout << "Questa stagione esiste gia. Selezionala dal menu.\n";
            return false;
        }
    }
    cout << "Data inizio (AAAA-MM-GG): ";
    if (!getline(cin, data) || data.size() != 10 || data[4] != '-' || data[7] != '-') {
        cout << "Formato data non valido.\n";
        return false;
    }
    cout << "Squadre separate da virgola (Invio: elenco predefinito): ";
    if (!getline(cin, elenco)) return false;
    vector<string> nomi;
    if (elenco.empty()) nomi = squadrePredefinite();
    else {
        istringstream input(elenco);
        string nomeSquadra;
        while (getline(input, nomeSquadra, ',')) {
            size_t inizio = nomeSquadra.find_first_not_of(" \t");
            size_t fine = nomeSquadra.find_last_not_of(" \t");
            if (inizio == string::npos) continue;
            nomeSquadra = nomeSquadra.substr(inizio, fine - inizio + 1);
            if (find(nomi.begin(), nomi.end(), nomeSquadra) != nomi.end()) {
                cout << "Nome squadra duplicato.\n";
                return false;
            }
            nomi.push_back(nomeSquadra);
        }
    }
    if (nomi.size() < 2) {
        cout << "Servono almeno due squadre.\n";
        return false;
    }
    vector<Team> squadre;
    generasquadra(nomi, squadre);
    if (!preparanuovastagione(nome, data, squadre)) {
        cout << "Errore durante la creazione della stagione.\n";
        return false;
    }
    cout << "Stagione creata.\n";
    return true;
}

static void menuStagione(const Stagione& stagione) {
    vector<Team> squadre;
    vector<Partita> calendario;
    if (!caricastagione(stagione.id, squadre, calendario)) {
        cout << "Impossibile caricare squadre e calendario della stagione.\n";
        return;
    }
    while (true) {
        cout << "\nStagione: " << stagione.nome
             << "\n1. Classifica\n2. Calendario e risultati\n3. Squadre\n"
             << "4. Simula prossima giornata\n5. Simula tutte le giornate rimanenti\n"
             << "0. Torna alle stagioni\nScelta: ";
        int scelta = leggiNumero();
        if (scelta == -1 || scelta == 0) return;
        if (scelta == 1) stampaclassifica(ottieniclassifica(squadre));
        else if (scelta == 2) stampacalendario(squadre, calendario);
        else if (scelta == 3) stampasquadra(squadre);
        else if (scelta == 4 || scelta == 5) {
            int giocate = 0;
            while (true) {
                int giornata = 0;
                for (const Partita& p : calendario)
                    if (!p.partitaGiocata && (giornata == 0 || p.giornata < giornata)) giornata = p.giornata;
                if (giornata == 0) {
                    if (giocate == 0) cout << "Campionato completato.\n";
                    break;
                }
                if (!giocaprossimagiornata(stagione.id, squadre, calendario)) {
                    cout << "Errore nel salvataggio dei risultati.\n";
                    break;
                }
                ++giocate;
                stampagiornata(squadre, calendario, giornata);
                if (scelta == 4) break;
            }
        } else cout << "Scelta non valida.\n";
    }
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));
    if (!apridatabase()) {
        cerr << "Errore apertura database.\n";
        return 1;
    }
    if (!creaschema()) {
        cerr << "Errore creazione schema.\n";
        chiudidatabase();
        return 1;
    }
    while (true) {
        vector<Stagione> stagioni;
        if (!caricastagioni(stagioni)) {
            cerr << "Errore caricamento stagioni.\n";
            break;
        }
        cout << "\nLEAGUE SIMULATOR\n";
        for (size_t i = 0; i < stagioni.size(); ++i)
            cout << i + 1 << ". " << stagioni[i].nome << " (" << stagioni[i].data_inizio << ")\n";
        cout << "N. Crea stagione (digita N)\n0. Esci\nScelta: ";
        string input;
        if (!getline(cin, input)) break;
        if (input == "n" || input == "N") { creanuova(); continue; }
        istringstream numero(input);
        int scelta;
        char extra;
        if (!(numero >> scelta) || (numero >> extra)) { cout << "Scelta non valida.\n"; continue; }
        if (scelta == 0) break;
        if (scelta > 0 && static_cast<size_t>(scelta) <= stagioni.size()) menuStagione(stagioni[scelta - 1]);
        else cout << "Scelta non valida.\n";
        if (!cin) break;
    }
    chiudidatabase();
    return 0;
}
