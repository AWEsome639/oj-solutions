#include <bits/stdc++.h>
using namespace std;
int main(){int N;scanf("%d",&N);bool odd=false;
for(int i=0;i<N;i++){long long a;scanf("%lld",&a);if(a&1)odd=true;}
printf(odd?"first\n":"second\n");return 0;}
