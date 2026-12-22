#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64;
typedef __uint128_t u128;
static u64 rd(){static char buf[1<<20];static size_t p=0,l=0;int c;do{if(p>=l){l=fread(buf,1,sizeof(buf),stdin);p=0;if(l==0)return 0;}c=buf[p++];}while(c<=32);u64 x=0;while(c>32){x=x*10+(c-'0');if(p>=l){l=fread(buf,1,sizeof(buf),stdin);p=0;if(l==0)break;}c=buf[p++];}return x;}
int main(){u64 N=rd(),a=rd(),b=rd(),c=rd();string out;out.reserve((size_t)N*3+16);char num[8];for(u64 i=1;i<=N;i++){u128 v=((u128)a*i+b)%c;int cnt=__builtin_popcountll((u64)v);int len=0;if(cnt==0)num[len++]='0';while(cnt>0){num[len++]='0'+cnt%10;cnt/=10;}for(int t=len-1;t>=0;t--)out+=num[t];out+='\n';}fwrite(out.data(),1,out.size(),stdout);return 0;}
