#include <iostream>
#include <iomanip>
#include <string>
#include <cstdlib>
#include <cctype>
#include <mysql.h>

using namespace std;

const char* HOST = "localhost";
const char* UTENTE = "spese_user";
const char* PASSWORD = "spese_pwd";
const char* DATABASE = "spese_db";

MYSQL* conn;

string leggiRiga(string messaggio) {
    string testo;
    cout << messaggio;
    getline(cin, testo);
    return testo;
}

double leggiImporto(string messaggio) {
    string testo = leggiRiga(messaggio);
    for (int i = 0; i < testo.length(); i++) {
        if (testo[i] == ',') {
            testo[i] = '.';
        }
    }
    return atof(testo.c_str());
}

bool formatoValido(string testo, int lunghezza) {
    if (testo.length() != lunghezza) return false;
    for (int i = 0; i < lunghezza; i++) {
        if (i == 4 || i == 7) {
            if (testo[i] != '-') return false;
        } else if (!isdigit(testo[i])) {
            return false;
        }
    }
    int mese = atoi(testo.substr(5, 2).c_str());
    if (mese < 1 || mese > 12) return false;
    if (lunghezza == 10) {
        int giorno = atoi(testo.substr(8, 2).c_str());
        if (giorno < 1 || giorno > 31) return false;
    }
    return true;
}

string testoSql(string testo) {
    if (testo.length() > 255) {
        testo = testo.substr(0, 255);
    }
    char buffer[1000];
    mysql_real_escape_string(conn, buffer, testo.c_str(), testo.length());
    return "'" + string(buffer) + "'";
}

bool eseguiComando(string sql) {
    if (mysql_query(conn, sql.c_str()) != 0) {
        cout << "Errore database: " << mysql_error(conn) << endl;
        return false;
    }
    return true;
}

MYSQL_RES* eseguiQuery(string sql) {
    if (mysql_query(conn, sql.c_str()) != 0) {
        cout << "Errore database: " << mysql_error(conn) << endl;
        return NULL;
    }
    return mysql_store_result(conn);
}

int cercaCategoria(string nome) {
    int id = -1;
    MYSQL_RES* risultato = eseguiQuery("SELECT id FROM categorie WHERE nome = " + testoSql(nome) + ";");
    if (risultato == NULL) return -1;
    MYSQL_ROW riga = mysql_fetch_row(risultato);
    if (riga != NULL) {
        id = atoi(riga[0]);
    }
    mysql_free_result(risultato);
    return id;
}

void gestioneCategorie() {
    string nome = leggiRiga("Nome della categoria: ");

    if (nome == "") {
        cout << "Errore: il nome non puo' essere vuoto." << endl;
        return;
    }
    if (cercaCategoria(nome) != -1) {
        cout << "La categoria esiste gia'." << endl;
        return;
    }

    if (eseguiComando("INSERT INTO categorie (nome) VALUES (" + testoSql(nome) + ");")) {
        cout << "Categoria inserita correttamente." << endl;
    }
}

void inserisciSpesa() {
    string data = leggiRiga("Data (YYYY-MM-DD): ");
    double importo = leggiImporto("Importo: ");
    string categoria = leggiRiga("Categoria: ");
    string descrizione = leggiRiga("Descrizione (facoltativa): ");

    if (!formatoValido(data, 10)) {
        cout << "Errore: data non valida, usare il formato YYYY-MM-DD." << endl;
        return;
    }
    if (importo <= 0) {
        cout << "Errore: l'importo deve essere maggiore di zero." << endl;
        return;
    }
    int categoriaId = cercaCategoria(categoria);
    if (categoriaId == -1) {
        cout << "Errore: la categoria non esiste." << endl;
        return;
    }

    string valoreDescrizione = "NULL";
    if (descrizione != "") {
        valoreDescrizione = testoSql(descrizione);
    }

    string sql = "INSERT INTO spese (data, importo, categoria_id, descrizione) VALUES ("
                 + testoSql(data) + ", " + to_string(importo) + ", "
                 + to_string(categoriaId) + ", " + valoreDescrizione + ");";
    if (eseguiComando(sql)) {
        cout << "Spesa inserita correttamente." << endl;
    }
}

void definisciBudget() {
    string mese = leggiRiga("Mese (YYYY-MM): ");
    string categoria = leggiRiga("Categoria: ");
    double importo = leggiImporto("Importo del budget: ");

    if (!formatoValido(mese, 7)) {
        cout << "Errore: mese non valido, usare il formato YYYY-MM." << endl;
        return;
    }
    if (importo <= 0) {
        cout << "Errore: il budget deve essere maggiore di zero." << endl;
        return;
    }
    int categoriaId = cercaCategoria(categoria);
    if (categoriaId == -1) {
        cout << "Errore: la categoria non esiste." << endl;
        return;
    }

    MYSQL_RES* risultato = eseguiQuery("SELECT id FROM budget WHERE mese = " + testoSql(mese)
                                       + " AND categoria_id = " + to_string(categoriaId) + ";");
    if (risultato == NULL) return;
    bool esiste = (mysql_fetch_row(risultato) != NULL);
    mysql_free_result(risultato);

    string sql;
    if (esiste) {
        sql = "UPDATE budget SET importo = " + to_string(importo)
              + " WHERE mese = " + testoSql(mese) + " AND categoria_id = " + to_string(categoriaId) + ";";
    } else {
        sql = "INSERT INTO budget (mese, categoria_id, importo) VALUES ("
              + testoSql(mese) + ", " + to_string(categoriaId) + ", " + to_string(importo) + ");";
    }
    if (eseguiComando(sql)) {
        cout << "Budget mensile salvato correttamente." << endl;
    }
}

