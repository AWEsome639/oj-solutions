#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,q; long long X;
    scanf("%d %d %lld",&n,&q,&X);
    vector<long long> W(n);
    long long S=0;
    for(int i=0;i<n;i++){ scanf("%lld",&W[i]); S+=W[i]; }
    vector<long long> P(2*n+1,0);
    for(int i=0;i<2*n;i++) P[i+1]=P[i]+W[i%n];
    long long full=(X-1)/S;
    long long rem=X-full*S;              /* 1 <= rem <= S */
    vector<long long> cntReal(n); vector<int> nxt(n);
    for(int i=0;i<n;i++){
        int lo=1,hi=n,mid;
        while(lo<hi){ mid=(lo+hi)/2; if(P[i+mid]-P[i]>=rem) hi=mid; else lo=mid+1; }
        long long total=full*n+lo;
        cntReal[i]=total;
        nxt[i]=(int)((i+total%n)%n);
    }
    vector<int> pos(n,-1);
    vector<long long> seqCnt;
    int cur=0;
    while(pos[cur]==-1){ pos[cur]=(int)seqCnt.size(); seqCnt.push_back(cntReal[cur]); cur=nxt[cur]; }
    int start=pos[cur], cycLen=(int)seqCnt.size()-start;
    for(int i=0;i<q;i++){
        long long K; scanf("%lld",&K);
        long long idx=K-1, ans;
        if(idx<(long long)start) ans=seqCnt[(size_t)idx];
        else ans=seqCnt[start+(size_t)((idx-start)%cycLen)];
        printf("%lld\n",ans);
    }
    return 0;
}
