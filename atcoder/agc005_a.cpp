#include <cstdio>
#include <string>
int main(){static char s[200005];if(scanf("%200000s",s)!=1)return 0;
std::string st;st.reserve(200005);
for(int i=0;s[i];i++){if(s[i]=='T'&&!st.empty()&&st.back()=='S')st.pop_back();else st.push_back(s[i]);}
printf("%d\n",(int)st.size());return 0;}
