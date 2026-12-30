#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
long long gcd(long long a,long long b){while(b){long long t=a%b;a=b;b=t;}return a;}
int main(){long long n,m;if(scanf("%lld %lld",&n,&m)!=2)return 0;string s,t;if(!(cin>>s))return 0;if(!(cin>>t))return 0;long long g=gcd(n,m);long long L=n/g*m;long long dn=L/n,dm=L/m;bool ok=true;for(long long i=0;i<n&&ok;i++){long long p=i*dn;if(p%dm==0){long long j=p/dm;if(s[i]!=t[j])ok=false;}}if(!ok)printf("-1\n");else printf("%lld\n",L);return 0;}
