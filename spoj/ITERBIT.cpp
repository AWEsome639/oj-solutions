#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXB = 1700;
const int MAXK = 5;

vector<int> toBinary(const string &s) {
    vector<int> num;
    int len = (int)s.size();
    for (int i = len; i > 0; i -= 9) {
        int l = max(0, i - 9);
        int v = 0;
        for (int j = l; j < i; ++j) {
            v = v * 10 + (s[j] - '0');
        }
        num.push_back(v);
    }

    vector<int> bits;
    while (!num.empty()) {
        long long rem = 0;
        for (int i = (int)num.size() - 1; i >= 0; --i) {
            long long cur = rem * 1000000000LL + num[i];
            num[i] = (int)(cur >> 1);
            rem = cur & 1;
        }
        bits.push_back((int)rem);
        while (!num.empty() && num.back() == 0) {
            num.pop_back();
        }
    }
    reverse(bits.begin(), bits.end());
    return bits;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    vector<string> inN(T);
    vector<int> inK(T);
    vector<int> need(MAXK + 1, 0);
    for (int i = 0; i < T; ++i) {
        cin >> inN[i] >> inK[i];
        if (inK[i] >= 1 && inK[i] <= MAXK) {
            need[inK[i]] = 1;
        }
    }

    // popcount for small integers
    vector<int> pc(MAXB + 2, 0);
    for (int i = 1; i <= MAXB + 1; ++i) {
        pc[i] = pc[i >> 1] + (i & 1);
    }

    // g[s] = smallest k such that s reaches 1 after k bitcount steps
    vector<int> g(MAXB + 2, 0);
    g[1] = 1;
    for (int s = 2; s <= MAXB; ++s) {
        int p = pc[s];
        if (p == 1) {
            g[s] = 1;
        } else {
            g[s] = 1 + g[p];
        }
    }

    // isS[k][s] is true when a number with popcount s has answer k
    vector<vector<int>> isS(MAXK + 1, vector<int>(MAXB + 2, 0));
    isS[1][1] = 1;
    for (int s = 2; s <= MAXB; ++s) {
        int k = 1 + g[s];
        if (k >= 1 && k <= MAXK) {
            isS[k][s] = 1;
        }
    }

    int stride = MAXB + 2;
    vector<int> answer(T, 0);

    for (int k = 1; k <= MAXK; ++k) {
        if (!need[k]) {
            continue;
        }

        // G[r][c] = number of ways to choose r more bits
        // so that the final popcount belongs to isS[k], given c ones already.
        vector<int> G((MAXB + 1) * stride, 0);
        for (int c = 0; c <= MAXB; ++c) {
            G[c] = isS[k][c];
        }
        for (int r = 1; r <= MAXB; ++r) {
            int base = r * stride;
            int prev = (r - 1) * stride;
            for (int c = 0; c + r <= MAXB; ++c) {
                int v = G[prev + c] + G[prev + c + 1];
                if (v >= MOD) {
                    v -= MOD;
                }
                G[base + c] = v;
            }
        }

        for (int idx = 0; idx < T; ++idx) {
            if (inK[idx] != k) {
                continue;
            }

            vector<int> bits = toBinary(inN[idx]);
            int L = (int)bits.size();
            long long res = 0;
            int ones = 0;

            for (int i = 0; i < L; ++i) {
                if (bits[i] == 1) {
                    int r = L - 1 - i;
                    res += G[r * stride + ones];
                    if (res >= MOD) {
                        res -= MOD;
                    }
                    ++ones;
                }
            }

            if (isS[k][ones]) {
                ++res;
                if (res >= MOD) {
                    res -= MOD;
                }
            }

            answer[idx] = (int)res;
        }
    }

    for (int i = 0; i < T; ++i) {
        cout << answer[i] << '\n';
    }

    return 0;
}
