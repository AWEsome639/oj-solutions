#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    bool firstCase = true;
    while (cin >> N) {
        if (N == 0) break;
        long long s1 = 0, s2 = 0;
        vector<string> out;
        for (int i = 0; i < N; ++i) {
            string cmd; long long m;
            cin >> cmd >> m;
            if (cmd == "DROP") {
                out.push_back("DROP 2 " + to_string(m));
                s2 += m;
            } else { // TAKE
                long long need = m;
                while (need > 0) {
                    if (s1 == 0) {
                        if (s2 == 0) break;
                        out.push_back("MOVE 2->1 " + to_string(s2));
                        s1 = s2;
                        s2 = 0;
                    }
                    long long take = min(s1, need);
                    out.push_back("TAKE 1 " + to_string(take));
                    s1 -= take;
                    need -= take;
                }
            }
        }
        if (!firstCase) cout << '\n';
        firstCase = false;
        for (const string &line : out) cout << line << '\n';
    }
    return 0;
}
