#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readll(long long &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);long long v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v;return true;}
int main(){long long N,Q;if(!readll(N))return 0;readll(Q);long long best=LLONG_MAX;for(long long i=0;i<N;i++){long long x;readll(x);if(x>Q&&x<best)best=x;}printf("%lld\n",best);return 0;}
