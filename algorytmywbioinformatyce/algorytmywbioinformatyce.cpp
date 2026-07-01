#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <set>
#include <map>
#include <algorithm>

using namespace std;

struct Graf {
    int n;                    
    vector<string> nazwy;        
    map<string, int> mapa_nazw;    
    vector<vector<int>> nastepniki; 
    vector<pair<int, int>> krawedzie; 
};

bool WczytajGraf(const string& nazwa_pliku, Graf& G) {
    ifstream plik(nazwa_pliku);
    if (!plik.is_open()) {
        cout << "Blad: Nie mozna otworzyc pliku.\n";
        return false;
    }

    if (!(plik >> G.n)) return false;
    G.nazwy.resize(G.n);
    G.nastepniki.assign(G.n, {});

    for (int i = 0; i < G.n; i++) {
        plik >> G.nazwy[i];
        G.mapa_nazw[G.nazwy[i]] = i;
    }

    int m;
    plik >> m;
    for (int i = 0; i < m; i++) {
        string a, b;
        plik >> a >> b;
        if (G.mapa_nazw.find(a) == G.mapa_nazw.end() || G.mapa_nazw.find(b) == G.mapa_nazw.end()) {
            cout << "Blad: Nieznany wierzcholek w krawedzi " << a << " " << b << endl;
            return false;
        }
        int u = G.mapa_nazw[a];
        int v = G.mapa_nazw[b];

        G.nastepniki[u].push_back(v);
        G.krawedzie.push_back({ u, v });
    }
    return true;
}


bool CzySprzezony(const Graf& G) {
    set<pair<int, int>> unikalne_krawedzie(G.krawedzie.begin(), G.krawedzie.end());
    if (unikalne_krawedzie.size() != G.krawedzie.size()) return false;

    for (int i = 0; i < G.n; i++) {
        set<int> A(G.nastepniki[i].begin(), G.nastepniki[i].end());
        if (A.empty()) continue;

        for (int j = i + 1; j < G.n; j++) {
            set<int> B(G.nastepniki[j].begin(), G.nastepniki[j].end());
            if (B.empty()) continue;

            bool sa_identyczne = (A == B);

            bool maja_wspolne = false;
            for (int x : A) {
                if (B.count(x)) {
                    maja_wspolne = true;
                    break;
                }
            }

            if (maja_wspolne && !sa_identyczne) {
                return false;
            }
        }
    }
    return true;
}

int ZnajdzKorzen(int i, vector<int>& rodzic) {
    if (rodzic[i] == i) return i;
    return rodzic[i] = ZnajdzKorzen(rodzic[i], rodzic);
}

void Polacz(int i, int j, vector<int>& rodzic) {
    int korzen_i = ZnajdzKorzen(i, rodzic);
    int korzen_j = ZnajdzKorzen(j, rodzic);
    if (korzen_i != korzen_j) {
        rodzic[korzen_i] = korzen_j;
    }
}

Graf BudujOryginalnyH(const Graf& G) {
    Graf H;

    int max_wierzcholkow = 2 * G.n;
    vector<int> rodzic(max_wierzcholkow);
    for (int i = 0; i < max_wierzcholkow; i++) rodzic[i] = i;

    for (const auto& krawedz : G.krawedzie) {
        int u = krawedz.first;
        int v = krawedz.second;

        int koniec_u = 2 * u + 1;
        int poczatek_v = 2 * v;

        Polacz(koniec_u, poczatek_v, rodzic);
    }

    map<int, int> stare_na_nowe;
    int licznik_nowych = 0;


    for (int i = 0; i < G.n; i++) {
        int start = ZnajdzKorzen(2 * i, rodzic);
        int koniec = ZnajdzKorzen(2 * i + 1, rodzic);

        if (stare_na_nowe.find(start) == stare_na_nowe.end()) stare_na_nowe[start] = licznik_nowych++;
        if (stare_na_nowe.find(koniec) == stare_na_nowe.end()) stare_na_nowe[koniec] = licznik_nowych++;
    }

    H.n = licznik_nowych;
    for (int i = 0; i < H.n; i++) H.nazwy.push_back("h" + to_string(i));
    H.nastepniki.assign(H.n, {});

    for (int i = 0; i < G.n; i++) {
        int start_root = ZnajdzKorzen(2 * i, rodzic);
        int end_root = ZnajdzKorzen(2 * i + 1, rodzic);

        int u = stare_na_nowe[start_root];
        int v = stare_na_nowe[end_root];

        H.krawedzie.push_back({ u, v });
        H.nastepniki[u].push_back(v);
    }

    return H;
}


bool CzyLiniowy(const Graf& H) {

    map<pair<int, int>, int> licznik_krawedzi;

    for (const auto& krawedz : H.krawedzie) {
        licznik_krawedzi[krawedz]++;

        if (licznik_krawedzi[krawedz] > 1) {
            return false;
        }
    }

    return true;
}

void ZapiszGraf(const string& nazwa, const Graf& G) {
    ofstream f(nazwa);
    f << G.n << "\n";
    for (const auto& s : G.nazwy) f << s << " ";
    f << "\n" << G.krawedzie.size() << "\n";
    for (const auto& e : G.krawedzie) {
        f << G.nazwy[e.first] << " " << G.nazwy[e.second] << "\n";
    }
}

int main() {
    string plik;
    cout << "Podaj nazwe pliku: ";
    cin >> plik;

    Graf G;
    if (!WczytajGraf(plik, G)) return 0;

    if (!CzySprzezony(G)) {
        cout << "Graf NIE jest grafem sprzezonym.\n";
        return 0;
    }
    cout << "Graf JEST grafem sprzezonym.\n";


    Graf H = BudujOryginalnyH(G);

    if (CzyLiniowy(H)) {
        cout << "Graf JEST grafem liniowym.\n";
    }
    else {
        cout << " NIE JEST liniowym.\n";
    }

    ZapiszGraf("graf_H.txt", H);
    cout << "Graf H zapisano do pliku graf_H.txt\n";

    return 0;
}