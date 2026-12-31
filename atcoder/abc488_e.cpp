#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N; ll K;
ll A[100005], P[100005], B[100005], tmp[100005];
ll cntGE(ll t){
    for(int i=0;i<=N;i++){ B[i]=P[i]-t*i; tmp[i]=B[i]; }
    sort(tmp,tmp+N+1);
    int m=(int)(unique(tmp,tmp+N+1)-tmp);
    vector<int> bit(m+1,0);
    ll res=0;
    for(int i=0;i<=N;i++){
        int rk=(int)(lower_bound(tmp,tmp+m,B[i])-tmp)+1;
        for(int x=rk;x>0;x-=x&-x) res+=bit[x];
        for(int x=rk;x<=m;x+=x&-x) bit[x]++;
    }
    return res;
}
int main(){
    scanf("%d %lld",&N,&K);
    ll mx=0;
    for(int i=1;i<=N;i++){scanf("%lld",&A[i]); mx=max(mx,A[i]); P[i]=P[i-1]+A[i];}
    ll total=(ll)N*(N+1)/2, need=total-K+1;
    ll lo=1, hi=mx, ans=1;
    while(lo<=hi){ ll mid=(lo+hi)/2; if(cntGE(mid)>=need){ans=mid; lo=mid+1;} else hi=mid-1; }
    printf("%lld\n",ans);
    return 0;
}
