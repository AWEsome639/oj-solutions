#include <bits/stdc++.h>
using namespace std;
int main(){int N,Pv,Bv,K;if(scanf("%d %d %d %d",&N,&Pv,&Bv,&K)!=4)return 0;long long t=0;for(int i=0;i<N;i++){int c;scanf("%d",&c);long long per=Pv;if(c>=K)per+=Bv;t+=per*c;}printf("%lld\n",t);return 0;}