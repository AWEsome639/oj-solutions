#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 1000000000LL;

// divide decimal string s by 4; return quotient, remainder via ref
pair<string, int> div4(const string &s) {
    string q;
    int rem = 0;
    for (char ch : s) {
        int cur = rem * 10 + (ch - '0');
        q.push_back(char('0' + cur / 4));
        rem = cur % 4;
    }
    size_t pos = q.find_first_not_of('0');
    if (pos == string::npos) q = "0";
    else q = q.substr(pos);
    return {q, rem};
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string n;
    cin >> n;

    vector<int> dig;
    string cur = n;
    while (cur != "0") {
        auto p = div4(cur);
        dig.push_back(p.second);
        cur = p.first;
    }
    if (dig.empty()) dig.push_back(0);

    // carry state -1,0,1
    const int INF = 1e9;
    vector<long long> cost(3, INF), ways(3, 0);
    cost[1] = 0; ways[1] = 1;

    for (int d : dig) {
        vector<long long> ncost(3, INF), nways(3, 0);
        for (int ci = 0; ci < 3; ++ci) {
            if (ways[ci] == 0) continue;
            int cin = ci - 1;
            int t = d + cin;
            for (int co = 0; co < 3; ++co) {
                int cout = co - 1;
                int c = t - 4 * cout;
                long long nc = cost[ci] + abs(c);
                if (nc < ncost[co]) {
                    ncost[co] = nc;
                    nways[co] = ways[ci];
                } else if (nc == ncost[co]) {
                    nways[co] = (nways[co] + ways[ci]) % MOD;
                }
            }
        }
        cost = ncost; ways = nways;
    }

    for (int extra = 0; extra < 2; ++extra) {
        vector<long long> ncost(3, INF), nways(3, 0);
        for (int ci = 0; ci < 3; ++ci) {
            if (ways[ci] == 0) continue;
            int cin = ci - 1;
            int t = cin;
            for (int co = 0; co < 3; ++co) {
                int cout = co - 1;
                int c = t - 4 * cout;
                long long nc = cost[ci] + abs(c);
                if (nc < ncost[co]) {
                    ncost[co] = nc;
                    nways[co] = ways[ci];
                } else if (nc == ncost[co]) {
                    nways[co] = (nways[co] + ways[ci]) % MOD;
                }
            }
        }
        cost = ncost; ways = nways;
    }

    cout << ways[1] << '\n';
    return 0;
}
// Time: O(L * 9), Memory: O(L)
