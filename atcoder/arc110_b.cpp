#include <cstdio>
#include <string>
#include <iostream>
using namespace std;
int main(){int n;string t;if(scanf("%d",&n)!=1)return 0;if(!(cin>>t))return 0;string pat="110";long long L=3LL*10000000000LL;long long ans=0;for(int o=0;o<3;o++){bool ok=true;for(int i=0;i<n&&ok;i++)if(t[i]!=pat[(o+i)%3])ok=false;if(!ok)continue;long long last=L-n;if(last<o)continue;ans+=(last-o)/3+1;}printf("%lld\n",ans);return 0;}
