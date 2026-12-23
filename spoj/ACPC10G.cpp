#include <bits/stdc++.h>
using namespace std;

long long knightDistance(long long x, long long y) {
    if (x < 0) x = -x;
    if (y < 0) y = -y;
    if (x < y) swap(x, y);

    if (x == 1 && y == 0) return 3;
    if (x == 2 && y == 2) return 4;

    long long d = max((x + 1) / 2, (x + y + 2) / 3);
    if ((d + x + y) % 2 != 0) ++d;
    return d;
}

long long minAssignment(const vector<vector<long long>>& cost) {
    int n = (int)cost.size();
    const long long INF = 4000000000000000000LL;

    vector<long long> u(n + 1, 0), v(n + 1, 0);
    vector<int> p(n + 1, 0), way(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        p[0] = i;
        int j0 = 0;

        vector<long long> minv(n + 1, INF);
        vector<char> used(n + 1, false);

        do {
            used[j0] = true;
            int i0 = p[j0];
            long long delta = INF;
            int j1 = -1;

            for (int j = 1; j <= n; ++j) {
                if (!used[j]) {
                    long long cur = cost[i0 - 1][j - 1] - u[i0] - v[j];
                    if (cur < minv[j]) {
                        minv[j] = cur;
                        way[j] = j0;
                    }
                    if (minv[j] < delta) {
                        delta = minv[j];
                        j1 = j;
                    }
                }
            }

            for (int j = 0; j <= n; ++j) {
                if (used[j]) {
                    u[p[j]] += delta;
                    v[j] -= delta;
                } else {
                    minv[j] -= delta;
                }
            }

            j0 = j1;
        } while (p[j0] != 0);

        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }

    long long result = 0;
    for (int j = 1; j <= n; ++j) {
        result += cost[p[j] - 1][j - 1];
    }
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    int caseNo = 0;

    while (cin >> N && N != 0) {
        vector<pair<long long, long long>> knights(N), targets(N);

        for (int i = 0; i < N; ++i) {
            cin >> knights[i].first >> knights[i].second;
        }
        for (int i = 0; i < N; ++i) {
            cin >> targets[i].first >> targets[i].second;
        }

        vector<vector<long long>> cost(N, vector<long long>(N));

        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < N; ++j) {
                cost[i][j] = knightDistance(
                    knights[i].first - targets[j].first,
                    knights[i].second - targets[j].second
                );
            }
        }

        ++caseNo;
        cout << caseNo << ". " << minAssignment(cost) << '\n';
    }

    return 0;
}
