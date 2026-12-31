#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2) return 0;
    vector<long long> v(n);
    for(int i=0;i<n;i++) scanf("%lld",&v[i]);
    long long ans=0;
    for(int l=0;l<=min(n,k);l++)for(int r=0;r+l<=min(n,k);r++){
        int rem=k-l-r;
        vector<long long> hand;
        for(int i=0;i<l;i++) hand.push_back(v[i]);
        for(int i=0;i<r;i++) hand.push_back(v[n-1-i]);
        sort(hand.begin(),hand.end());
        long long s=0; for(long long x: hand) s+=x;
        for(int i=0;i<(int)hand.size()&&i<rem;i++){
            if(hand[i]<0) s-=hand[i]; else break;
        }
        ans=max(ans,s);
    }
    printf("%lld\n",ans);
    return 0;
}
