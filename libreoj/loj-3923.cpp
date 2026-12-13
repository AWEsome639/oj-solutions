#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,M; cin>>N>>M;
    vector<set<int>> adj(N);
    for(int i=0;i<M;i++){
        int U,V; cin>>U>>V; U--; V--;
        if(U>V) swap(U,V);
        adj[U].insert(V);
    }
    long long total=-M;
    for(int i=0;i<N;i++){
        total+=adj[i].size();
        if(!adj[i].empty()){
            int j=*adj[i].begin();
            adj[i].erase(j);
            if(adj[i].size()>adj[j].size()) swap(adj[i],adj[j]);
            for(int x:adj[i]) adj[j].insert(x);
        }
    }
    cout<<total<<"\n";
    return 0;
}
// Time: O(M log^2 N), Memory: O(M)
