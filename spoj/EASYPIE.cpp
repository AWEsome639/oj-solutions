#include <bits/stdc++.h>
using namespace std;
static void printAvg2(long long num, long long den) {
    long long scaled = num * 100;
    long long q = scaled / den;
    long long r = scaled % den;
    if (2 * r >= den) ++q;
    printf("%lld.%02lld", q / 100, q % 100);
}
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n;
        scanf("%d", &n);
        map<string, int> subs[9];
        set<string> done[9];
        long long acc[9] = {0}, totSub[9] = {0}, totTime[9] = {0};
        for (int i = 0; i < n; ++i) {
            int tm; char team[16], prob, res;
            scanf("%d %15s %c %c", &tm, team, &prob, &res);
            int p = prob - 'A';
            string s(team);
            if (done[p].count(s)) continue;
            int c = ++subs[p][s];
            if (res == 'A') {
                done[p].insert(s);
                acc[p]++; totSub[p] += c; totTime[p] += tm;
            }
        }
        for (int p = 0; p < 9; ++p) {
            printf("%c %lld", char('A' + p), acc[p]);
            if (acc[p] > 0) {
                printf(" "); printAvg2(totSub[p], acc[p]);
                printf(" "); printAvg2(totTime[p], acc[p]);
            }
            printf("\n");
        }
    }
    return 0;
}
