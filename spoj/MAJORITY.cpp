#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readint(long long &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);int sign=1;if(c=='-'){sign=-1;c=gc();}long long v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v*sign;return true;}
int main(){long long N;if(!readint(N))return 0;long long cand=0;int cnt=0;for(long long i=0;i<N;i++){long long x;readint(x);if(cnt==0){cand=x;cnt=1;}else if(x==cand)cnt++;else cnt--;}printf("%lld\n",cand);return 0;}
