#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<pair<string,string> > v(n);
for(int i=0;i<n;i++){char buf[64];scanf("%s",buf);string s=buf;string t(s.rbegin(),s.rend());v[i]=make_pair(t,s);}
sort(v.begin(),v.end());
for(int i=0;i<n;i++)printf("%s\n",v[i].second.c_str());return 0;}
