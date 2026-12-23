#include <bits/stdc++.h>
using namespace std;
int main() {
    const unsigned long long LIM = 4000000000000000000ULL;
    vector<unsigned long long> cap(1, 1);
    vector<unsigned long long> row(1, 1);
    for (int p = 1; p <= 90; ++p) {
        vector<unsigned long long> nr(p + 1, 1);
        for (int j = 1; j < p; ++j) {
            unsigned __int128 v = (unsigned __int128)row[j - 1] + row[j];
            nr[j] = (v > LIM) ? LIM : (unsigned long long)v;
        }
        row.swap(nr);
        unsigned long long best = row[p / 2];
        cap.push_back(best);
        if (best > 1000000000000000000ULL) break;
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    out.reserve((size_t)T * 4);
    while (T--) {
        unsigned long long N;
        scanf("%llu", &N);
        int p = 1;
        while (cap[p] < N) ++p;
        out += to_string(p);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
