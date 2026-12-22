#include <bits/stdc++.h>
using namespace std;
int main(){const int LIM=100000;static int spf[LIM+1];for(int i=0;i<=LIM;i++)spf[i]=i;for(int i=2;i*i<=LIM;i++)if(spf[i]==i)for(int j=i*i;j<=LIM;j+=i)if(spf[j]==j)spf[j]=i;string out;out.reserve(1<<20);char buf[16];int n;while(scanf("%d",&n)==1){out+='1';while(n>1){int p=spf[n];out+=" x ";int l=sprintf(buf,"%d",p);out.append(buf,l);n/=p;}out+='\n';if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
