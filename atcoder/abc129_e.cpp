#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
int main(){string L;cin>>L;
 long long less=0,tight=1;
 for(char c:L){
  long long nl=(less*3)%MOD;
  if(c=='1')nl=(nl+tight)%MOD;
  long long nt=(c=='1'?tight*2:tight)%MOD;
  less=nl;tight=nt;
 }
 printf("%lld\n",(less+tight)%MOD);
 return 0;}