void stampaConPuntini(string testo, int larghezza) {
    cout << testo;
    for (int i = testo.length(); i < larghezza; i++) cout << ".";
}

void reportTotalePerCategoria() {
    MYSQL_RES* risultato = eseguiQuery(
        "SELECT c.nome, IFNULL(SUM(s.importo), 0) "
        "FROM categorie c LEFT JOIN spese s ON s.categoria_id = c.id "
        "GROUP BY c.id, c.nome ORDER BY c.nome;");
    if (risultato == NULL) return;

    cout << endl;
    stampaConPuntini("Categoria", 17);
    cout << "Totale Speso" << endl;
    MYSQL_ROW riga = mysql_fetch_row(risultato);
    while (riga != NULL) {
        stampaConPuntini(riga[0], 17);
        cout << fixed << setprecision(2) << atof(riga[1]) << endl;
        riga = mysql_fetch_row(risultato);
    }
    mysql_free_result(risultato);
}

void reportSpeseVsBudget() {
    MYSQL_RES* risultato = eseguiQuery(
        "SELECT b.mese, c.nome, b.importo, "
        "       IFNULL((SELECT SUM(s.importo) FROM spese s "
        "               WHERE s.categoria_id = b.categoria_id "
        "                 AND DATE_FORMAT(s.data, '%Y-%m') = b.mese), 0) AS speso "
        "FROM budget b JOIN categorie c ON c.id = b.categoria_id "
        "ORDER BY b.mese, c.nome;");
    if (risultato == NULL) return;

    bool trovato = false;
    MYSQL_ROW riga = mysql_fetch_row(risultato);
    while (riga != NULL) {
        trovato = true;
        double budget = atof(riga[2]);
        double speso = atof(riga[3]);

        cout << endl;
        cout << "Mese: " << riga[0] << endl;
        cout << "Categoria: " << riga[1] << endl;
        cout << fixed << setprecision(2);
        cout << "Budget: " << budget << endl;
        cout << "Speso: " << speso << endl;
        if (speso > budget) {
            cout << "Stato: SUPERAMENTO BUDGET" << endl;
        } else {
            cout << "Stato: ENTRO IL BUDGET" << endl;
        }
        riga = mysql_fetch_row(risultato);
    }
    if (!trovato) cout << "Nessun budget definito." << endl;
    mysql_free_result(risultato);
}

void reportElencoSpese() {
    MYSQL_RES* risultato = eseguiQuery(
        "SELECT s.data, c.nome, s.importo, IFNULL(s.descrizione, '') "
        "FROM spese s JOIN categorie c ON c.id = s.categoria_id "
        "ORDER BY s.data, s.id;");
    if (risultato == NULL) return;

    cout << endl;
    cout << left << setw(12) << "Data" << setw(15) << "Categoria"
         << right << setw(10) << "Importo" << "  " << "Descrizione" << endl;
    cout << "--------------------------------------------------------------" << endl;
    MYSQL_ROW riga = mysql_fetch_row(risultato);
    while (riga != NULL) {
        cout << left << setw(12) << riga[0] << setw(15) << riga[1]
             << right << setw(10) << riga[2]
             << "  " << riga[3] << endl;
        riga = mysql_fetch_row(risultato);
    }
    cout << left;
    mysql_free_result(risultato);
}

void visualizzaReport() {
    int scelta = 0;
    while (scelta != 4) {
        cout << endl;
        cout << "-------------------------" << endl;
        cout << "     MENU DEI REPORT" << endl;
        cout << "-------------------------" << endl;
        cout << "1. Totale spese per categoria" << endl;
        cout << "2. Spese mensili vs budget" << endl;
        cout << "3. Elenco completo delle spese" << endl;
        cout << "4. Ritorna al menu principale" << endl;
        cout << "-------------------------" << endl;
        string risposta = leggiRiga("Inserisci la tua scelta: ");
        scelta = atoi(risposta.c_str());

        switch (scelta) {
            case 1: reportTotalePerCategoria(); break;
            case 2: reportSpeseVsBudget(); break;
            case 3: reportElencoSpese(); break;
            case 4: break;
            default: cout << "Scelta non valida. Riprovare." << endl;
        }
    }
}

int main() {
    conn = mysql_init(NULL);
    if (mysql_real_connect(conn, HOST, UTENTE, PASSWORD, DATABASE, 0, NULL, 0) == NULL) {
        cout << "Impossibile connettersi al database: " << mysql_error(conn) << endl;
        cout << "Verificare che MySQL sia avviato e che sia stato eseguito sql/database.sql." << endl;
        mysql_close(conn);
        return 1;
    }
    mysql_set_character_set(conn, "utf8mb4");

    cout << endl << "Benvenuto nel Sistema di Gestione delle Spese Personali!" << endl;

    int scelta = 0;
    while (scelta != 5) {
        cout << endl;
        cout << "-------------------------" << endl;
        cout << " SISTEMA SPESE PERSONALI" << endl;
        cout << "-------------------------" << endl;
        cout << "1. Gestione Categorie" << endl;
        cout << "2. Inserisci Spesa" << endl;
        cout << "3. Definisci Budget Mensile" << endl;
        cout << "4. Visualizza Report" << endl;
        cout << "5. Esci" << endl;
        cout << "-------------------------" << endl;
        string risposta = leggiRiga("Inserisci la tua scelta: ");
        scelta = atoi(risposta.c_str());

        switch (scelta) {
            case 1: gestioneCategorie(); break;
            case 2: inserisciSpesa(); break;
            case 3: definisciBudget(); break;
            case 4: visualizzaReport(); break;
            case 5: cout << "Arrivederci!" << endl; break;
            default: cout << "Scelta non valida. Riprovare." << endl;
        }
    }

    mysql_close(conn);
    return 0;
}
