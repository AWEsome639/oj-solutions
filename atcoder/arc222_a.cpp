#include <cstdio>
#include <vector>
#include <set>
#include <queue>
#include <algorithm>
int main(){int T;if(scanf("%d",&T)!=1)return 0;
while(T--){int n,m;scanf("%d %d",&n,&m);
 std::vector<std::vector<std::pair<int,int>>> starts(n+2);
 for(int j=0;j<m;j++){int l,r;scanf("%d %d",&l,&r);starts[l].push_back({l,r});}
 std::priority_queue<std::pair<int,int>,std::vector<std::pair<int,int>>,std::greater<std::pair<int,int>>> heap;
 std::vector<int> lo(n+2);
 for(int i=1;i<=n;i++){
   for(auto &pr: starts[i]) heap.push(pr);
   while(!heap.empty() && heap.top().second < i) heap.pop();
   lo[i] = heap.empty() ? i : heap.top().first;
 }
 std::vector<int> A(n+2,0);
 std::set<int> freev; for(int v=1;v<=n+2;v++) freev.insert(v);
 int l=1;
 for(int i=1;i<=n;i++){
   while(l<lo[i]){ if(A[l]>0) freev.insert(A[l]); l++; }
   int w=*freev.begin(); A[i]=w; freev.erase(w);
 }
 for(int i=1;i<=n;i++) printf("%d%c",A[i], i==n?'\n':' ');
}
return 0;}
