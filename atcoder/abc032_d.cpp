#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long W;
    if(!(cin>>N>>W)) return 0;
    vector<long long> v(N),w(N);
    long long maxw=0,maxv=0,sumw=0,sumv=0;
    for(int i=0;i<N;i++){cin>>v[i]>>w[i]; maxw=max(maxw,w[i]); maxv=max(maxv,v[i]); sumw+=w[i]; sumv+=v[i];}
    long long ans=0;
    if(N<=30){
        int h1=N/2,h2=N-h1;
        vector<pair<long long,long long>> s1,s2;
        for(int m=0;m<(1<<h1);m++){
            long long ww=0,vv=0;
            for(int i=0;i<h1;i++) if(m>>i&1){ ww+=w[i]; vv+=v[i]; }
            if(ww<=W) s1.push_back({ww,vv});
        }
        for(int m=0;m<(1<<h2);m++){
            long long ww=0,vv=0;
            for(int i=0;i<h2;i++) if(m>>i&1){ ww+=w[h1+i]; vv+=v[h1+i]; }
            if(ww<=W) s2.push_back({ww,vv});
        }
        sort(s2.begin(),s2.end());
        vector<long long> pref(s2.size());
        long long best=0;
        for(size_t i=0;i<s2.size();i++){ best=max(best,s2[i].second); pref[i]=best; }
        for(auto &p:s1){
            long long rem=W-p.first;
            int idx=upper_bound(s2.begin(),s2.end(),make_pair(rem,(long long)4e18))-s2.begin()-1;
            if(idx>=0) ans=max(ans,p.second+pref[idx]);
        }
    } else if(maxw<=1000){
        int cap=(int)min<long long>(sumw,W);
        vector<long long> dp(cap+1,0);
        for(int i=0;i<N;i++){
            for(int j=cap;j>=(int)w[i];j--) dp[j]=max(dp[j],dp[j-(int)w[i]]+v[i]);
        }
        ans=dp[cap];
    } else {
        int cap=(int)sumv;
        const long long INFL=4e18;
        vector<long long> dp(cap+1,INFL);
        dp[0]=0;
        for(int i=0;i<N;i++){
            for(int j=cap;j>=(int)v[i];j--) if(dp[j-(int)v[i]]<INFL) dp[j]=min(dp[j],dp[j-(int)v[i]]+w[i]);
        }
        for(int j=0;j<=cap;j++) if(dp[j]<=W) ans=max(ans,(long long)j);
    }
    cout<<ans<<"\n";
    return 0;
}
