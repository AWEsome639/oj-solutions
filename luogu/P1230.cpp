#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int m,n;
    if(scanf("%d",&m)!=1)return 0;
    if(scanf("%d",&n)!=1)return 0;
    vector<int> t(n), w(n);
    for(int i=0;i<n;i++){ if(scanf("%d",&t[i])!=1) return 0; }
    for(int i=0;i<n;i++){ if(scanf("%d",&w[i])!=1) return 0; }
    // 按罚款从大到小排序，尽量安排在最晚的可用档期（并查集/数组标记）
    vector<int> idx(n);
    for(int i=0;i<n;i++) idx[i]=i;
    sort(idx.begin(), idx.end(), [&](int a,int b){ return w[a]>w[b]; });
    // 每个时限 t 有多少个空位
    vector<char> used(1005,0);   // 用 used[d] 表示第 d 个时间单位是否被占
    int fine=0;
    for(int k=0;k<n;k++){
        int i=idx[k];
        int d=t[i];
        bool placed=false;
        for(int x=d;x>=1;x--){
            if(!used[x]){ used[x]=1; placed=true; break; }
        }
        if(!placed) fine+=w[i];
    }
    printf("%d\n", m-fine);
    return 0;
}
