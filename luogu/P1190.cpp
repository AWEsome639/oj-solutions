#include <cstdio>
#include <queue>
#include <vector>
using namespace std;
int main(){
    int n,m; if(scanf("%d%d",&n,&m)!=2) return 0;
    priority_queue<long long,vector<long long>,greater<long long>> q;
    for(int i=0;i<m;i++) q.push(0);
    for(int i=0;i<n;i++){
        long long w; scanf("%lld",&w);
        long long t=q.top(); q.pop();
        q.push(t+w);
    }
    long long ans=0;
    while(!q.empty()){ ans=max(ans,q.top()); q.pop(); }
    printf("%lld\n",ans);
    return 0;
}
