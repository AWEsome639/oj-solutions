#include <cstdio>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    double best=-1;
    for(int i=0;i<n;i++){
        double a,b,c,d,e; if(scanf("%lf %lf %lf %lf %lf",&a,&b,&c,&d,&e)!=5) return 0;
        double v=a+b+c+d+e*110.0/900.0;
        if(v>best) best=v;
    }
    printf("%.10f\n",best);
    return 0;
}
