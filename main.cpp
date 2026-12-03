
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <random>

using namespace std;

const int MAX_IZVLACENJA = 1000;
const int MAX_TROJKI = 35000;
const int MAX_KOMBINACIJA = 1000;

struct Izvlacenje {
    string datum;
    int kolo;
    int brojevi[7];
    int dodatni;
};

struct Trojka {
    int prvi;
    int drugi;
    int treci;
    int pojavljivanja;
};

void brojiTrojke(int brojevi[], Trojka trojke[],
                 int &brojTrojki) {

    for (int i = 0; i < 7; i++) {
        for (int j = i + 1; j < 7; j++) {
            for (int k = j + 1; k < 7; k++) {

                int a = brojevi[i];
                int b = brojevi[j];
                int c = brojevi[k];

                int pozicija = -1;

                for (int t = 0; t < brojTrojki; t++) {
                    if (trojke[t].prvi == a &&
                        trojke[t].drugi == b &&
                        trojke[t].treci == c) {

                        pozicija = t;
                        break;
                    }
                }

                if (pozicija != -1) {
                    trojke[pozicija].pojavljivanja++;
                }
                else if (brojTrojki < MAX_TROJKI) {
                    trojke[brojTrojki].prvi = a;
                    trojke[brojTrojki].drugi = b;
                    trojke[brojTrojki].treci = c;
                    trojke[brojTrojki].pojavljivanja = 1;

                    brojTrojki++;
                }
            }
        }
    }
}

bool ucitajRezultate(Izvlacenje izvuceni[],
                     int &brojIzvlacenja) {

    ifstream datoteka("rezultati.csv");

    if (!datoteka.is_open()) {
        cout << "Greska: nije moguce otvoriti rezultati.csv!\n";
        return false;
    }

    string redak;
    bool zaglavljePreskoceno = false;

    brojIzvlacenja = 0;

    while (getline(datoteka, redak)) {

        if (redak.empty()) {
            continue;
        }

        string polja[10];
        stringstream ss(redak);

        for (int i = 0; i < 10; i++) {
            if (!getline(ss, polja[i], ';')) {
                polja[i] = "";
            }
        }

        if (!zaglavljePreskoceno) {
            zaglavljePreskoceno = true;
            continue;
        }

        if (brojIzvlacenja >= MAX_IZVLACENJA) {
            cout << "Dosegnut je maksimalan broj izvlacenja.\n";
            break;
        }

        try {
            Izvlacenje novo;

            novo.datum = polja[0];
            novo.kolo = stoi(polja[1]);

            bool ispravno = true;
            bool zauzet[36] = {false};

            for (int i = 0; i < 7; i++) {
                novo.brojevi[i] = stoi(polja[i + 2]);

                if (novo.brojevi[i] < 1 ||
                    novo.brojevi[i] > 35 ||
                    zauzet[novo.brojevi[i]]) {

                    ispravno = false;
                }
                else {
                    zauzet[novo.brojevi[i]] = true;
                }
            }

            novo.dodatni = stoi(polja[9]);

            if (novo.dodatni < 1 || novo.dodatni > 35) {
                ispravno = false;
            }

            if (novo.datum.empty() || !ispravno) {
                cout << "Preskocen neispravan redak: " << redak << "\n";
                continue;
            }

            sort(novo.brojevi, novo.brojevi + 7);

            izvuceni[brojIzvlacenja] = novo;
            brojIzvlacenja++;
        }
        catch (...) {
            cout << "Preskocen neispravan redak: " << redak << "\n";
        }
    }

    datoteka.close();

    return true;
}

void ispisiUcestalost(int frekvencija[]) {

    cout << "\n====================================\n";
    cout << " UCESTALOST SVIH BROJEVA\n";
    cout << "====================================\n";

    for (int i = 1; i <= 35; i++) {
        cout << "Broj " << i << ": "
             << frekvencija[i] << " puta\n";
    }
}

void ispisiNajcesce(int frekvencija[]) {

    int kopija[36];

    for (int i = 1; i <= 35; i++) {
        kopija[i] = frekvencija[i];
    }

    cout << "\n====================================\n";
    cout << " TOP 5 NAJCESCIH BROJEVA\n";
    cout << "====================================\n";

    for (int i = 0; i < 5; i++) {

        int najveci = -1;
        int broj = -1;

        for (int j = 1; j <= 35; j++) {
            if (kopija[j] > najveci) {
                najveci = kopija[j];
                broj = j;
            }
        }

        cout << broj << " - " << najveci << " puta\n";
        kopija[broj] = -1;
    }
}

void ispisiNajrjede(int frekvencija[]) {

    int kopija[36];

    for (int i = 1; i <= 35; i++) {
        kopija[i] = frekvencija[i];
    }

    cout << "\n====================================\n";
    cout << " TOP 5 NAJRJEDJIH BROJEVA\n";
    cout << "====================================\n";

    for (int i = 0; i < 5; i++) {

        int najmanji = 100000;
        int broj = -1;

        for (int j = 1; j <= 35; j++) {
            if (kopija[j] >= 0 && kopija[j] < najmanji) {
                najmanji = kopija[j];
                broj = j;
            }
        }

        cout << broj << " - " << najmanji << " puta\n";
        kopija[broj] = -1;
    }
}

