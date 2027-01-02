#include <bits/stdc++.h>
using namespace std;
int main(){int N; if(scanf("%d",&N)!=1)return 0;
 long long cur=0,mn=0;
 for(int i=0;i<N;i++){long long a,b; scanf("%lld %lld",&a,&b); cur+=a-b; mn=min(mn,cur);}
 printf("%lld\n",-mn); return 0;}
