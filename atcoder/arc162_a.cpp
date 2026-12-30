#include <cstdio>
int p[1005];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        for(int i=0;i<n;i++) scanf("%d",&p[i]);
        int mn=n+1, ans=0;
        for(int i=n-1;i>=0;i--){ if(p[i]<mn){ ans++; mn=p[i]; } }
        printf("%d\n",ans);
    }
    return 0;
}
