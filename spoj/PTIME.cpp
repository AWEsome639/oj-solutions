#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    string out;
    while (scanf("%d", &N) == 1) {
        vector<bool> comp(N + 1, false);
        vector<int> primes;
        for (int i = 2; i <= N; i++) {
            if (!comp[i]) {
                primes.push_back(i);
                if ((long long)i * i <= N) {
                    for (int j = i * i; j <= N; j += i) comp[j] = true;
                }
            }
        }
        bool first = true;
        for (size_t i = 0; i < primes.size(); i++) {
            int p = primes[i];
            int e = 0;
            int t = N;
            while (t > 0) { t /= p; e += t; }
            if (!first) out += " * ";
            first = false;
            out += to_string(p);
            out.push_back('^');
            out += to_string(e);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
