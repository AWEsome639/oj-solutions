#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string A, B;
    string out;
    while (T--) {
        cin >> A >> B;
        int n = (int)A.size(), m = (int)B.size();
        vector<int> prev(m + 1), cur(m + 1);
        for (int j = 0; j <= m; ++j) prev[j] = j;
        for (int i = 1; i <= n; ++i) {
            cur[0] = i;
            for (int j = 1; j <= m; ++j) {
                int cost = (A[i - 1] == B[j - 1]) ? 0 : 1;
                int v = prev[j] + 1;
                int ins = cur[j - 1] + 1;
                int rep = prev[j - 1] + cost;
                if (ins < v) v = ins;
                if (rep < v) v = rep;
                cur[j] = v;
            }
            prev.swap(cur);
        }
        out += to_string(prev[m]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
