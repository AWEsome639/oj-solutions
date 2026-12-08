#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n,m,k;
    if(scanf("%d %d %d",&n,&m,&k)!=3)return 0;
    vector<int> A(n+2), B(m+2);
    for(int i=1;i<=n;i++){ if(scanf("%d",&A[i])!=1) return 0; }
    for(int i=1;i<=m;i++){ if(scanf("%d",&B[i])!=1) return 0; }
    // 每个值在 B 中出现的位置
    vector<vector<int>> pos(k+1);
    for(int i=1;i<=m;i++) pos[B[i]].push_back(i);
    // L[i]：A[1..i] 能匹配 B 的最长前缀长度
    vector<int> L(n+2,0);
    int p=1;
    for(int i=1;i<=n;i++){
        if(p<=m && A[i]==B[p]) p++;
        L[i]=p-1;
    }
    // R[i]：A[i..n] 能匹配 B 的最长后缀长度
    vector<int> R(n+2,0);
    int q=m;
    for(int i=n;i>=1;i--){
        if(q>=1 && A[i]==B[q]) q--;
        R[i]=m-q;
    }
    // 逐位判断
    vector<char> out(n+2,0);
    for(int i=1;i<=n;i++){
        int hi=L[i-1]+1;            // p 的上限
        int lo=m-R[i+1];            // p 的下限
        if(lo<1) lo=1;
        if(hi>m) hi=m;
        if(lo>hi) continue;
        int v=A[i];
        if(v<1||v>k) continue;
        auto it=lower_bound(pos[v].begin(), pos[v].end(), lo);
        if(it!=pos[v].end() && *it<=hi) out[i]=1;
    }
    for(int i=1;i<=n;i++) printf("%d%c", (int)out[i], i==n?'\n':' ');
    return 0;
}
