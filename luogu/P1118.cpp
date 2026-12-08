#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int n; ll target;
ll w[13];
vector<int> ans;
bool used[13];
int cur[13];
bool dfs(int pos,ll sum){
    if(pos==n) return sum==target;
    // 剩余可用数字
    vector<int> rem;
    for(int v=1;v<=n;v++) if(!used[v]) rem.push_back(v);
    // 剩余权重
    vector<ll> ws;
    for(int j=pos;j<n;j++) ws.push_back(w[j]);
    sort(ws.begin(), ws.end());
    // 最小：权重升序 × 数字降序
    vector<int> desc=rem; sort(desc.rbegin(), desc.rend());
    ll mn=0; for(size_t i=0;i<ws.size();i++) mn += ws[i]*desc[i];
    // 最大：权重升序 × 数字升序
    vector<int> asc=rem; sort(asc.begin(), asc.end());
    ll mx=0; for(size_t i=0;i<ws.size();i++) mx += ws[i]*asc[i];
    if(sum+mn > target) return false;
    if(sum+mx < target) return false;
    for(int v=1;v<=n;v++){
        if(used[v]) continue;
        used[v]=true; cur[pos]=v;
        if(dfs(pos+1, sum + w[pos]*v)) return true;
        used[v]=false;
    }
    return false;
}
int main(){
    if(scanf("%d %lld",&n,&target)!=2)return 0;
    // 杨辉三角取第 n-1 行
    ll C[13][13]={0};
    for(int i=0;i<=12;i++){ C[i][0]=1; for(int j=1;j<=i;j++) C[i][j]=C[i-1][j-1]+C[i-1][j]; }
    for(int j=0;j<n;j++) w[j]=C[n-1][j];
    if(dfs(0,0)){
        for(int i=0;i<n;i++) printf("%d%c", cur[i], i==n-1?'\n':' ');
    } else printf("no solution\n");
    return 0;
}
