#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2) return 0;
    int k; scanf("%d",&k);
    while(k--){
        int mr,mc,a1,b1,a2,b2;
        scanf("%d %d %d %d %d %d",&mr,&mc,&a1,&b1,&a2,&b2);
        bool ok=false;
        for(int r=1;r<=n;r++) for(int c=1;c<=m;c++){
            if(r!=1 && r!=n && c!=1 && c!=m) continue;
            int dm=abs(r-mr)+abs(c-mc);
            int d1=abs(r-a1)+abs(c-b1);
            int d2=abs(r-a2)+abs(c-b2);
            if(dm<d1 && dm<d2){ ok=true; }
        }
        puts(ok?"YES":"NO");
    }
    return 0;
}
