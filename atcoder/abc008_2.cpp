#include <cstdio>
#include <map>
#include <string>
int main(){
  int n; scanf("%d",&n);
  std::map<std::string,int> f;
  for(int i=0;i<n;i++){ char s[128]; scanf("%s",s); f[std::string(s)]++; }
  std::string best; int bc=-1;
  for(std::map<std::string,int>::iterator it=f.begin();it!=f.end();++it)
    if(it->second>bc){ bc=it->second; best=it->first; }
  printf("%s\n",best.c_str());
}
