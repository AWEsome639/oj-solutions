#include <cstdio>
int p[200005];
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        for(int i=0;i<n;i++) scanf("%d",&p[i]);
        bool sorted=true;
        for(int i=0;i+1<n;i++) if(p[i]>p[i+1]) sorted=false;
        if(sorted){ printf("0\n"); continue; }
        // check one operation: exists k with first k-1 elements = {1..k-1}
        int mx=0, dup=0;
        static char seen[200005];
        for(int i=1;i<=n;i++) seen[i]=0;
        bool one=false;
        if(p[0]==1) one=true;  // k=1: empty prefix + P_1=1
        for(int len=1; len<=n-1; len++){
            int val=p[len-1];
            if(seen[val]) dup++;
            seen[val]=1;
            if(val>mx) mx=val;
            if(dup==0 && mx==len && p[len]==len+1) one=true;
        }
        for(int i=1;i<=n;i++) seen[i]=0;
        if(one){ printf("1\n"); continue; }
        if(p[0]==n && p[n-1]==1){ printf("3\n"); continue; }
        printf("2\n");
    }
    return 0;
}
