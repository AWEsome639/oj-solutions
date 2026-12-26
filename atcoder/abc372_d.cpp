#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    scanf("%d", &N);
    vector<int> H(N + 1);
    for (int i = 1; i <= N; i++) {
        scanf("%d", &H[i]);
    }
    
    // Compute nearest taller to the left using monotonic decreasing stack
    vector<int> L(N + 1, 0);
    vector<int> stk;
    for (int j = 1; j <= N; j++) {
        while (!stk.empty() && H[stk.back()] < H[j]) {
            stk.pop_back();
        }
        if (!stk.empty()) {
            L[j] = stk.back();
        }
        stk.push_back(j);
    }
    
    // Difference array for range updates
    vector<int> diff(N + 2, 0);
    for (int j = 1; j <= N; j++) {
        int lo = L[j];
        int hi = j - 1;
        if (lo <= hi) {
            diff[lo]++;
            diff[hi + 1]--;
        }
    }
    
    // Prefix sum to get final counts
    vector<int> c(N + 1, 0);
    int cur = 0;
    for (int i = 0; i <= N; i++) {
        cur += diff[i];
        if (i >= 1) {
            c[i] = cur;
        }
    }
    
    for (int i = 1; i <= N; i++) {
        printf("%d%c", c[i], i == N ? '\n' : ' ');
    }
    
    return 0;
}
