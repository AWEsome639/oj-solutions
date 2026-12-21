#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;scanf("%d %d",&N,&K);long long lim=1;for(int i=0;i<K;i++)lim*=10;long long cur=1;
 for(int i=0;i<N;i++){long long a;scanf("%lld",&a);__int128 p=(__int128)cur*a;if(p>=lim)cur=1;else cur=(long long)p;}
 printf("%lld\n",cur);return 0;}
