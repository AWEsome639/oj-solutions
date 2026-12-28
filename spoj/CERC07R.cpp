#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    unordered_map<string, int> sym;
    sym["Kamen"] = 0; sym["Rock"] = 0; sym["Pierre"] = 0; sym["Stein"] = 0;
    sym["Ko"] = 0; sym["Koe"] = 0; sym["Sasso"] = 0; sym["Roccia"] = 0;
    sym["Guu"] = 0; sym["Kamien"] = 0; sym["Piedra"] = 0;

    sym["Nuzky"] = 1; sym["Scissors"] = 1; sym["Ciseaux"] = 1; sym["Schere"] = 1;
    sym["Ollo"] = 1; sym["Olloo"] = 1; sym["Forbice"] = 1; sym["Choki"] = 1;
    sym["Nozyce"] = 1; sym["Tijera"] = 1;

    sym["Papir"] = 2; sym["Paper"] = 2; sym["Feuille"] = 2; sym["Papier"] = 2;
    sym["Carta"] = 2; sym["Rete"] = 2; sym["Paa"] = 2; sym["Papel"] = 2;

    string lang1, name1, lang2, name2;
    int gameNum = 1;
    bool finished = false;

    while (cin >> lang1 >> name1 >> lang2 >> name2) {
        int score1 = 0, score2 = 0;
        string w1, w2;

        while (cin >> w1) {
            if (w1 == "-" || w1 == ".") {
                if (w1 == ".") finished = true;
                break;
            }
            cin >> w2;

            int s1 = sym[w1];
            int s2 = sym[w2];

            if (s1 != s2) {
                if ((s1 == 0 && s2 == 1) || (s1 == 1 && s2 == 2) || (s1 == 2 && s2 == 0)) {
                    score1++;
                } else {
                    score2++;
                }
            }
        }

        cout << "Game #" << gameNum << ":\n";
        cout << name1 << ": " << score1 << (score1 == 1 ? " point" : " points") << "\n";
        cout << name2 << ": " << score2 << (score2 == 1 ? " point" : " points") << "\n";

        if (score1 > score2) {
            cout << "WINNER: " << name1 << "\n";
        } else if (score2 > score1) {
            cout << "WINNER: " << name2 << "\n";
        } else {
            cout << "TIED GAME\n";
        }
        cout << "\n";

        gameNum++;
        if (finished) break;
    }

    return 0;
}
