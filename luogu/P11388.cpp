#include <cstdio>
#include <vector>
#include <queue>
#include <cstdlib>
using namespace std;
int main(){
    int n; long long k;
    if(scanf("%d %lld",&n,&k)!=2)return 0;
    vector<long long> a(n);
    for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
    vector<char> vis(n,0);
    queue<int> q;
    vis[0]=1; q.push(0);
    while(!q.empty()){
        int i=q.front(); q.pop();
        for(int j=i+1;j<n;j++){
            if(vis[j])continue;
            if(llabs(a[i]-a[j])<=k){ vis[j]=1; q.push(j); }
        }
    }
    for(int i=0;i<n;i++) printf("%d%c", vis[i]?1:0, i==n-1?'\n':' ');
    return 0;
}
