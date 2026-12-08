#include <cstdio>
#include <vector>
#include <map>
using namespace std;
typedef long long ll;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<vector<int>> pre(n+1, vector<int>(m,0));
    for(int i=1;i<=n;i++){
        ll x; if(scanf("%lld",&x)!=1) return 0;
        pre[i]=pre[i-1];
        for(int j=0;j<m;j++) if(x>>j&1) pre[i][j]++;
    }
    // 均衡区间 [l,r]：pre[r][j]-pre[l-1][j] 全部相等
    // 等价于 (pre[r][j]-pre[r][0]) == (pre[l-1][j]-pre[l-1][0])
    // 把向量 (pre[i][j]-pre[i][0]) 做哈希找最早出现位置
    map<vector<int>,int> first;
    vector<int> key(m-1);
    vector<int> zero(m-1,0);
    first[zero]=0;
    int ans=0;
    for(int i=1;i<=n;i++){
        for(int j=1;j<m;j++) key[j-1]=pre[i][j]-pre[i][0];
        auto it=first.find(key);
        if(it==first.end()) first[key]=i;
        else ans=max(ans, i-it->second);
    }
    printf("%d\n", ans);
    return 0;
}
