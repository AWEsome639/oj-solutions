#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    int caseNo = 0;

    while (cin >> n && n != 0) {
        vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
        }

        vector<int> sorted = a;
        sort(sorted.begin(), sorted.end());

        int pos[1000];
        for (int i = 0; i < n; ++i) {
            pos[sorted[i]] = i;
        }

        int globalMin = sorted[0];
        vector<bool> visited(n, false);

        long long answer = 0;

        for (int i = 0; i < n; ++i) {
            if (visited[i]) {
                continue;
            }

            int cur = i;
            int len = 0;
            long long sum = 0;
            int cycleMin = INT_MAX;

            while (!visited[cur]) {
                visited[cur] = true;
                int value = a[cur];

                ++len;
                sum += value;
                cycleMin = min(cycleMin, value);

                cur = pos[value];
            }

            if (len > 1) {
                // Use only elements inside this cycle.
                long long cost1 = sum + 1LL * (len - 2) * cycleMin;

                // Bring the global minimum into this cycle.
                long long cost2 = sum + cycleMin + 1LL * (len + 1) * globalMin;

                answer += min(cost1, cost2);
            }
        }

        cout << "Case " << ++caseNo << ": " << answer << "\n\n";
    }

    return 0;
}
