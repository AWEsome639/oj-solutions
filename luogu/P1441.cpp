#include <cstdio>
#include <vector>
#include <bitset>
#include <algorithm>
using namespace std;
typedef long long ll;
int n,m;
vector<int> a;
vector<int> keep;
int best=0;
void evaluate(){
    // 可达重量（不放回 0）
    static bitset<2005> dp;
    dp.reset(); dp[0]=1;
    int sum=0;
    for(int w:keep){ dp |= (dp<<w); sum+=w; }
    int cnt=0;
    for(int s=1;s<=sum;s++) if(dp[s]) cnt++;
    if(cnt>best) best=cnt;
}
void dfs(int idx,int chosen){
    if(chosen==n-m){
        evaluate();
        return;
    }
    if(idx>=n) return;
    if(n-idx < (n-m)-chosen) return;
    // 选
    keep.push_back(a[idx]);
    dfs(idx+1, chosen+1);
    keep.pop_back();
    // 不选
    dfs(idx+1, chosen);
}
int main(){
    if(scanf("%d %d",&n,&m)!=2)return 0;
    a.resize(n);
    int total=0;
    for(int i=0;i<n;i++){ if(scanf("%d",&a[i])!=1) return 0; total+=a[i]; }
    dfs(0,0);
    printf("%d\n", best);
    return 0;
}
