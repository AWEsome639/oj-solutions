#include <bits/stdc++.h>
using namespace std;

static inline uint32_t encode(const array<int,4>& s) {
    uint32_t code = 0;
    for (int i = 0; i < 4; ++i) {
        code |= (static_cast<uint32_t>(s[i]) << (6 * i));
    }
    return code;
}

static inline void decode(uint32_t code, array<int,4>& s) {
    for (int i = 0; i < 4; ++i) {
        s[i] = (code >> (6 * i)) & 63;
    }
}

static inline bool inside(int r, int c) {
    return r >= 0 && r < 8 && c >= 0 && c < 8;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        array<int,4> start, target;
        for (int i = 0; i < 4; ++i) {
            int r, c;
            cin >> r >> c;
            start[i] = (r - 1) * 8 + (c - 1);
        }
        for (int i = 0; i < 4; ++i) {
            int r, c;
            cin >> r >> c;
            target[i] = (r - 1) * 8 + (c - 1);
        }
        sort(start.begin(), start.end());
        sort(target.begin(), target.end());

        uint32_t start_code = encode(start);
        uint32_t target_code = encode(target);

        if (start_code == target_code) {
            cout << "YES\n";
            continue;
        }

        unordered_set<uint32_t> visited;
        visited.reserve(1 << 20);
        visited.insert(start_code);

        queue<uint32_t> q;
        q.push(start_code);

        bool found = false;
        int depth = 0;

        while (!q.empty() && depth < 8) {
            int sz = (int)q.size();
            while (sz--) {
                uint32_t cur = q.front();
                q.pop();

                array<int,4> s;
                decode(cur, s);

                // generate moves
                for (int i = 0; i < 4; ++i) {
                    int r = s[i] / 8;
                    int c = s[i] % 8;

                    for (int dr = -1; dr <= 1; ++dr) {
                        for (int dc = -1; dc <= 1; ++dc) {
                            if ((dr == 0) == (dc == 0)) continue; // only 4 dirs

                            // adjacent move
                            int nr = r + dr;
                            int nc = c + dc;
                            if (inside(nr, nc)) {
                                int npos = nr * 8 + nc;
                                bool occupied = false;
                                for (int j = 0; j < 4; ++j) if (s[j] == npos) { occupied = true; break; }
                                if (!occupied) {
                                    array<int,4> ns = s;
                                    ns[i] = npos;
                                    sort(ns.begin(), ns.end());
                                    uint32_t ncode = encode(ns);
                                    if (ncode == target_code) {
                                        found = true;
                                        break;
                                    }
                                    if (visited.insert(ncode).second) {
                                        q.push(ncode);
                                    }
                                }
                            }

                            // jump move
                            int jr = r + 2 * dr;
                            int jc = c + 2 * dc;
                            if (inside(jr, jc)) {
                                int mid = (r + dr) * 8 + (c + dc);
                                int jpos = jr * 8 + jc;
                                bool mid_occ = false;
                                for (int j = 0; j < 4; ++j) if (s[j] == mid) { mid_occ = true; break; }
                                bool jpos_occ = false;
                                for (int j = 0; j < 4; ++j) if (s[j] == jpos) { jpos_occ = true; break; }
                                if (mid_occ && !jpos_occ) {
                                    array<int,4> ns = s;
                                    ns[i] = jpos;
                                    sort(ns.begin(), ns.end());
                                    uint32_t ncode = encode(ns);
                                    if (ncode == target_code) {
                                        found = true;
                                        break;
                                    }
                                    if (visited.insert(ncode).second) {
                                        q.push(ncode);
                                    }
                                }
                            }
                        }
                    }
                    if (found) break;
                }
                if (found) break;
            }
            if (found) break;
            ++depth;
        }

        cout << (found ? "YES" : "NO") << '\n';
    }

    return 0;
}
