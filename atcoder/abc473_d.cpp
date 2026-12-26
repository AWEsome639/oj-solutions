#include <bits/stdc++.h>
using namespace std;

int N, K;
int A[11];
string output;

void dfs(int idx, int rem) {
    if (idx == N - 1) {
        int w = N;
        if (rem % w != 0) return;
        A[idx] = rem / w;
        for (int i = 0; i < N; i++) {
            if (i > 0) output.push_back(' ');
            output += to_string(A[i]);
        }
        output.push_back('\n');
        return;
    }
    int w = idx + 1;
    int maxv = rem / w;
    for (int v = 0; v <= maxv; v++) {
        A[idx] = v;
        dfs(idx + 1, rem - v * w);
    }
}

int main() {
    scanf("%d %d", &N, &K);
    output.reserve(1 << 20);
    dfs(0, K);
    fwrite(output.data(), 1, output.size(), stdout);
    return 0;
}
