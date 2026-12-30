#include <cstdio>
#include <set>
#include <utility>
int main(){
  int N,M; scanf("%d %d",&N,&M);
  std::set<std::pair<int,int>> st;
  for(int i=0;i<M;i++){int a,b;scanf("%d %d",&a,&b); if(a>b){int t=a;a=b;b=t;} st.insert({a,b});}
  printf("%d\n",(int)st.size());
  return 0;
}
