#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, B;
    if (scanf("%d %d", &n, &B) != 2) return 0;

    vector<string> cur(1, "");
    for (int level = 0; level < n; ++level) {
        vector<string> nxt;
        nxt.reserve(cur.size() * (size_t)B);
        for (int d = 0; d < B; ++d) {
            char c = (d < 10) ? (char)('0' + d) : (char)('A' + d - 10);
            if (d % 2 == 0) {
                for (size_t i = 0; i < cur.size(); ++i) nxt.push_back(c + cur[i]);
            } else {
                for (size_t i = cur.size(); i-- > 0; ) nxt.push_back(c + cur[i]);
            }
        }
        cur.swap(nxt);
    }

    string out;
    out.reserve(cur.size() * (size_t)(n + 1));
    for (size_t i = 0; i < cur.size(); ++i) {
        out += cur[i];
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
