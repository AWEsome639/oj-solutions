#include <bits/stdc++.h>
using namespace std;

int main(){
    int N; long long K;
    if(scanf("%d %lld", &N, &K)!=2) return 0;
    vector<long long> A(N);
    long long S = 0;
    for(int i = 0; i < N; i++){ scanf("%lld", &A[i]); S += A[i]; }
    vector<long long> divs;
    for(long long d = 1; d * d <= S; d++){
        if(S % d == 0){ divs.push_back(d); if(d != S / d) divs.push_back(S / d); }
    }
    sort(divs.rbegin(), divs.rend());
    long long ans = 1;
    vector<long long> r(N), pref(N + 1);
    for(long long g : divs){
        long long sumr = 0;
        for(int i = 0; i < N; i++){ r[i] = A[i] % g; sumr += r[i]; }
        long long c = sumr / g;
        long long t = N - c;
        if(t < 0 || t > N) continue;
        sort(r.begin(), r.end());
        pref[0] = 0;
        for(int i = 0; i < N; i++) pref[i + 1] = pref[i] + r[i];
        long long cost = pref[t];
        if(cost <= K){ ans = g; break; }
    }
    printf("%lld\n", ans);
    return 0;
}
