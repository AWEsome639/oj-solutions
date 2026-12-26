#include <bits/stdc++.h>
using namespace std;

const int MAXD = 1500005;

int bit[MAXD + 1];

void update(int idx, int val) {
    for (idx++; idx <= MAXD; idx += idx & (-idx))
        bit[idx] += val;
}

int query(int idx) {
    // sum from 0 to idx
    int s = 0;
    for (idx++; idx > 0; idx -= idx & (-idx))
        s += bit[idx];
    return s;
}

int main() {
    int N;
    scanf("%d", &N);
    vector<int> A(N);
    for (int i = 0; i < N; i++) scanf("%d", &A[i]);
    
    vector<long long> d(N);
    vector<long long> g(N, 0);
    
    // g[0] = 0 (year 1, no adults before)
    // d[0] = A[0] + g[0] + 1 = A[0] + 1
    // For year i (1-indexed), g_i = count of j < i with d_j >= i
    
    for (int i = 0; i < N; i++) {
        int year = i + 1; // 1-indexed year
        if (i > 0) {
            // g_i = count of j < i with d_j >= year
            // = total added so far - count of d_j < year
            int total = i; // j from 0 to i-1
            int less = query(year - 1); // count of d_j <= year - 1, i.e., d_j < year
            g[i] = total - less;
        }
        d[i] = (long long)A[i] + g[i] + year;
        update((int)d[i], 1);
    }
    
    for (int i = 0; i < N; i++) {
        long long b = max(0LL, d[i] - N);
        printf("%lld%c", b, i == N-1 ? '\n' : ' ');
    }
    
    return 0;
}
