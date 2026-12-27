#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <ctime>
#include <vector>
using namespace std;

int main() {
    ifstream fin("cuvinte.txt");
    if (!fin) {
        cout << "Nu pot deschide fisierul" << endl;
        return 1;
    }

    map<int, set<string>> cuvinte;
    string cuv;
    while (fin >> cuv) {
        while (!cuv.empty() && !isalpha(cuv.back())) {
            cuv.pop_back();
        }
        for ( int i = 0; i < cuv.size(); i++) {
                 cuv[i] = tolower(cuv[i]);
        }
        if (!cuv.empty()) {
            cuvinte[cuv.size()].insert(cuv);
        }
    }

    cout << "Alege ce lungime doresti sa aiba cuvantul!!" << endl << "Lungimi disponibile: " ;
    for ( auto it = cuvinte.begin(); it != cuvinte.end(); it++) {
        cout << it->first << " " ;
    }
    cout << endl;
    int lungime;
    do {
        cin >> lungime;
    } while (cuvinte.count(lungime) == 0);

    srand(time(nullptr));
    int pozitie = rand() % cuvinte[lungime].size();

    string cuvant;
    int i = 0;

    for (string s : cuvinte[lungime]) {
        if (i == pozitie) {
            cuvant = s;
            break;
        }
        i++;
    }

    string cuv_afisat = cuvant;
    string folosite;
    int vieti = 7;

    for ( int i = 0; i < cuvant.size(); i++) {
        if (isalpha(cuv_afisat[i])) cuv_afisat[i] = '_';
    }

    char litera;
    while ( vieti > 0 && cuv_afisat != cuvant) {
        cout << "cuvant: " ;
        for ( char c : cuv_afisat )
            cout << c << " ";
        cout << endl << "vieti: " << vieti << "         litere incercate: " << folosite << endl;

        cout << "alege litera: ";
        cin >> litera;
        litera = tolower(litera);

        if (!isalpha(litera)) {
            cout << "Introdu o litera, nu altceva!" << endl;
            continue;
        }

        if (folosite.find(litera) != string::npos) {
            cout << "Ai mai incercat litera asta...." << endl;
            continue;
        }
        folosite += litera;

        bool gasit = false;
        for ( int i = 0; i < cuvant.size(); i++) {
            if ( cuvant[i] == litera) {
                cuv_afisat[i] = litera;
                gasit = true;
            }
        }

        if ( !gasit ) {
            cout << "mai incearca!!!" << endl;
            vieti--;
        }

        if (vieti == 6 && !gasit) {
            cout << R"(
        _________
        |       |
        |     /   \
        |     \___/
        |
        |
        |
        |
        |
    =========)";
        }
        else if ( vieti == 5 && !gasit) {
            cout << R"(
        _________
        |       |
        |     /0 0\
        |     \___/
        |
        |
        |
        |
        |
    =========)";
        }
        else if ( vieti == 4 && !gasit) {
            cout << R"(
        _________
        |       |
        |     /0 0\
        |     \_~_/
        |
        |
        |
        |
        |
    =========)";
        }
        else if ( vieti == 3 && !gasit) {
            cout << R"(
        _________
        |       |
        |     /0 0\
        |     \_~_/
        |       |
        |       |
        |       |
        |
        |
    =========)";
        }
        else if ( vieti == 2 && !gasit) {
            cout << R"(
        _________
        |       |
        |     /0 0\
        |     \_~_/
        |       |
        |     / | \
        |       |
        |
        |
    =========)";
        }
        else if ( vieti == 1 && !gasit) {
            cout << R"(
        _________
        |       |
        |     /0 0\
        |     \_~_/
        |       |
        |     / | \
        |       |
        |      / \
        |     /   \
    =========)";
        }
        else if ( vieti == 0 && !gasit) {
            cout << R"(
      _________
      |       |
      |     /0 0\
      |     \_~_/
      |    (  |  )
      |   ) / | \ (
      |  (    |    )
      |   )  / \  (
      |  ( )/ ) \( )
      | (  ( )( )  )
    =========)";
        }
        cout << endl;
    }

    if (vieti == 0) cout << "ai murit!!! noroc data viitoare!" ;
    else if (vieti == 1) cout << "ai scapat la fix!";
    else cout << "CUVANT GHICIT!! bravo!!";
    cout << endl << "cuvantul era: " << cuvant;

    return 0;
}
