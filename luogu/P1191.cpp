#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    vector<vector<char>> a(n, vector<char>(n));
    for(int i=0;i<n;i++){
        char buf[200];scanf("%s",buf);
        for(int j=0;j<n;j++) a[i][j]=(buf[j]=='W');
    }
    long long ans=0;
    for(int top=0;top<n;top++){
        vector<char> ok(n,1);
        for(int bot=top;bot<n;bot++){
            for(int j=0;j<n;j++) if(!a[bot][j]) ok[j]=0;
            long long run=0;
            for(int j=0;j<n;j++){
                if(ok[j]) run++;
                else {ans+=run*(run+1)/2;run=0;}
            }
            ans+=run*(run+1)/2;
        }
    }
    printf("%lld\n",ans);
    return 0;
}
