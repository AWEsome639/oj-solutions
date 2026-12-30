#include <cstdio>
int main(){
    int L,H,n; if(scanf("%d %d",&L,&H)!=2) return 0;
    if(scanf("%d",&n)!=1) return 0;
    for(int i=0;i<n;i++){
        int a; if(scanf("%d",&a)!=1) return 0;
        if(a>H) printf("-1\n");
        else if(a<L) printf("%d\n",L-a);
        else printf("0\n");
    }
    return 0;
}
