#include <cstdio>
#include <string>
#include <vector>
#include <algorithm>
int main(){int n;if(scanf("%d",&n)!=1) return 0;
 std::vector<std::string> s(3);
 for(int i=0;i<3;i++){char buf[400005];scanf("%s",buf);s[i]=buf;}
 std::vector<std::vector<int>> pos(3);
 for(int k=0;k<3;k++) for(int j=0;j<2*n;j++) if(s[k][j]=='1') pos[k].push_back(j);
 long long K=0;std::string x(2*n,'0');
 for(size_t i=0;i<pos[0].size();i++){
  int v[3]={pos[0][i],pos[1][i],pos[2][i]};
  std::sort(v,v+3);
  int med=v[1];
  x[med]='1';
  K+=(long long)abs(pos[0][i]-med)+abs(pos[1][i]-med)+abs(pos[2][i]-med);
 }
 printf("%lld\n%s\n",K,x.c_str());}
