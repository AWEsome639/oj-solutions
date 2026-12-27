#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    scanf("%d", &T);
    for(int case_num = 1; case_num <= T; ++case_num) {
        long long N;
        scanf("%lld", &N);
        // Compute S = N*(N+1)/2
        long long S = N * (N + 1) / 2;
        int ans = S % 2;
        printf("Case %d: %d\n", case_num, ans);
    }
    return 0;
}
