#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){int n;scanf("%d",&n);long long tot=0;char buf[64];
for(int i=0;i<n;i++){scanf("%s",buf);string s(buf);
size_t p=s.find('.');long long v;if(p==string::npos)v=atoll(s.c_str())*10;
else{long long ip=atoll(s.substr(0,p).c_str());string fr=s.substr(p+1);if(fr.size()<1)fr="0";v=ip*10+atoll(fr.c_str());}
if(v>370)tot+=v-370;}
printf("%lld\n",tot);return 0;}
