#include <bits/stdc++.h>
using namespace std;
int main() {
    long long ways[41];
    ways[0] = 1;
    for (int n = 1; n <= 40; ++n) {
        ways[n] = ways[n - 1] + (n >= 4 ? ways[n - 4] : 0);
    }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> qs(T);
    long long maxM = 1;
    for (int i = 0; i < T; ++i) {
        scanf("%d", &qs[i]);
        maxM = max(maxM, ways[qs[i]]);
    }
    vector<bool> isPrime(maxM + 1, true);
    if (maxM >= 0) isPrime[0] = false;
    if (maxM >= 1) isPrime[1] = false;
    for (long long i = 2; i * i <= maxM; ++i) {
        if (isPrime[i]) {
            for (long long j = i * i; j <= maxM; j += i) isPrime[j] = false;
        }
    }
    vector<int> pi(maxM + 1, 0);
    for (long long i = 1; i <= maxM; ++i) pi[i] = pi[i - 1] + (isPrime[i] ? 1 : 0);
    string out;
    for (int n : qs) {
        out += to_string(pi[ways[n]]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
