#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    // 前缀和：0 记 -1，1 记 +1；相同前缀和的最远距离即答案
    vector<int> first(2*n+3, -2);
    int off=n+1;
    first[off]=0;      // 空前缀平衡为 0，位置 0
    int bal=0, ans=0;
    for(int i=1;i<=n;i++){
        int x; if(scanf("%d",&x)!=1) return 0;
        bal += (x==1? 1 : -1);
        int idx=bal+off;
        if(first[idx]==-2) first[idx]=i;
        else ans=max(ans, i-first[idx]);
    }
    printf("%d\n", ans);
    return 0;
}
