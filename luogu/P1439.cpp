#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<int> p1(n), pos(n+1,0);
    for(int i=0;i<n;i++){ if(scanf("%d",&p1[i])!=1) return 0; }
    for(int i=0;i<n;i++){ int v; if(scanf("%d",&v)!=1) return 0; pos[v]=i; }
    // 把 P1 的值换成它在 P2 中的位置，求 LIS
    vector<int> tails;
    for(int i=0;i<n;i++){
        int x=pos[p1[i]];
        auto it=lower_bound(tails.begin(), tails.end(), x);
        if(it==tails.end()) tails.push_back(x);
        else *it=x;
    }
    printf("%d\n", (int)tails.size());
    return 0;
}
