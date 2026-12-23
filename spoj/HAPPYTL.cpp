#include <bits/stdc++.h>
using namespace std;

struct Call {
    long long start;
    long long end;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int n, m;
        cin >> n >> m;

        if (n == 0 && m == 0) {
            break;
        }

        vector<Call> calls(n);

        for (int i = 0; i < n; ++i) {
            long long source, destination, start, duration;
            cin >> source >> destination >> start >> duration;
            calls[i].start = start;
            calls[i].end = start + duration;
        }

        for (int i = 0; i < m; ++i) {
            long long queryStart, queryDuration;
            cin >> queryStart >> queryDuration;
            long long queryEnd = queryStart + queryDuration;

            int answer = 0;

            for (const Call &call : calls) {
                if (call.start < queryEnd && queryStart < call.end) {
                    ++answer;
                }
            }

            cout << answer << '\n';
        }
    }

    return 0;
}
