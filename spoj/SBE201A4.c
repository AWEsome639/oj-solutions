#include <stdio.h>
#include <limits.h>
static char ibuf[1<<20];static int ip=0,il=0;
static int gc(){if(ip>=il){il=(int)fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static int readint(long long *out){int c;do{c=gc();if(c==-1)return 0;}while(c<=32);int sign=1;if(c=='-'){sign=-1;c=gc();}long long v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}*out=v*sign;return 1;}
int main(){long long n;while(readint(&n)){if(n==0)break;long long mn=LLONG_MAX;long long i;for(i=0;i<n;i++){long long x;readint(&x);if(x<mn)mn=x;}printf("%lld\n",mn);}return 0;}
