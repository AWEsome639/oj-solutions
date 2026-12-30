#include <cstdio>
#include <vector>
#include <utility>
int main(){
  int n; scanf("%d",&n);
  std::vector<std::pair<int,int> > st;
  long long sz=0;
  for(int i=0;i<n;i++){
    int a; scanf("%d",&a); sz++;
    if(!st.empty() && st.back().first==a) st.back().second++;
    else st.push_back(std::make_pair(a,1));
    if(st.back().second==a){ sz-=a; st.pop_back(); }
    printf("%lld\n",sz);
  }
}
