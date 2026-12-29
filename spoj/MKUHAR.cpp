#include <bits/stdc++.h>
using namespace std;
struct Ing { long long X, Y, SM, PM, SV, PV; };
int N; long long M;
vector<Ing> ing;
long long costNeed(long long need, const Ing& g) {
    if (need <= 0) return 0;
    long long best = (long long)4e18;
    long long maxA = min(g.SV - 1, (need + g.SM - 1) / g.SM);
    for (long long a = 0; a <= maxA; a++) {
        long long rem = need - a * g.SM;
        long long b = rem > 0 ? (rem + g.SV - 1) / g.SV : 0;
        long long c = a * g.PM + b * g.PV;
        if (c < best) best = c;
    }
    for (long long b = 0; b < g.SM; b++) {
        long long rem = need - b * g.SV;
        long long a = rem > 0 ? (rem + g.SM - 1) / g.SM : 0;
        long long c = a * g.PM + b * g.PV;
        if (c < best) best = c;
    }
    return best;
}
bool canMake(long long S) {
    long long total = 0;
    for (int i = 0; i < N; i++) {
        long long need = S * ing[i].X - ing[i].Y;
        if (need <= 0) continue;
        long long c = costNeed(need, ing[i]);
        total += c;
        if (total > M) return false;
    }
    return total <= M;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    if (!(cin >> N >> M)) return 0;
    ing.resize(N);
    for (int i = 0; i < N; i++) {
        cin >> ing[i].X >> ing[i].Y >> ing[i].SM >> ing[i].PM >> ing[i].SV >> ing[i].PV;
    }
    long long lo = 0, hi = 1;
    while (canMake(hi)) hi *= 2;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (canMake(mid)) lo = mid;
        else hi = mid - 1;
    }
    cout << lo << "\n";
    return 0;
}
