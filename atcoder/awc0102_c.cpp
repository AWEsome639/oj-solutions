#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N; long long K; int S;
    cin >> N >> S >> K;
    vector<long long> A(N+1, 0), pre(N+1, 0);
    for (int i=1;i<=N;i++){ cin >> A[i]; pre[i] = pre[i-1] + A[i]; }
    int aMax = S-1, bMax = N-S;
    int par = (int)(K & 1LL);
    long long ans = 0;
    auto f = [&](int v)->long long {
        if (v < 0) return -1;
        if ((v & 1) == par) return v;
        return (long long)(v-1); // may be -1
    };
    // scenario 1: |x| comes from right side
    for (int b=0;b<=bMax;b++){
        long long fb = f(b);
        if (fb < 0) continue;
        long long lim = (K + fb)/2 - b;
        long long amax = min((long long)aMax, lim);
        if (amax < 0) continue;
        long long sum = pre[S+b] - pre[S-(int)amax-1];
        if (sum > ans) ans = sum;
    }
    // scenario 2: |x| comes from left side
    for (int a=0;a<=aMax;a++){
        long long fa = f(a);
        if (fa < 0) continue;
        long long lim = (K + fa)/2 - a;
        long long bmax = min((long long)bMax, lim);
        if (bmax < 0) continue;
        long long sum = pre[S+(int)bmax] - pre[S-a-1];
        if (sum > ans) ans = sum;
    }
    cout << ans << "\n";
    return 0;
}
