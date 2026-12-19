#include "Database.h"
#include <unordered_map>

sqlite3* db = nullptr;

bool apridatabase() {

    int risultato = sqlite3_open("data/campionati.db", &db);

    if (risultato != SQLITE_OK) {
        return false;
    }
    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);

    return true;
}

void chiudidatabase() {
    if (db != nullptr) {
        sqlite3_close(db);
        db = nullptr;
    }
}

bool creaschema() {
    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS Squadre (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            nome TEXT NOT NULL UNIQUE,
            attacco INTEGER,
            difesa INTEGER
        );

        CREATE TABLE IF NOT EXISTS Stagioni (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            nome TEXT NOT NULL UNIQUE,
            data_inizio TEXT NOT NULL
        );

        CREATE TABLE IF NOT EXISTS StagioneSquadre (
            stagione_id INTEGER NOT NULL,
            squadra_id INTEGER NOT NULL,
        
            PRIMARY KEY (stagione_id, squadra_id),
        
            FOREIGN KEY (stagione_id) REFERENCES Stagioni(id),
            FOREIGN KEY (squadra_id) REFERENCES Squadre(id)
        );

        CREATE TABLE IF NOT EXISTS Partite (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            stagione_id INTEGER NOT NULL,
            squadra_casa_id INTEGER NOT NULL,
            squadra_trasferta_id INTEGER NOT NULL,
            giornata INTEGER NOT NULL,
            gol_casa INTEGER,
            gol_trasferta INTEGER,
            giocata INTEGER NOT NULL DEFAULT 0 CHECK (giocata IN (0, 1)),

            UNIQUE (stagione_id, giornata, squadra_casa_id, squadra_trasferta_id),
            CHECK (squadra_casa_id <> squadra_trasferta_id),
            FOREIGN KEY (stagione_id) REFERENCES Stagioni(id),
            FOREIGN KEY (squadra_casa_id) REFERENCES Squadre(id),
            FOREIGN KEY (squadra_trasferta_id) REFERENCES Squadre(id)
        );
    )";

    int risultato = sqlite3_exec(db, sql, nullptr, nullptr, nullptr);

    return risultato == SQLITE_OK;
}

bool salvasquadre(std::vector<Team>& squadre) {

    const char* sql = "INSERT OR IGNORE INTO Squadre (nome, attacco, difesa) VALUES (?, ?, ?)";

    sqlite3_stmt* stmt = nullptr;

    int risultato = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (risultato != SQLITE_OK) {
        return false;
    }

    const char* sql_id = "SELECT id FROM Squadre WHERE nome = ?";

    sqlite3_stmt* stmt_id = nullptr;

    risultato = sqlite3_prepare_v2(db, sql_id, -1, &stmt_id, nullptr);

    if (risultato != SQLITE_OK) {
        sqlite3_finalize(stmt);
        return false;
    }

    for (Team& squadra : squadre) {

        sqlite3_bind_text(stmt, 1, squadra.nome.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 2, squadra.attacco);
        sqlite3_bind_int(stmt, 3, squadra.difesa);

        risultato = sqlite3_step(stmt);

        if (risultato != SQLITE_DONE) {
            sqlite3_finalize(stmt);
            sqlite3_finalize(stmt_id);
            return false;
        }

        if (sqlite3_changes(db) > 0) {
            squadra.id = sqlite3_last_insert_rowid(db);
        }

        else {
            sqlite3_bind_text(stmt_id, 1, squadra.nome.c_str(), -1, SQLITE_TRANSIENT);

            risultato = sqlite3_step(stmt_id);

            if (risultato == SQLITE_ROW) {
               squadra.id = sqlite3_column_int(stmt_id, 0);
            }

            else {
                sqlite3_finalize(stmt);
                sqlite3_finalize(stmt_id);
                return false;
            }

        sqlite3_reset(stmt_id);
        sqlite3_clear_bindings(stmt_id);
        }

        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);
    }

    sqlite3_finalize(stmt);
    sqlite3_finalize(stmt_id);

    return true;
}

