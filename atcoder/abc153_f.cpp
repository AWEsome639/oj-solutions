#include <bits/stdc++.h>
using namespace std;
int main(){
    int n; long long dd,a;
    if(scanf("%d %lld %lld",&n,&dd,&a)!=3) return 0;
    vector<pair<long long,long long>> ms(n);
    for(int i=0;i<n;i++) scanf("%lld %lld",&ms[i].first,&ms[i].second);
    sort(ms.begin(),ms.end());
    long long ans=0, add=0;
    priority_queue<pair<long long,long long>,vector<pair<long long,long long>>,greater<pair<long long,long long>>> pq;
    for(int i=0;i<n;i++){
        long long x=ms[i].first, h=ms[i].second;
        while(!pq.empty() && pq.top().first < x){ add-=pq.top().second; pq.pop(); }
        long long cur=h-add;
        if(cur>0){
            long long cnt=(cur+a-1)/a;
            ans+=cnt;
            long long tot=cnt*a;
            add+=tot;
            pq.push({x+2*dd, tot});
        }
    }
    printf("%lld\n",ans);
    return 0;
}
