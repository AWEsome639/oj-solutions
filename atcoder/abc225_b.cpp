#include <bits/stdc++.h>
// Check if the given tree is a star
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<int> deg(N + 1, 0); // degree of each vertex (1-based)
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        scanf("%d%d", &a, &b);
        deg[a]++;
        deg[b]++;
    }
    // In a star, one vertex has degree N-1, others have degree 1
    int cnt_deg1 = 0, cnt_degN_1 = 0;
    for (int i = 1; i <= N; ++i) {
        if (deg[i] == 1) cnt_deg1++;
        else if (deg[i] == N - 1) cnt_degN_1++;
    }
    if (cnt_degN_1 == 1 && cnt_deg1 == N - 1) {
        puts("Yes");
    } else {
        puts("No");
    }
    return 0;
}
