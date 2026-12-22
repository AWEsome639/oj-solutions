#include <bits/stdc++.h>
using namespace std;
int main(){long long N,S,B;int M;if(scanf("%lld %lld %lld",&N,&S,&B)!=3)return 0;if(scanf("%d",&M)!=1)return 0;long long cs=0,cb=0;for(int i=0;i<M;i++){char ch;if(scanf(" %c",&ch)!=1)break;if(ch=='S')cs++;else if(ch=='B')cb++;}long long total=N+cs*S-cb*B;if(total<0)total=0;printf("%lld\n",total);return 0;}
