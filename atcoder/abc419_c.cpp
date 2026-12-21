#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);long long minR=LLONG_MAX,maxR=LLONG_MIN,minC=LLONG_MAX,maxC=LLONG_MIN;for(int i=0;i<N;i++){long long r,c;scanf("%lld %lld",&r,&c);if(r<minR)minR=r;if(r>maxR)maxR=r;if(c<minC)minC=c;if(c>maxC)maxC=c;}long long d=max(maxR-minR,maxC-minC);printf("%lld\n",(d+1)/2);return 0;}
