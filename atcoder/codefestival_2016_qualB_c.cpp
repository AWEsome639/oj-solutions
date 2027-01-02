#include <bits/stdc++.h>
using namespace std;

int main(){
    int W, H;
    if(scanf("%d %d", &W, &H)!=2) return 0;
    vector<long long> p(W), q(H);
    for(int i = 0; i < W; i++) scanf("%lld", &p[i]);
    for(int j = 0; j < H; j++) scanf("%lld", &q[j]);
    sort(p.begin(), p.end());
    sort(q.begin(), q.end());
    long long ans = 0;
    int pcnt = 0, qcnt = 0, i = 0, j = 0;
    while(i < W || j < H){
        if(j == H || (i < W && p[i] <= q[j])){
            ans += p[i] * (long long)(H + 1 - qcnt);
            i++; pcnt++;
        } else {
            ans += q[j] * (long long)(W + 1 - pcnt);
            j++; qcnt++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
