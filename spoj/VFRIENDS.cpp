#include <bits/stdc++.h>
using namespace std;
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    vector<int> d;
    vector<long long> suf;
    while(T--){
        int N;
        if(scanf("%d",&N)!=1) break;
        d.assign(N,0);
        long long tot=0;
        for(int i=0;i<N;i++){ scanf("%d",&d[i]); tot+=d[i]; }
        sort(d.begin(),d.end(),greater<int>());
        suf.assign(N+1,0);
        for(int i=N-1;i>=0;i--) suf[i]=suf[i+1]+d[i];
        bool ok=true;
        if(tot%2!=0) ok=false;
        if(ok) for(int k=1;k<=N;k++){
            long long lhs=suf[0]-suf[k];
            // tail = a[k..N-1]; count elements > k
            int lo=k, hi=N; // first idx with d[idx] <= k
            while(lo<hi){
                int mid=(lo+hi)/2;
                if(d[mid]>k) lo=mid+1; else hi=mid;
            }
            int big=lo-k;
            long long S=(long long)big*(long long)k + (suf[lo]-suf[N]);
            if(lhs > (long long)k*(k-1)+S){ ok=false; break; }
        }
        puts(ok?"HAPPY":"SAD");
    }
    return 0;
}
