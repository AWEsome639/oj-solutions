#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; scanf("%d",&N);
    vector<long long> A(N+1), B(N+1), P(N+1,0);
    for(int i=1;i<=N;i++) scanf("%lld",&A[i]);
    for(int i=1;i<=N;i++){ scanf("%lld",&B[i]); P[i]=P[i-1]+B[i]; }
    long long S=P[N];
    vector<long long> suf(N+2, LLONG_MIN), pre(N+1, LLONG_MIN);
    for(int i=N;i>=1;i--) suf[i]=max(suf[i+1], A[i]-P[i-1]);
    for(int i=1;i<=N;i++) pre[i]=max(pre[i-1], A[i]-S-P[i-1]);
    long long ans=LLONG_MAX;
    for(int j=1;j<=N;j++){
        long long v=P[j-1]+max(suf[j], pre[j-1]);
        ans=min(ans,v);
    }
    if(ans<0) ans=0;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(N), Memory: O(N)
