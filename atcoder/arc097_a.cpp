#include <cstdio>
#include <string>
#include <set>
#include <vector>
int main(){char buf[5005];int K;if(scanf("%s",buf)!=1)return 0;scanf("%d",&K);std::string s(buf);std::set<std::string> st;
for(int L=1;L<=5;L++)for(int i=0;i+L<=(int)s.size();i++)st.insert(s.substr(i,L));
std::vector<std::string> v(st.begin(),st.end());printf("%s\n",v[K-1].c_str());return 0;}