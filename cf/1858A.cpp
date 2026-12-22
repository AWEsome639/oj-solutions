#include <bits/stdc++.h>
using namespace std;
int main(){int t;if(scanf("%d",&t)!=1)return 0;while(t--){long long a,b,c;scanf("%lld %lld %lld",&a,&b,&c);long long f=a+(c+1)/2,s=b+c/2;puts(f>s?"First":"Second");}return 0;}
