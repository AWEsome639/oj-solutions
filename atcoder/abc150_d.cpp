#include <bits/stdc++.h>
using namespace std;
long long gcd2(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){int n;long long m;scanf("%d %lld",&n,&m);vector<long long>a(n);
 for(auto&v:a)scanf("%lld",&v);
 int v2=-1;bool ok=true;
 for(int i=0;i<n;i++){long long x=a[i]/2;int c=0;while(x%2==0){x/=2;c++;}if(v2<0)v2=c;else if(v2!=c)ok=false;}
 if(!ok){printf("0\n");return 0;}
 long long l=a[0]/2;
 for(int i=1;i<n;i++){long long b=a[i]/2;long long g=gcd2(l,b);l=l/g*b;if(l>m){printf("0\n");return 0;}}
 long long cnt=m/l;printf("%lld\n",(cnt+1)/2);return 0;}
