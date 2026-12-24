#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ll G, T, A, D;
    string out;
    while (scanf("%lld %lld %lld %lld", &G, &T, &A, &D) == 4) {
        if (G == -1 && T == -1 && A == -1 && D == -1) break;
        ll ko = G * A + D;
        ll P = 1;
        while (P < ko) P <<= 1;
        ll added = P - ko;
        ll groupGames = G * T * (T - 1) / 2;
        ll totalGames = groupGames + (P - 1);
        out += to_string(G) + "*" + to_string(A) + "/" + to_string(T) + "+" + to_string(D) + "=" + to_string(totalGames) + "+" + to_string(added) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
