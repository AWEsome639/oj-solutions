#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int H;
    if (!(cin >> H)) return 0;

    while (H--) {
        int n, k, p;
        cin >> n >> k >> p;

        vector<int> a(p + 1);
        for (int i = 1; i <= p; ++i) cin >> a[i];

        const int INF = p + 1;

        // nxt[i] = next position after i that asks for the same car
        vector<int> nxt(p + 1, INF);
        vector<int> last(n + 1, INF);
        for (int i = p; i >= 1; --i) {
            nxt[i] = last[a[i]];
            last[a[i]] = i;
        }

        // last[c] now stores the first occurrence of car c
        vector<char> onFloor(n + 1, 0);
        vector<int> curNext(n + 1, INF);

        // Max-heap by next use position; lazy deletion is used
        priority_queue<pair<int, int> > pq;
        int cnt = 0;
        long long ans = 0;

        for (int i = 1; i <= p; ++i) {
            int c = a[i];

            if (onFloor[c]) {
                // Already on the floor, just refresh its next use
                curNext[c] = nxt[i];
                pq.push(make_pair(curNext[c], c));
            } else {
                ++ans;

                if (cnt < k) {
                    ++cnt;
                    onFloor[c] = 1;
                    curNext[c] = nxt[i];
                    pq.push(make_pair(curNext[c], c));
                } else {
                    // Evict the car whose next use is farthest in the future
                    while (!pq.empty()) {
                        pair<int, int> t = pq.top();
                        int pos = t.first;
                        int x = t.second;

                        if (!onFloor[x] || pos != curNext[x]) {
                            pq.pop();
                            continue;
                        }

                        pq.pop();
                        onFloor[x] = 0;
                        break;
                    }

                    onFloor[c] = 1;
                    curNext[c] = nxt[i];
                    pq.push(make_pair(curNext[c], c));
                }
            }
        }

        cout << ans << "\n";
    }

    return 0;
}
