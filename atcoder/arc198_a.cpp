#include <cstdio>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    if(n==1){ printf("1\n1\n"); return 0; }
    int k=n/2;
    printf("%d\n",k);
    for(int i=1;i<=k;i++){ printf("%d%s",2*i,(i==k)?"\n":" "); }
    if(k==0) printf("\n");
    return 0;
}
