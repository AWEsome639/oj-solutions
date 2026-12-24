#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    string out;
    while (scanf("%d", &N) == 1) {
        vector<pair<int,int>> a(N);
        for (int i = 1; i <= N; ++i) { int v; scanf("%d", &v); a[i - 1] = {v, -i}; }
        sort(a.begin(), a.end());
        for (int i = 0; i < N; ++i) {
            if (i) out.push_back(' ');
            out += to_string(-a[i].second);
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
