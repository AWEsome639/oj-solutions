#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<vector<int> > g(N+1);
    for(int i=0;i<N-1;i++){ int a,b; scanf("%d %d",&a,&b); g[a].push_back(b); g[b].push_back(a); }
    vector<char> used(N+1,0);
    priority_queue<int, vector<int>, greater<int> > pq;
    pq.push(1); used[1]=1;
    vector<int> out;
    while(!pq.empty()){
        int u=pq.top(); pq.pop();
        out.push_back(u);
        for(int v: g[u]) if(!used[v]){ used[v]=1; pq.push(v); }
    }
    for(size_t i=0;i<out.size();i++) printf("%d%c", out[i], i+1<out.size()? ' ':'\n');
    return 0;
}
