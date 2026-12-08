#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> a(n+1), b(n+1), pos(n+1,0);
    for(int i=1;i<=n;i++){ if(scanf("%d",&a[i])!=1) return 0; pos[a[i]]=i; }
    for(int i=1;i<=n;i++){ if(scanf("%d",&b[i])!=1) return 0; }
    // 按到达时刻排序，取离开时刻序列，求 LIS（严格递增）
    vector<int> tails;
    for(int t=1;t<=n;t++){
        int train=pos[t];
        int v=b[train];
        auto it=lower_bound(tails.begin(), tails.end(), v);
        if(it==tails.end()) tails.push_back(v);
        else *it=v;
    }
    printf("%d\n", (int)tails.size());
    return 0;
}
