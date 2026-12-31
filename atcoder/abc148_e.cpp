#include <bits/stdc++.h>
using namespace std;
int main(){long long n;scanf("%lld",&n);if(n%2){printf("0\n");return 0;}long long m=n/2,ans=0;while(m>0){m/=5;ans+=m;}printf("%lld\n",ans);}
