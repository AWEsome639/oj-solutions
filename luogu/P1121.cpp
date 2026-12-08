#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll NEG=-(ll)4e18;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> a(n);
    ll total=0;
    for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; total+=a[i]; }
    if(n==2){ printf("%lld\n", a[0]+a[1]); return 0; }
    // 前缀和 P2[i] = a[0..i-1]
    vector<ll> P2(n+1,0);
    for(int i=0;i<n;i++) P2[i+1]=P2[i]+a[i];
    // 情况 A：两段都不跨越边界（线性两段最大）
    vector<ll> preMax(n), sufMax(n);
    { ll cur=a[0], run=a[0]; preMax[0]=run; for(int i=1;i<n;i++){ cur=max(a[i],cur+a[i]); run=max(run,cur); preMax[i]=run; } }
    { ll cur=a[n-1], run=a[n-1]; sufMax[n-1]=run; for(int i=n-2;i>=0;i--){ cur=max(a[i],cur+a[i]); run=max(run,cur); sufMax[i]=run; } }
    ll ans1=NEG;
    for(int i=0;i+1<n;i++) ans1=max(ans1, preMax[i]+sufMax[i+1]);
    // 情况 B：有一段跨越边界 = (前缀[0..i] + 后缀[j..n-1]) + 中间段[k..l]
    // P[k]  = max(0, max_{0<=i<k} prefSum(i))；Pn[k] = max_{0<=i<k} prefSum(i)
    // Q[l]  = max(0, max_{l<j<=n-1} sufSum(j))；Qn[l] = max_{l<j<=n-1} sufSum(j)
    vector<ll> P(n,NEG), Pn(n,NEG), Q(n,NEG), Qn(n,NEG);
    {
        ll bestEmpty=0, bestNE=NEG;
        for(int k=0;k<n;k++){
            P[k]=max(bestEmpty,bestNE); Pn[k]=bestNE;
            // 把 i = k 加入（作为下一轮的候选）
            ll ps=P2[k+1];
            bestEmpty=max(bestEmpty, ps); bestNE=max(bestNE, ps);
        }
    }
    {
        ll bestEmpty=0, bestNE=NEG;
        for(int l=n-1;l>=0;l--){
            Q[l]=max(bestEmpty,bestNE); Qn[l]=bestNE;
            ll ss=total-P2[l];     // sufSum 从 l 开始
            bestEmpty=max(bestEmpty, ss); bestNE=max(bestNE, ss);
        }
    }
    auto maxArc=[&](const vector<ll>&A,const vector<ll>&B)->ll{
        ll res=NEG, best=NEG;
        for(int l=0;l<n;l++){
            int k=l;
            if(A[k]>NEG/2){ ll cand=A[k]-P2[k]; if(cand>best) best=cand; }
            if(best>NEG/2 && B[l]>NEG/2){
                ll v=best + P2[l+1] + B[l];
                if(v>res) res=v;
            }
        }
        return res;
    };
    ll ans2=max(maxArc(P,Qn), maxArc(Pn,Q));
    printf("%lld\n", max(ans1,ans2));
    return 0;
}
