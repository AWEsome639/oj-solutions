#include <cstdio>
int main(){
    int Deg, Dis;
    if(scanf("%d %d",&Deg,&Dis)!=2) return 0;
    int t = (Dis*10 + 30)/60;   /* speed in tenths, round half up */
    int w;
    if(t<=2) w=0; else if(t<=15) w=1; else if(t<=33) w=2; else if(t<=54) w=3;
    else if(t<=79) w=4; else if(t<=107) w=5; else if(t<=138) w=6; else if(t<=171) w=7;
    else if(t<=207) w=8; else if(t<=244) w=9; else if(t<=284) w=10; else if(t<=326) w=11; else w=12;
    const char* d[16]={"NNE","NE","ENE","E","ESE","SE","SSE","S","SSW","SW","WSW","W","WNW","NW","NNW","N"};
    int x = Deg*2;  /* 0.05 degree units */
    int k = -1;
    if(x>=225){ int q=(x-225)/450; if(q<15) k=q; }
    if(w==0) printf("C %d\n", w);
    else printf("%s %d\n", (k<0? "N" : d[k]), w);
    return 0;
}
