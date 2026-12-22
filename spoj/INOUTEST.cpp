#include <bits/stdc++.h>
using namespace std;
static char inbuf[1<<20]; static size_t ipos=0, ilen=0;
static inline int gc(){if(ipos>=ilen){ilen=fread(inbuf,1,sizeof(inbuf),stdin);ipos=0;if(ilen==0)return -1;}return inbuf[ipos++];}
static bool readll(long long &x){int c;do{c=gc();if(c==-1)return false;}while(c<=32);bool neg=false;if(c=='-'){neg=true;c=gc();}x=0;while(c>='0'&&c<='9'){x=x*10+(c-'0');c=gc();}if(neg)x=-x;return true;}
int main(){long long N;if(!readll(N))return 0;string out;out.reserve(1<<20);char num[32];for(long long i=0;i<N;i++){long long a,b;readll(a);readll(b);long long p=a*b;int len=sprintf(num,"%lld\n",p);out.append(num,len);if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
