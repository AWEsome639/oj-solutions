#include <cstdio>
int mdays[13]={0,31,28,31,30,31,30,31,31,30,31,30,31};
int isleap(int y){return (y%4==0&&y%100!=0)||y%400==0;}
int dim(int y,int m){if(m==2&&isleap(y))return 29;return mdays[m];}
int main(){
  int Y,M,D; if(scanf("%d/%d/%d",&Y,&M,&D)!=3) return 0;
  while(1){
    if(Y%M==0 && (Y/M)%D==0){ printf("%04d/%02d/%02d\n",Y,M,D); return 0; }
    D++;
    if(D>dim(Y,M)){ D=1; M++; if(M>12){ M=1; Y++; } }
  }
}
