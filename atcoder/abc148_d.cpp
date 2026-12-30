#include <cstdio>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    int cur=1,cnt=0;
    for(int i=0;i<n;i++){ int a; if(scanf("%d",&a)!=1) return 0; if(a==cur) cur++; else cnt++; }
    if(cur==1) printf("-1\n"); else printf("%d\n",cnt);
    return 0;
}
