#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;
    int n = (int)S.size();

    map<char, int> id;
    vector<int> pat(n);
    int k = 0;
    for (int i = 0; i < n; i++) {
        auto it = id.find(S[i]);
        if (it == id.end()) {
            id[S[i]] = k;
            pat[i] = k;
            k++;
        } else {
            pat[i] = it->second;
        }
    }

    const int LIM = 4000;
    vector<bool> comp(LIM + 1, false);
    vector<int> primes;
    for (int i = 2; i <= LIM; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            if (1LL * i * i <= LIM) {
                for (int j = i * i; j <= LIM; j += i) comp[j] = true;
            }
        }
    }

    auto is_prime = [&](long long x) -> bool {
        if (x < 2) return false;
        for (int p : primes) {
            if (1LL * p * p > x) break;
            if (x % p == 0) return false;
        }
        return true;
    };

    int digits[10] = {};
    bool used[10] = {};
    long long answer = -1;

    function<bool(int)> dfs = [&](int idx) -> bool {
        if (idx == k) {
            long long num = 0;
            for (int i = 0; i < n; i++) num = num * 10 + digits[pat[i]];
            if (is_prime(num)) {
                answer = num;
                return true;
            }
            return false;
        }
        for (int d = 0; d <= 9; d++) {
            if (used[d]) continue;
            if (idx == 0 && d == 0) continue;
            used[d] = true;
            digits[idx] = d;
            if (dfs(idx + 1)) return true;
            used[d] = false;
        }
        return false;
    };

    dfs(0);
    cout << answer << "\n";
    return 0;
}
