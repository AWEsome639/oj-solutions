#include <cstdio>
int main(){
    int n,va,vb; double L;
    if(scanf("%d %d %d %lf",&n,&va,&vb,&L)!=4) return 0;
    double d=L;
    for(int i=0;i<n;i++) d=d*vb/(double)va;
    printf("%.12f\n",d);
    return 0;
}
