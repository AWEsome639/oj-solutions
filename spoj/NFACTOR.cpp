#include <bits/stdc++.h>
using namespace std;

static unsigned char omega_[1000005];
static int pref[11][1000005];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> qa(T), qb(T), qn(T);
    int maxB = 1;
    for (int i = 0; i < T; i++) {
        scanf("%d %d %d", &qa[i], &qb[i], &qn[i]);
        if (qb[i] > maxB) maxB = qb[i];
    }
    for (int i = 2; i <= maxB; i++) {
        if (omega_[i] == 0) {
            for (int j = i; j <= maxB; j += i) omega_[j]++;
        }
    }
    for (int k = 0; k <= 10; k++) pref[k][0] = 0;
    for (int i = 1; i <= maxB; i++) {
        for (int k = 0; k <= 10; k++) pref[k][i] = pref[k][i - 1];
        int w = (int)omega_[i];
        if (w <= 10) pref[w][i]++;
    }
    string out;
    out.reserve((size_t)T * 8);
    for (int i = 0; i < T; i++) {
        int n = qn[i];
        if (n < 0 || n > 10) { out += "0\n"; continue; }
        int res = pref[n][qb[i]] - pref[n][qa[i] - 1];
        out += to_string(res);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
