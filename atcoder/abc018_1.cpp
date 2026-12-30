#include <cstdio>
int main(){
    int a[3];
    for(int i=0;i<3;i++) if(scanf("%d",&a[i])!=1) return 0;
    for(int i=0;i<3;i++){ int r=1; for(int j=0;j<3;j++) if(a[j]>a[i]) r++; printf("%d\n",r); }
    return 0;
}
