#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, M, W;
    if (scanf("%d %d %d", &N, &M, &W) != 3) return 0;
    vector<int> diff(W + 1, 0);
    for (int i = 0; i < N; ++i) {
        int L, R;
        scanf("%d %d", &L, &R);
        ++diff[L];
        if (R + 1 < W) --diff[R + 1];
    }
    for (int i = 1; i < W; ++i) diff[i] += diff[i - 1];
    string out;
    for (int i = 0; i < M; ++i) {
        int a;
        scanf("%d", &a);
        out += to_string(diff[a]);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
