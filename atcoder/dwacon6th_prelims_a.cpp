#include <cstdio>
#include <string>
#include <iostream>
int main(){int n;scanf("%d",&n);std::string s[64];int t[64];std::string x;
for(int i=0;i<n;i++){std::cin>>s[i]>>t[i];}
std::cin>>x;int pos=0;for(int i=0;i<n;i++)if(s[i]==x){pos=i;break;}
long long sum=0;for(int i=pos+1;i<n;i++)sum+=t[i];printf("%lld\n",sum);}
