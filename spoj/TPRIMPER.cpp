#include <bits/stdc++.h>
using namespace std;

const int MAXN = 10000000;
vector<bool> is_prime(MAXN + 1, true);

void sieve() {
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= MAXN; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAXN; j += i)
                is_prime[j] = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    sieve();

    int t;
    cin >> t;
    unordered_map<string, int> cache;
    while (t--) {
        int n;
        cin >> n;
        string s = to_string(n);
        sort(s.begin(), s.end());
        if (cache.find(s) != cache.end()) {
            cout << cache[s] << '\n';
            continue;
        }

        int freq[10] = {0};
        for (char c : s) freq[c - '0']++;

        int count = 0;
        function<void(string)> dfs = [&](string cur) {
            if ((int)cur.size() == (int)s.size()) {
                if (cur[0] != '0') {
                    int val = stoi(cur);
                    if (is_prime[val]) count++;
                }
                return;
            }
            for (int d = 0; d <= 9; ++d) {
                if (freq[d] > 0) {
                    freq[d]--;
                    dfs(cur + char('0' + d));
                    freq[d]++;
                }
            }
        };
        dfs("");
        cache[s] = count;
        cout << count << '\n';
    }
    return 0;
}
