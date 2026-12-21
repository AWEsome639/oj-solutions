#include <bits/stdc++.h>
using namespace std;
int main(){int N,L;scanf("%d %d",&N,&L);vector<long long> cnt(L,0);long long cur=0;cnt[0]=1;for(int i=1;i<N;i++){long long d;scanf("%lld",&d);cur=(cur+d)%L;cnt[cur]++;}if(L%3){printf("0\n");return 0;}int t=L/3;long long ans=0;for(int p=0;p<L;p++){ans+=cnt[p]*cnt[(p+t)%L]*cnt[(p+2*t)%L];}printf("%lld\n",ans/3);return 0;}
