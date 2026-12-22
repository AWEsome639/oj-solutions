#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef __uint128_t u128;
static const ull MOD=400000000ULL;
static ull pw(ull a,ull e){ull r=1%MOD;a%=MOD;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
static void print128(u128 x){if(x==0){putchar('0');return;}string s;while(x){s.push_back('0'+(int)(x%10));x/=10;}reverse(s.begin(),s.end());fputs(s.c_str(),stdout);}
int main(){char buf[64];unsigned long long M;while(scanf("%s %llu",buf,&M)==2){string s(buf);int n=s.size(),mid=n/2;u128 l=0,r=0;for(int i=0;i<mid;i++)l+=pw((ull)(s[i]-'0'),M);for(int i=mid;i<n;i++)r+=pw((ull)(s[i]-'0'),M);print128(l*r);putchar('\n');}return 0;}
