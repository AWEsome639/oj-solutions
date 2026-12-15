#include <bits/stdc++.h>
using namespace std;

string digits;
long long memo[12][10][4][4][2];
bool seen[12][10][4][4][2];

long long dfs(int pos, int prev, int run, int mask, int hasThree, bool tight) {
    if (pos == 11) {
        return (hasThree && mask != 3) ? 1LL : 0LL;
    }
    if (!tight && seen[pos][prev][run][mask][hasThree]) {
        return memo[pos][prev][run][mask][hasThree];
    }

    int limit = tight ? (digits[pos] - '0') : 9;
    int first = (pos == 0) ? 1 : 0;
    long long ans = 0;

    for (int d = first; d <= limit; ++d) {
        int nextRun;
        if (pos == 0) {
            nextRun = 1;
        } else if (d == prev) {
            nextRun = min(3, run + 1);
        } else {
            nextRun = 1;
        }

        int nextMask = mask;
        if (d == 4) nextMask |= 1;
        if (d == 8) nextMask |= 2;

        int nextHasThree = hasThree || (nextRun == 3);

        ans += dfs(pos + 1, d, nextRun, nextMask, nextHasThree,
                   tight && (d == limit));
    }

    if (!tight) {
        seen[pos][prev][run][mask][hasThree] = true;
        memo[pos][prev][run][mask][hasThree] = ans;
    }
    return ans;
}

long long countUpTo(string x) {
    while (x.size() > 1 && x[0] == '0') x.erase(x.begin());
    if (x.size() != 11) return 0;

    digits = x;
    memset(seen, 0, sizeof(seen));
    return dfs(0, 0, 0, 0, 0, true);
}

string minusOne(string x) {
    int i = (int)x.size() - 1;
    while (i >= 0 && x[i] == '0') {
        x[i] = '9';
        --i;
    }
    if (i >= 0) --x[i];

    int p = 0;
    while (p + 1 < (int)x.size() && x[p] == '0') ++p;
    return x.substr(p);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string L, R;
    cin >> L >> R;

    cout << countUpTo(R) - countUpTo(minusOne(L)) << '\n';
    return 0;
}
