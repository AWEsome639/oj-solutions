#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*8);char buf[16];while(T--){int n;scanf("%d",&n);set<string> s;char name[64];for(int i=0;i<n;i++){scanf("%s",name);s.insert(name);}int l=sprintf(buf,"%d\n",(int)s.size());out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
