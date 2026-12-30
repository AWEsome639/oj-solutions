#include <cstdio>
#include <queue>
#include <vector>
#include <functional>
int main(){
    int n; if(scanf("%d",&n)!=1) return 0;
    std::priority_queue<int,std::vector<int>,std::greater<int>> pq;
    for(int i=0;i<n;i++){
        int x; if(scanf("%d",&x)!=1) return 0;
        pq.push(x);
        if((int)pq.size()>3) pq.pop();
        if(i>=2) printf("%d\n",pq.top());
    }
    return 0;
}
