#include <bits/stdc++.h>
int main(){int K=5;std::vector<std::pair<int,int>> e;
for(int i=0;i<K;i++)for(int j=0;j<K;j++){int id=i*K+j;
  e.push_back({id,i*K+(j+1)%K});
  e.push_back({id,((i+1)%K)*K+j});}
printf("%d %d\n",K*K,(int)e.size());
for(auto&p:e)printf("%d %d\n",p.first+1,p.second+1);
return 0;}
