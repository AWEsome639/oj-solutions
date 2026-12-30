#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
char s[1000005];
int main(){int n;long long x;if(scanf("%d %lld",&n,&x)!=2)return 0;if(scanf("%s",s)!=1)return 0;
vector<char> st;
for(int i=0;i<n;i++){char c=s[i];if(c=='U'){if(!st.empty()&&(st.back()=='L'||st.back()=='R'))st.pop_back();else st.push_back('U');}else st.push_back(c);}
for(size_t i=0;i<st.size();i++){if(st[i]=='U')x/=2;else if(st[i]=='L')x=x*2;else x=x*2+1;}
printf("%lld\n",x);return 0;}
