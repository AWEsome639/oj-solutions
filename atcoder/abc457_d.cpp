#include <bits/stdc++.h>
using namespace std;
typedef long long ll; typedef __int128 i128;
int main(){int N;ll K;if(scanf("%d %lld",&N,&K)!=2)return 0;vector<ll>A(N+1);for(int i=1;i<=N;i++)scanf("%lld",&A[i]);
 i128 lo=0,hi=(i128)K*N+ (i128)2000000000000000000LL;
 auto ok=[&](i128 X)->bool{ i128 s=0; for(int i=1;i<=N;i++){ if((i128)A[i]<X){ i128 d=X-(i128)A[i]; i128 t=(d+i-1)/i; s+=t; if(s>(i128)K)return false; } } return true; };
 while(lo+1<hi){ i128 mid=(lo+hi)/2; if(ok(mid))lo=mid; else hi=mid; }
 string out; i128 x=lo; if(x==0)out="0"; else {while(x>0){out+=char('0'+(int)(x%10));x/=10;} reverse(out.begin(),out.end());}
 puts(out.c_str());return 0;}
