#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<pair<int,int>> es;
    int msum = (N%2==0) ? N+1 : N;
    for(int i=1;i<=N;i++) for(int j=i+1;j<=N;j++){
        if(i+j==msum) continue;
        es.push_back({i,j});
    }
    printf("%d\n",(int)es.size());
    for(auto&e:es) printf("%d %d\n",e.first,e.second);
    return 0;
}
