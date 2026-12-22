#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readint(long long &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);int sign=1;if(c=='-'){sign=-1;c=gc();}long long v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v*sign;return true;}
int main(){long long n;string out;out.reserve(1<<20);char buf[24];while(readint(n)){if(n==0)break;long long mx=LLONG_MIN;for(long long i=0;i<n;i++){long long x;readint(x);if(x>mx)mx=x;}int l=sprintf(buf,"%lld\n",mx);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
