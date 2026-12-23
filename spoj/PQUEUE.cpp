#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        deque<pair<int, bool>> q;   // (priority, is_my_job)
        int cnt[10] = {0};
        for (int i = 0; i < n; i++) {
            int p;
            cin >> p;
            cnt[p]++;
            q.push_back(make_pair(p, i == m));
        }

        int minutes = 0;
        int highest = 9;
        while (!q.empty()) {
            while (highest > 1 && cnt[highest] == 0) highest--;  // max priority present
            pair<int, bool> cur = q.front();
            q.pop_front();
            if (cur.first < highest) {
                q.push_back(cur);       // there is a more important job, go to the back
            } else {
                cnt[cur.first]--;       // print it
                minutes++;
                if (cur.second) break;  // my job is done
            }
        }
        cout << minutes << "\n";
    }
    return 0;
}
