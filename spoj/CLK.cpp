#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<pair<int, uint64_t>> states;
    states.reserve(184756);
    function<void(int, int, uint64_t, int)> gen = [&](int pos, int maxH, uint64_t code, int sum) {
        if (pos == 10) {
            states.push_back({sum, code});
            return;
        }
        int lo = (pos == 0 ? 1 : 0);
        for (int h = lo; h <= maxH; ++h) {
            gen(pos + 1, h, code | ((uint64_t)h << (4 * pos)), sum + h);
        }
    };
    gen(0, 10, 0, 0);
    sort(states.begin(), states.end());

    unordered_map<uint64_t, unsigned char> win;
    win.reserve(300000);
    win.max_load_factor(0.7f);

    for (const auto &st : states) {
        uint64_t code = st.second;
        int h[10];
        for (int j = 0; j < 10; ++j) h[j] = (int)((code >> (4 * j)) & 15ULL);
        bool w = false;
        for (int c = 0; c < 10 && !w; ++c) {
            if (h[c] == 0) break; // non-increasing => rest are 0
            int rStart = (c == 0 ? 2 : 1);
            for (int r = rStart; r <= h[c] && !w; ++r) {
                uint64_t nxt = 0;
                int r1 = r - 1;
                for (int j = 0; j < 10; ++j) {
                    int val;
                    if (j < c) val = h[j];
                    else val = min(h[j], r1);
                    nxt |= ((uint64_t)val << (4 * j));
                }
                auto it = win.find(nxt);
                if (it != win.end() && it->second == 0) w = true;
            }
        }
        win[code] = (unsigned char)(w ? 1 : 0);
    }

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        uint64_t code = 0;
        for (int j = 0; j < 10; ++j) {
            int x;
            cin >> x;
            code |= ((uint64_t)x << (4 * j));
        }
        auto it = win.find(code);
        if (it != win.end() && it->second) cout << "W\n";
        else cout << "L\n";
    }
    return 0;
}
