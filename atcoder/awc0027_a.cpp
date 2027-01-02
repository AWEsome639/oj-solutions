#include <bits/stdc++.h>
using namespace std;
int main(){int N,Sv,Tv;if(scanf("%d %d %d",&N,&Sv,&Tv)!=3)return 0;long long c=0;for(int i=0;i<N;i++){int a;scanf("%d",&a);if(abs(a-Sv)<=Tv)c++;}printf("%lld\n",c);return 0;}