#include <cstdio>
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        double p=1.0;
        for(int k=2;k<=n;k++) p *= (double)(2*k-3)/(double)(2*k-2);
        printf("%.9f\n",p);
    }
    return 0;
}
