#include <cstdio>
#include <map>
int main(){int n;char s[5005];if(scanf("%d %s",&n,s)!=2)return 0;
std::map<std::pair<int,int>,int> mp; mp[{0,0}]=1;
int a=0,c=0;long long ans=0;
for(int i=0;i<n;i++){char ch=s[i];
 if(ch=='A')a++; else if(ch=='T')a--; else if(ch=='C')c++; else c--;
 ans+=mp[{a,c}]; mp[{a,c}]++; }
printf("%lld\n",ans);return 0;}
