#include <cstdio>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
int main(){
    int n,r,s;
    if(scanf("%d %d %d",&n,&r,&s)!=3)return 0;
    char buf[10000];
    for(int t=0;t<n;t++){
        vector<string> g(r);
        for(int i=0;i<r;i++){ if(scanf("%s",buf)!=1) return 0; g[i]=buf; }
        // 每列自底向上第 j 行是 # ⇒ 价值 = r - i（i 为 0-based 行号）
        int mn=1000000, mx=-1;
        for(int j=0;j<s;j++){
            for(int i=0;i<r;i++){
                if(g[i][j]=='#'){
                    int v=r-i;             // 自底向上第 v 行
                    mn=min(mn,v); mx=max(mx,v);
                    break;
                }
            }
        }
        printf("%d\n", mx-mn);
    }
    return 0;
}