void ispisiNajcesceParove(int parovi[36][36]) {

    int kopija[36][36];

    for (int i = 1; i <= 35; i++) {
        for (int j = 1; j <= 35; j++) {
            kopija[i][j] = parovi[i][j];
        }
    }

    cout << "\n====================================\n";
    cout << " TOP 5 NAJC E S C I H PAROVA\n";
    cout << "====================================\n";

    for (int i = 0; i < 5; i++) {

        int najveci = 0;
        int prvi = -1;
        int drugi = -1;

        for (int a = 1; a <= 35; a++) {
            for (int b = a + 1; b <= 35; b++) {

                if (kopija[a][b] > najveci) {
                    najveci = kopija[a][b];
                    prvi = a;
                    drugi = b;
                }
            }
        }

        if (prvi == -1) {
            break;
        }

        cout << prvi << " i " << drugi
             << " - " << najveci << " puta\n";

        kopija[prvi][drugi] = 0;
    }
}

void ispisiNajcesceTrojke(Trojka trojke[], int brojTrojki) {

    int kopija[MAX_TROJKI];

    for (int i = 0; i < brojTrojki; i++) {
        kopija[i] = trojke[i].pojavljivanja;
    }

    cout << "\n====================================\n";
    cout << " TOP 5 NAJC E S C I H TROJKI\n";
    cout << "====================================\n";

    for (int i = 0; i < 5; i++) {

        int najveci = 0;
        int pozicija = -1;

        for (int j = 0; j < brojTrojki; j++) {
            if (kopija[j] > najveci) {
                najveci = kopija[j];
                pozicija = j;
            }
        }

        if (pozicija == -1) {
            break;
        }

        cout << trojke[pozicija].prvi << ", "
             << trojke[pozicija].drugi << ", "
             << trojke[pozicija].treci
             << " - " << najveci << " puta\n";

        kopija[pozicija] = 0;
    }
}

int provjeriKombinaciju(int kombinacija[],
                        Izvlacenje izvuceni[],
                        int brojIzvlacenja) {

    int najveciBrojPogodaka = 0;

    for (int i = 0; i < brojIzvlacenja; i++) {

        int pogodci = 0;

        for (int j = 0; j < 7; j++) {
            for (int k = 0; k < 7; k++) {

                if (kombinacija[j] == izvuceni[i].brojevi[k]) {
                    pogodci++;
                    break;
                }
            }
        }

        if (pogodci > najveciBrojPogodaka) {
            najveciBrojPogodaka = pogodci;
        }
    }

    return najveciBrojPogodaka;
}

void generirajKombinacije(int brojKombinacija,
                          Izvlacenje izvuceni[],
                          int brojIzvlacenja,
                          int kombinacije[][7],
                          int podudaranja[]) {

    random_device uredaj;
    mt19937 generator(uredaj());
    uniform_int_distribution<int> raspodjela(1, 35);

    for (int i = 0; i < brojKombinacija; i++) {

        bool zauzet[36] = {false};

        int broj = 0;

        while (broj < 7) {

            int noviBroj = raspodjela(generator);

            if (!zauzet[noviBroj]) {
                kombinacije[i][broj] = noviBroj;
                zauzet[noviBroj] = true;
                broj++;
            }
        }

        sort(kombinacije[i], kombinacije[i] + 7);

        podudaranja[i] = provjeriKombinaciju(
            kombinacije[i],
            izvuceni,
            brojIzvlacenja
        );
    }
}

void ispisiKombinacije(int brojKombinacija,
                       int kombinacije[][7],
                       int podudaranja[]) {

    cout << "\n====================================\n";
    cout << " GENERIRANE KOMBINACIJE\n";
    cout << "====================================\n";

    for (int i = 0; i < brojKombinacija; i++) {

        cout << "Kombinacija " << i + 1 << ": ";

        for (int j = 0; j < 7; j++) {
            cout << kombinacije[i][j] << " ";
        }

        cout << "| Najvise pogodaka u povijesti: "
             << podudaranja[i] << "\n";
    }
}

