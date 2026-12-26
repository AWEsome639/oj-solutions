#include <bits/stdc++.h>
using namespace std;
static int f[100005];
int main(){
    int C;
    if(scanf("%d",&C)!=1) return 0;
    const int MOD=5000011;
    vector<pair<int,int>> qs(C);
    for(int i=0;i<C;i++) scanf("%d %d",&qs[i].first,&qs[i].second);
    for(auto q: qs){
        int N=q.first, K=q.second;
        f[0]=1;
        for(int n=1;n<=N;n++){
            int add = (n-K-1>=0) ? f[n-K-1] : 1;
            f[n]=(f[n-1]+add)%MOD;
        }
        printf("%d\n", f[N]);
    }
    return 0;
}
