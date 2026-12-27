#include <bits/stdc++.h>
using namespace std;
struct Node{int head; int cnt;};
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,Q;
    if(!(cin>>N>>Q)) return 0;
    vector<Node> nodes;
    nodes.reserve(1000001);
    nodes.push_back({-1,0});
    vector<int> eto, enext;
    vector<unsigned char> ech;
    eto.reserve(1000000); enext.reserve(1000000); ech.reserve(1000000);
    auto findChild=[&](int u, unsigned char c)->int{
        for(int e=nodes[u].head; e!=-1; e=enext[e]){
            if(ech[e]==c) return eto[e];
        }
        return -1;
    };
    auto addChild=[&](int u, unsigned char c)->int{
        int v=(int)nodes.size();
        nodes.push_back({-1,0});
        ech.push_back(c);
        eto.push_back(v);
        enext.push_back(nodes[u].head);
        nodes[u].head=(int)eto.size()-1;
        return v;
    };
    string s;
    for(int i=0;i<N;i++){
        cin>>s;
        int u=0; nodes[u].cnt++;
        for(unsigned char c: s){
            int v=findChild(u,c);
            if(v==-1) v=addChild(u,c);
            u=v; nodes[u].cnt++;
        }
    }
    string out;
    out.reserve((size_t)Q*8);
    for(int i=0;i<Q;i++){
        cin>>s;
        int u=0; bool ok=true;
        for(unsigned char c: s){
            int v=findChild(u,c);
            if(v==-1){ ok=false; break; }
            u=v;
        }
        int ans=ok?nodes[u].cnt:0;
        out += to_string(ans);
        out += '\n';
    }
    fputs(out.c_str(), stdout);
    return 0;
}