void spremiJSON(Izvlacenje izvuceni[],
                int brojIzvlacenja,
                int frekvencija[],
                int parovi[36][36],
                Trojka trojke[],
                int brojTrojki,
                int brojKombinacija,
                int kombinacije[][7],
                int podudaranja[]) {

    ofstream datoteka("podaci.json");

    if (!datoteka.is_open()) {
        cout << "\nGreska pri spremanju podaci.json!\n";
        return;
    }

    datoteka << "{\n";

    datoteka << "\"brojIzvlacenja\": "
             << brojIzvlacenja << ",\n";

    datoteka << "\"izvlacenja\": [\n";

    for (int i = 0; i < brojIzvlacenja; i++) {

        datoteka << "{\"datum\":\"" << izvuceni[i].datum
                 << "\",\"kolo\":" << izvuceni[i].kolo
                 << ",\"brojevi\":[";

        for (int j = 0; j < 7; j++) {
            datoteka << izvuceni[i].brojevi[j];

            if (j < 6) {
                datoteka << ",";
            }
        }

        datoteka << "],\"dodatni\":" << izvuceni[i].dodatni << "}";

        if (i < brojIzvlacenja - 1) {
            datoteka << ",";
        }

        datoteka << "\n";
    }

    datoteka << "],\n";

    datoteka << "\"ucestalost\": [";

    for (int i = 1; i <= 35; i++) {
        datoteka << "{\"broj\":" << i
                 << ",\"pojavljivanja\":" << frekvencija[i] << "}";

        if (i < 35) {
            datoteka << ",";
        }
    }

    datoteka << "],\n";

    datoteka << "\"parovi\": [";

    bool prviPar = true;

    for (int i = 1; i <= 35; i++) {
        for (int j = i + 1; j <= 35; j++) {

            if (parovi[i][j] > 0) {

                if (!prviPar) {
                    datoteka << ",";
                }

                datoteka << "{\"prvi\":" << i
                         << ",\"drugi\":" << j
                         << ",\"pojavljivanja\":" << parovi[i][j] << "}";

                prviPar = false;
            }
        }
    }

    datoteka << "],\n";

    datoteka << "\"trojke\": [";

    for (int i = 0; i < brojTrojki; i++) {

        datoteka << "{\"prvi\":" << trojke[i].prvi
                 << ",\"drugi\":" << trojke[i].drugi
                 << ",\"treci\":" << trojke[i].treci
                 << ",\"pojavljivanja\":" << trojke[i].pojavljivanja << "}";

        if (i < brojTrojki - 1) {
            datoteka << ",";
        }
    }

    datoteka << "],\n";

    datoteka << "\"kombinacije\": [";

    for (int i = 0; i < brojKombinacija; i++) {

        datoteka << "{\"brojevi\":[";

        for (int j = 0; j < 7; j++) {
            datoteka << kombinacije[i][j];

            if (j < 6) {
                datoteka << ",";
            }
        }

        datoteka << "],\"najvisePogodaka\":"
                 << podudaranja[i] << "}";

        if (i < brojKombinacija - 1) {
            datoteka << ",";
        }
    }

    datoteka << "]\n";

    datoteka << "}\n";

    datoteka.close();

    cout << "\nPodaci su uspjesno spremljeni u podaci.json!\n";
}

int main() {

    Izvlacenje izvuceni[MAX_IZVLACENJA];

    int frekvencija[36] = {0};
    int parovi[36][36] = {0};

    Trojka trojke[MAX_TROJKI];
    int brojTrojki = 0;

    int brojIzvlacenja = 0;

    cout << "====================================\n";
    cout << " LUTRIJA STATISTIKA - POLASOMA\n";
    cout << "====================================\n";

    if (!ucitajRezultate(izvuceni, brojIzvlacenja)) {
        return 1;
    }

    if (brojIzvlacenja == 0) {
        cout << "\nNema ispravnih rezultata za analizu.\n";
        return 1;
    }

    cout << "\nUspjesno ucitano izvlacenja: "
         << brojIzvlacenja << "\n";

    for (int i = 0; i < brojIzvlacenja; i++) {

        int *brojevi = izvuceni[i].brojevi;

        for (int j = 0; j < 7; j++) {
            frekvencija[brojevi[j]]++;
        }

        for (int j = 0; j < 7; j++) {
            for (int k = j + 1; k < 7; k++) {
                parovi[brojevi[j]][brojevi[k]]++;
            }
        }

        brojiTrojke(brojevi, trojke, brojTrojki);
    }

    ispisiUcestalost(frekvencija);
    ispisiNajcesce(frekvencija);
    ispisiNajrjede(frekvencija);
    ispisiNajcesceParove(parovi);
    ispisiNajcesceTrojke(trojke, brojTrojki);

    int brojKombinacija;

    cout << "\n====================================\n";
    cout << " GENERIRANJE SLUCAJNIH KOMBINACIJA\n";
    cout << "====================================\n";

    cout << "Koliko kombinacija zelite generirati? ";
    cin >> brojKombinacija;

    if (cin.fail() ||
        brojKombinacija < 1 ||
        brojKombinacija > MAX_KOMBINACIJA) {

        cout << "Unesite broj od 1 do "
             << MAX_KOMBINACIJA << ".\n";

        return 1;
    }

    int kombinacije[MAX_KOMBINACIJA][7];
    int podudaranja[MAX_KOMBINACIJA];

    generirajKombinacije(
        brojKombinacija,
        izvuceni,
        brojIzvlacenja,
        kombinacije,
        podudaranja
    );

    ispisiKombinacije(
        brojKombinacija,
        kombinacije,
        podudaranja
    );

    spremiJSON(
        izvuceni,
        brojIzvlacenja,
        frekvencija,
        parovi,
        trojke,
        brojTrojki,
        brojKombinacija,
        kombinacije,
        podudaranja
    );

    cout << "\n====================================\n";
    cout << " ANALIZA JE ZAVRSENA!\n";
    cout << "====================================\n";

    return 0;
}
