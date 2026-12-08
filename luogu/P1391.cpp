#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int n;
int main(){
    if(scanf("%d",&n)!=1)return 0;
    vector<vector<int>> in(n, vector<int>(n));
    for(int i=0;i<n;i++)for(int j=0;j<n;j++){ if(scanf("%d",&in[i][j])!=1) return 0; }
    int best=1<<30;
    vector<vector<int>> a(n, vector<int>(n,0));
    for(int mask=0; mask<(1<<n); mask++){
        // 第 0 行
        for(int j=0;j<n;j++) a[0][j]=(mask>>j)&1;
        bool ok=true; int cost=0;
        for(int j=0;j<n;j++){
            if(a[0][j]<in[0][j]){ ok=false; break; }
            cost += a[0][j]-in[0][j];
        }
        if(!ok) continue;
        // 逐行推导
        for(int i=1;i<n && ok;i++){
            for(int j=0;j<n;j++){
                int s=0;
                if(i-2>=0) s+=a[i-2][j];
                if(j-1>=0) s+=a[i-1][j-1];
                if(j+1<n)  s+=a[i-1][j+1];
                a[i][j]=s&1;
                if(a[i][j]<in[i][j]){ ok=false; break; }
                cost += a[i][j]-in[i][j];
            }
        }
        if(!ok) continue;
        // 检查最后一行约束
        for(int j=0;j<n && ok;j++){
            int s=0;
            if(n-2>=0) s+=a[n-2][j];
            if(j-1>=0) s+=a[n-1][j-1];
            if(j+1<n)  s+=a[n-1][j+1];
            if(s&1) ok=false;
        }
        if(ok) best=min(best,cost);
    }
    printf("%d\n", best>=(1<<30)? -1 : best);
    return 0;
}