bool caricasquadre(std::vector<Team>& squadre) {

    const char* sql = "SELECT id, nome, attacco, difesa FROM Squadre";

    sqlite3_stmt* stmt = nullptr;

    int risultato = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (risultato != SQLITE_OK) {
        return false;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {

        Team squadra;

        squadra.id = sqlite3_column_int(stmt, 0);
        squadra.nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        squadra.attacco = sqlite3_column_int(stmt, 2);
        squadra.difesa = sqlite3_column_int(stmt, 3);

        squadre.push_back(squadra);
    }

    sqlite3_finalize(stmt);

    return true;
}

bool creastagione(const std::string& nome, const std::string& data_inizio, int& id_stagione) {

    const char* sql = "INSERT INTO Stagioni (nome, data_inizio) VALUES (?, ?)";

    sqlite3_stmt* stmt = nullptr;

    int risultato = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (risultato != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, nome.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(stmt, 2, data_inizio.c_str(), -1, SQLITE_TRANSIENT);

    risultato = sqlite3_step(stmt);

    sqlite3_finalize(stmt);

    if (risultato != SQLITE_DONE) {
        return false;
    }

    const char* sql_id = "SELECT id FROM Stagioni WHERE nome = ?";

    risultato = sqlite3_prepare_v2(db, sql_id, -1, &stmt, nullptr);

    if (risultato != SQLITE_OK) {
        return false;
    }

    sqlite3_bind_text(stmt, 1, nome.c_str(), -1, SQLITE_TRANSIENT);

    risultato = sqlite3_step(stmt);

    if (risultato == SQLITE_ROW) {
        id_stagione = sqlite3_column_int(stmt, 0);
        sqlite3_finalize(stmt);
        return true;
    }

    sqlite3_finalize(stmt);
    return false;
}

bool salvastagionesquadre(const std::vector<Team>& squadre, int id_stagione) {

    const char* sql = "INSERT OR IGNORE INTO StagioneSquadre (stagione_id, squadra_id) VALUES (?, ?)";

    sqlite3_stmt* stmt = nullptr;

    int risultato = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (risultato != SQLITE_OK) {
        return false;
    }

    for (const Team& squadra : squadre) {

        sqlite3_bind_int(stmt, 1, id_stagione);
        sqlite3_bind_int(stmt, 2, squadra.id);

        risultato = sqlite3_step(stmt);

        if (risultato != SQLITE_DONE) {
            sqlite3_finalize(stmt);
            return false;
        }

        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);
    }

    sqlite3_finalize(stmt);

    return true;
}

bool salvacalendario(const std::vector<Team>& squadre, const std::vector<Partita>& calendario, int id_stagione) {

    const char* sql = R"(
        INSERT INTO Partite
        (stagione_id, squadra_casa_id, squadra_trasferta_id, giornata, gol_casa, gol_trasferta, giocata)
        VALUES (?, ?, ?, ?, ?, ?, ?)
    )";

    sqlite3_stmt* stmt = nullptr;
    int risultato = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    if (risultato != SQLITE_OK) {
        return false;
    }

    for (const Partita& partita : calendario) {
        if (partita.squadraCasa < 0 || partita.squadraCasa >= static_cast<int>(squadre.size()) ||
            partita.squadraTrasferta < 0 || partita.squadraTrasferta >= static_cast<int>(squadre.size())) {
            sqlite3_finalize(stmt);
            return false;
        }

        const Team& squadra_casa = squadre[partita.squadraCasa];
        const Team& squadra_trasferta = squadre[partita.squadraTrasferta];

        if (squadra_casa.id <= 0 || squadra_trasferta.id <= 0) {
            sqlite3_finalize(stmt);
            return false;
        }

        sqlite3_bind_int(stmt, 1, id_stagione);
        sqlite3_bind_int(stmt, 2, squadra_casa.id);
        sqlite3_bind_int(stmt, 3, squadra_trasferta.id);
        sqlite3_bind_int(stmt, 4, partita.giornata);

        if (partita.partitaGiocata) {
            sqlite3_bind_int(stmt, 5, partita.golCasa);
            sqlite3_bind_int(stmt, 6, partita.golTrasferta);
            sqlite3_bind_int(stmt, 7, 1);
        }
        else {
            sqlite3_bind_null(stmt, 5);
            sqlite3_bind_null(stmt, 6);
            sqlite3_bind_int(stmt, 7, 0);
        }

        risultato = sqlite3_step(stmt);

        if (risultato != SQLITE_DONE) {
            sqlite3_finalize(stmt);
            return false;
        }

        sqlite3_reset(stmt);
        sqlite3_clear_bindings(stmt);
    }

    sqlite3_finalize(stmt);
    return true;
}

bool caricastagioni(std::vector<Stagione>& stagioni) {
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, "SELECT id, nome, data_inizio FROM Stagioni ORDER BY data_inizio DESC, id DESC",
        -1, &stmt, nullptr) != SQLITE_OK) return false;
    std::vector<Stagione> caricate;
    int esito;
    while ((esito = sqlite3_step(stmt)) == SQLITE_ROW) {
        caricate.push_back({sqlite3_column_int(stmt, 0),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)),
            reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2))});
    }
    sqlite3_finalize(stmt);
    if (esito != SQLITE_DONE) return false;
    stagioni = std::move(caricate);
    return true;
}

bool caricasquadrestagione(int id_stagione, std::vector<Team>& squadre) {
    const char* sql = R"(
        SELECT s.id, s.nome, s.attacco, s.difesa FROM Squadre s
        JOIN StagioneSquadre ss ON ss.squadra_id = s.id
        WHERE ss.stagione_id = ? ORDER BY s.id
    )";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, id_stagione);
    std::vector<Team> caricate;
    int esito;
    while ((esito = sqlite3_step(stmt)) == SQLITE_ROW) {
        Team squadra;
        squadra.id = sqlite3_column_int(stmt, 0);
        squadra.nome = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));
        squadra.attacco = sqlite3_column_int(stmt, 2);
        squadra.difesa = sqlite3_column_int(stmt, 3);
        caricate.push_back(squadra);
    }
    sqlite3_finalize(stmt);
    if (esito != SQLITE_DONE) return false;
    squadre = std::move(caricate);
    return true;
}

