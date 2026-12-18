#include <bits/stdc++.h>
using namespace std;

struct Res {
    long long phi;
    int mu;
};

struct CustomHash {
    static uint64_t splitmix64(uint64_t x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }

    size_t operator()(int x) const {
        static const uint64_t FIXED_RANDOM =
            chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64((uint64_t)x + FIXED_RANDOM);
    }
};

const int MAXN = 5000000;
vector<long long> phi;
vector<int> mu;
vector<int> primes;
vector<char> comp;
unordered_map<int, Res, CustomHash> memo;

Res solve(int n) {
    if (n <= MAXN) return {phi[n], mu[n]};

    auto it = memo.find(n);
    if (it != memo.end()) return it->second;

    long long nn = n;
    long long sphi = nn * (nn + 1) / 2;
    long long smu = 1;

    for (int l = 2, r; l <= n; l = r + 1) {
        r = n / (n / l);
        Res sub = solve(n / l);
        int cnt = r - l + 1;
        sphi -= (long long)cnt * sub.phi;
        smu -= (long long)cnt * sub.mu;
        if (r == n) break;
    }

    Res res{sphi, (int)smu};
    memo.emplace(n, res);
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    phi.assign(MAXN + 1, 0);
    mu.assign(MAXN + 1, 0);
    comp.assign(MAXN + 1, 0);
    primes.reserve(400000);

    phi[1] = 1;
    mu[1] = 1;

    for (int i = 2; i <= MAXN; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            phi[i] = i - 1;
            mu[i] = -1;
        }

        for (int p : primes) {
            long long v = (long long)i * p;
            if (v > MAXN) break;

            comp[v] = 1;

            if (i % p == 0) {
                phi[v] = phi[i] * p;
                mu[v] = 0;
                break;
            } else {
                phi[v] = phi[i] * (p - 1);
                mu[v] = -mu[i];
            }
        }
    }

    for (int i = 2; i <= MAXN; ++i) {
        phi[i] += phi[i - 1];
        mu[i] += mu[i - 1];
    }

    memo.reserve(1 << 16);

    int T;
    cin >> T;

    while (T--) {
        int n;
        cin >> n;
        Res ans = solve(n);
        cout << ans.phi << ' ' << ans.mu << '\n';
    }

    return 0;
}
