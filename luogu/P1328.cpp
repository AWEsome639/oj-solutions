// Luogu P1328 Rock paper scissors lizard Spock (NOIP 2014 senior group)
// Gestures: 0 scissors, 1 rock, 2 paper, 3 lizard, 4 Spock.
// Both players repeat periodic patterns; score N rounds.
// win[a][b] == 1 means player A wins that round.
#include <cstdio>
#include <vector>
using namespace std;
int win[5][5] = {
    {0, 0, 1, 1, 0},  // scissors: beats paper and lizard
    {1, 0, 0, 1, 0},  // rock: beats scissors and lizard
    {0, 1, 0, 0, 1},  // paper: beats rock and Spock
    {0, 0, 1, 0, 1},  // lizard: beats paper and Spock
    {1, 1, 0, 0, 0}   // Spock: beats scissors and rock
};
int main() {
    int n, na, nb;
    if (scanf("%d %d %d", &n, &na, &nb) != 3) return 0;
    vector<int> a(na), b(nb);
    for (int i = 0; i < na; i++) {
        if (scanf("%d", &a[i]) != 1) return 0;
    }
    for (int i = 0; i < nb; i++) {
        if (scanf("%d", &b[i]) != 1) return 0;
    }
    int sa = 0, sb = 0;
    for (int i = 0; i < n; i++) {
        int x = a[i % na], y = b[i % nb];
        if (x == y) continue;
        if (win[x][y]) sa++;
        else sb++;
    }
    printf("%d %d\n", sa, sb);
    return 0;
}
