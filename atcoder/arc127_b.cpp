#include <cstdio>
int main(){int N,L;if(scanf("%d %d",&N,&L)!=2)return 0;
  char mx[20];
  for(int i=0;i<N;i++){
    int d[20]; int x=i;
    for(int k=0;k<L-1;k++){d[k]=x%3;x/=3;}
    // mx[0]='2', mx[1+k]=digit of i in base3 (k = L-1-1-t? ) build from most significant
    mx[0]='2';
    for(int k=0;k<L-1;k++){ d[k]=0; }
    x=i;
    for(int k=L-2;k>=0;k--){d[k]=x%3;x/=3;}
    for(int k=1;k<L;k++) mx[k]=(char)('0'+d[k-1]);
    for(int c=0;c<3;c++){
      for(int k=0;k<L;k++){ int val=(mx[k]-'0')-c; if(val<0)val+=3; putchar('0'+val); }
      putchar('\n');
    }
  }
  return 0;
}
