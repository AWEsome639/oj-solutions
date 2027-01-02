#include <bits/stdc++.h>
using namespace std;
int main(){long long K;scanf("%lld",&K);
 long long ans=0;
 for(long long a=1;a*a*a<=K;a++){
   if(K%a)continue;
   long long K2=K/a;
   for(long long b=a;b*b<=K2;b++){
     if(K2%b)continue;
     long long c=K2/b;
     if(c>=b)ans++;
   }
 }
 printf("%lld\n",ans);return 0;}
