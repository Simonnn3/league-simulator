# League Simulator

Simulatore console di un campionato con girone di andata e ritorno. Le stagioni, le squadre, il calendario e i risultati sono conservati in SQLite.

## Compilazione

Servono un compilatore C++17, CMake e SQLite con header e libreria di sviluppo.

```sh
cmake -S . -B build
cmake --build build --config Release
```

Avvia `LeagueSimulator` dalla cartella principale del progetto: il programma apre `data/campionati.db` rispetto alla directory corrente. Con generatori multiconfigurazione l'eseguibile si trova normalmente in `build/Release`.

## Uso

Dal menu iniziale digita **N** per creare una stagione, oppure il numero di una stagione per riprenderla. Durante la creazione puoi usare le squadre predefinite o indicare nomi separati da virgola. Le squadre con lo stesso nome vengono riutilizzate dal database.

Nel menu della stagione puoi vedere classifica, calendario, risultati e squadre, oppure simulare la prossima giornata o tutte quelle rimanenti. Ogni giornata viene salvata subito. La classifica si ricostruisce dai risultati: vittoria 3 punti, pareggio 1, sconfitta 0. A parità di punti si usano differenza reti, gol fatti e nome.
