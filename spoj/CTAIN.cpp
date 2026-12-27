#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> cap(n);
        for (int i = 0; i < n; ++i) cin >> cap[i];

        vector<int> target(n);
        for (int i = 0; i < n; ++i) cin >> target[i];

        // encode state: mixed radix
        vector<int> base(n);
        int total = 1;
        for (int i = 0; i < n; ++i) {
            base[i] = total;
            total *= (cap[i] + 1);
        }

        auto encode = [&](const vector<int>& st) {
            int code = 0;
            for (int i = 0; i < n; ++i) code += st[i] * base[i];
            return code;
        };

        auto decode = [&](int code, vector<int>& st) {
            for (int i = 0; i < n; ++i) {
                st[i] = (code / base[i]) % (cap[i] + 1);
            }
        };

        vector<int> start(n);
        for (int i = 0; i < n; ++i) start[i] = cap[i];

        int startCode = encode(start);
        int targetCode = encode(target);

        if (startCode == targetCode) {
            cout << 0 << "\n";
            continue;
        }

        vector<int> dist(total, -1);
        queue<int> q;
        dist[startCode] = 0;
        q.push(startCode);

        int answer = -1;
        while (!q.empty()) {
            int cur = q.front();
            q.pop();

            vector<int> st(n);
            decode(cur, st);

            // generate moves
            // 1. pour whole i into j
            for (int i = 0; i < n; ++i) {
                if (st[i] == 0) continue;
                for (int j = 0; j < n; ++j) {
                    if (i == j) continue;
                    if (st[j] + st[i] <= cap[j]) {
                        vector<int> ns = st;
                        ns[j] += ns[i];
                        ns[i] = 0;
                        int nc = encode(ns);
                        if (dist[nc] == -1) {
                            dist[nc] = dist[cur] + 1;
                            if (nc == targetCode) {
                                answer = dist[nc];
                                goto done;
                            }
                            q.push(nc);
                        }
                    }
                }
            }

            // 2. fill up j with part of i
            for (int i = 0; i < n; ++i) {
                if (st[i] == 0) continue;
                for (int j = 0; j < n; ++j) {
                    if (i == j) continue;
                    int room = cap[j] - st[j];
                    if (room <= 0) continue;
                    int t = min(st[i], room);
                    if (t > 0) {
                        vector<int> ns = st;
                        ns[j] += t;
                        ns[i] -= t;
                        int nc = encode(ns);
                        if (dist[nc] == -1) {
                            dist[nc] = dist[cur] + 1;
                            if (nc == targetCode) {
                                answer = dist[nc];
                                goto done;
                            }
                            q.push(nc);
                        }
                    }
                }
            }

            // 3. pour away whole i
            for (int i = 0; i < n; ++i) {
                if (st[i] == 0) continue;
                vector<int> ns = st;
                ns[i] = 0;
                int nc = encode(ns);
                if (dist[nc] == -1) {
                    dist[nc] = dist[cur] + 1;
                    if (nc == targetCode) {
                        answer = dist[nc];
                        goto done;
                    }
                    q.push(nc);
                }
            }
        }

        done:
        if (answer == -1) cout << "NO\n";
        else cout << answer << "\n";
    }

    return 0;
}
