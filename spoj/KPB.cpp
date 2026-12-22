#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readint(int &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);int v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v;return true;}
int main(){int N,M;if(!readint(N))return 0;readint(M);double total=0.0;for(int r=0;r<M;r++){long long s=0;for(int i=0;i<N;i++){int x;readint(x);s+=x;}double mean=(double)s/N;total+=pow(mean/100.0,N);}printf("%.6f\n",total);return 0;}
