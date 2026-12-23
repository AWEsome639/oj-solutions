#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N, K;
        scanf("%d %d", &N, &K);
        unordered_map<string,int> cnt;
        set<pair<int,string>> active; // (-count, word)
        deque<string> window;
        out += "Case " + to_string(tc) + ":\n";
        for (int i = 0; i < N; ++i) {
            char buf[16];
            scanf("%s", buf);
            string w = buf;
            // add
            auto it = cnt.find(w);
            if (it != cnt.end() && it->second > 0) {
                active.erase({-it->second, w});
                it->second++;
            } else {
                if (it == cnt.end()) cnt[w] = 1; else it->second = 1;
            }
            active.insert({-cnt[w], w});
            window.push_back(w);
            if ((int)window.size() > K) {
                string old = window.front();
                window.pop_front();
                auto it2 = cnt.find(old);
                active.erase({-it2->second, old});
                it2->second--;
                if (it2->second > 0) active.insert({-it2->second, old});
            }
            auto best = active.begin();
            out += best->second;
            out.push_back(' ');
            out += to_string(-best->first);
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
