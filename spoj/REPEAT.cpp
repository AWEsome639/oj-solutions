#include <bits/stdc++.h>
using namespace std;
static char buf[1<<20]; static size_t bp=0,bl=0;
static inline int gc(){if(bp>=bl){bl=fread(buf,1,sizeof(buf),stdin);bp=0;if(bl==0)return -1;}return buf[bp++];}
static bool readu(unsigned long long &x){int c;do{c=gc();if(c==-1)return false;}while(c<=32);x=0;while(c>32&&c!=-1){x=x*10+(c-'0');c=gc();}return true;}
int main(){unsigned long long T;if(!readu(T))return 0;string out;out.reserve(1<<20);char num[32];while(T--){unsigned long long n;readu(n);unsigned long long x=0;for(unsigned long long i=0;i<n;i++){unsigned long long a;readu(a);x^=a;}int l=sprintf(num,"%llu\n",x);out.append(num,l);if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
