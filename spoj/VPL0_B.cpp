#include <cstdio>
#include <map>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  for(int tc=1;tc<=T;tc++){
    int N,U; scanf("%d %d",&N,&U);
    map<int,vector<int> > m;
    for(int i=0;i<N;i++){ int s; scanf("%d",&s); m[s/U].push_back(s%U); }
    int wmax=0;
    for(map<int,vector<int> >::iterator it=m.begin(); it!=m.end(); ++it){
      sort(it->second.begin(), it->second.end());
      char buf[32]; sprintf(buf,"%d",it->first);
      int len=(int)string(buf).size();
      if(len>wmax) wmax=len;
    }
    printf("Scenario #%d:\n", tc);
    for(map<int,vector<int> >::iterator it=m.begin(); it!=m.end(); ++it){
      printf("%*d |", wmax, it->first);
      for(size_t i=0;i<it->second.size();i++) printf(" %d", it->second[i]);
      printf("\n");
    }
    printf("\n");
  }
  return 0;
}
