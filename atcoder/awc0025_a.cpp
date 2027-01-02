#include <bits/stdc++.h>
using namespace std;
int main(){int N,X;if(scanf("%d %d",&N,&X)!=2)return 0;long long c=0;for(int i=0;i<N;i++){int a;scanf("%d",&a);if(a<X)c++;}printf("%lld\n",c);return 0;}