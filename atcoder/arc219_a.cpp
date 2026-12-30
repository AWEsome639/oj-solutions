#include <cstdio>
#include <string>
#include <vector>
#include <unordered_set>
typedef unsigned long long ull;
static ull sm(ull x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2) return 0;
 std::vector<std::string> s(n);
 for(int i=0;i<n;i++){std::vector<char> buf(m+4,0);scanf("%s",buf.data());s[i]=std::string(buf.data());}
 std::unordered_set<std::string> bad;bad.reserve(n*2+10);
 for(int i=0;i<n;i++){std::string c=s[i];for(int j=0;j<m;j++) c[j]=(c[j]=='0'?'1':'0');bad.insert(c);}
 ull seed=88172645463325252ULL;
 for(int att=0;att<600;att++){
  seed=sm(seed);
  std::string t(m,'0');
  for(int j=0;j<m;j++) t[j]=(char)('0'+(int)(sm(seed*131+(ull)j)&1ULL));
  if(!bad.count(t)){printf("Yes\n%s\n",t.c_str());return 0;}
 }
 if(m<=20){
  for(ull x=0;x<(1ULL<<m);x++){
   std::string t(m,'0');
   for(int j=0;j<m;j++) t[j]=(char)('0'+((x>>j)&1ULL));
   if(!bad.count(t)){printf("Yes\n%s\n",t.c_str());return 0;}
  }
 }
 printf("No\n");}