bool caricacalendario(int id_stagione, const std::vector<Team>& squadre, std::vector<Partita>& calendario) {
    std::unordered_map<int, int> indici;
    for (size_t i = 0; i < squadre.size(); ++i) indici[squadre[i].id] = static_cast<int>(i);
    const char* sql = R"(
        SELECT squadra_casa_id, squadra_trasferta_id, giornata, gol_casa, gol_trasferta, giocata
        FROM Partite WHERE stagione_id = ? ORDER BY giornata, id
    )";
    sqlite3_stmt* stmt = nullptr;
    if (sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) != SQLITE_OK) return false;
    sqlite3_bind_int(stmt, 1, id_stagione);
    std::vector<Partita> caricate;
    int esito;
    while ((esito = sqlite3_step(stmt)) == SQLITE_ROW) {
        auto casa = indici.find(sqlite3_column_int(stmt, 0));
        auto trasferta = indici.find(sqlite3_column_int(stmt, 1));
        if (casa == indici.end() || trasferta == indici.end()) {
            sqlite3_finalize(stmt);
            return false;
        }
        Partita partita;
        partita.squadraCasa = casa->second;
        partita.squadraTrasferta = trasferta->second;
        partita.giornata = sqlite3_column_int(stmt, 2);
        partita.partitaGiocata = sqlite3_column_int(stmt, 5) != 0;
        if (partita.partitaGiocata) {
            partita.golCasa = sqlite3_column_int(stmt, 3);
            partita.golTrasferta = sqlite3_column_int(stmt, 4);
        }
        caricate.push_back(partita);
    }
    sqlite3_finalize(stmt);
    if (esito != SQLITE_DONE) return false;
    calendario = std::move(caricate);
    return true;
}

bool salvarisultati(int id_stagione, const std::vector<Team>& squadre, const std::vector<Partita>& calendario) {
    if (sqlite3_exec(db, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr) != SQLITE_OK) return false;
    const char* sql = R"(
        UPDATE Partite SET gol_casa = ?, gol_trasferta = ?, giocata = 1
        WHERE stagione_id = ? AND squadra_casa_id = ? AND squadra_trasferta_id = ?
        AND giornata = ? AND giocata = 0
    )";
    sqlite3_stmt* stmt = nullptr;
    bool ok = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr) == SQLITE_OK;
    if (ok) {
        for (const Partita& partita : calendario) {
            if (!partita.partitaGiocata) continue;
            if (partita.squadraCasa < 0 || partita.squadraTrasferta < 0 ||
                static_cast<size_t>(partita.squadraCasa) >= squadre.size() ||
                static_cast<size_t>(partita.squadraTrasferta) >= squadre.size()) {
                ok = false;
                break;
            }
            sqlite3_bind_int(stmt, 1, partita.golCasa);
            sqlite3_bind_int(stmt, 2, partita.golTrasferta);
            sqlite3_bind_int(stmt, 3, id_stagione);
            sqlite3_bind_int(stmt, 4, squadre[partita.squadraCasa].id);
            sqlite3_bind_int(stmt, 5, squadre[partita.squadraTrasferta].id);
            sqlite3_bind_int(stmt, 6, partita.giornata);
            if (sqlite3_step(stmt) != SQLITE_DONE || sqlite3_changes(db) != 1) {
                ok = false;
                break;
            }
            sqlite3_reset(stmt);
            sqlite3_clear_bindings(stmt);
        }
    }
    sqlite3_finalize(stmt);
    if (ok && sqlite3_exec(db, "COMMIT", nullptr, nullptr, nullptr) == SQLITE_OK) return true;
    sqlite3_exec(db, "ROLLBACK", nullptr, nullptr, nullptr);
    return false;
}

bool creastagionecompleta(const std::string& nome, const std::string& data_inizio,
    std::vector<Team>& squadre, const std::vector<Partita>& calendario) {
    if (sqlite3_exec(db, "BEGIN IMMEDIATE", nullptr, nullptr, nullptr) != SQLITE_OK) return false;
    int id_stagione = 0;
    bool ok = creastagione(nome, data_inizio, id_stagione)
        && salvasquadre(squadre)
        && salvastagionesquadre(squadre, id_stagione)
        && salvacalendario(squadre, calendario, id_stagione);
    if (ok && sqlite3_exec(db, "COMMIT", nullptr, nullptr, nullptr) == SQLITE_OK) return true;
    sqlite3_exec(db, "ROLLBACK", nullptr, nullptr, nullptr);
    return false;
}
