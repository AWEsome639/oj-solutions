#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string line;
    getline(cin, line);
    string out;
    for (int tc = 0; tc < T; ++tc) {
        do { getline(cin, line); } while (cin && line.find('N') == string::npos && line.find('D') == string::npos);
        string seq;
        for (char ch : line) if (ch == 'N' || ch == 'D') seq.push_back(ch);
        int gn = 0, gd = 0, pn = 0, pd = 0, tbn = 0, tbd = 0;
        bool tiebreak = false, ended = false, usedTie = false;
        char winner = '?';
        for (char ch : seq) {
            if (ended) break;
            if (!tiebreak) {
                if (ch == 'N') ++pn; else ++pd;
                char gw = 0;
                if (pn >= 4 && pn - pd >= 2) gw = 'N';
                else if (pd >= 4 && pd - pn >= 2) gw = 'D';
                if (gw) {
                    if (gw == 'N') ++gn; else ++gd;
                    pn = pd = 0;
                    if ((gn >= 6 || gd >= 6) && abs(gn - gd) >= 2) {
                        ended = true; winner = (gn > gd) ? 'N' : 'D';
                    } else if (gn == 6 && gd == 6) {
                        tiebreak = true; usedTie = true; tbn = tbd = 0;
                    }
                }
            } else {
                if (ch == 'N') ++tbn; else ++tbd;
                if ((tbn >= 7 || tbd >= 7) && abs(tbn - tbd) >= 2) {
                    if (tbn > tbd) { ++gn; winner = 'N'; }
                    else { ++gd; winner = 'D'; }
                    ended = true;
                }
            }
        }
        char loser = (winner == 'N') ? 'D' : 'N';
        int wg = (winner == 'N') ? gn : gd;
        int lg = (winner == 'N') ? gd : gn;
        out += winner; out += ' '; out += to_string(wg);
        if (usedTie) {
            int tw = (winner == 'N') ? tbn : tbd;
            int tl = (winner == 'N') ? tbd : tbn;
            out += " (" + to_string(tw) + "-" + to_string(tl) + ")";
        }
        out += '\n';
        out += loser; out += ' '; out += to_string(lg); out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
