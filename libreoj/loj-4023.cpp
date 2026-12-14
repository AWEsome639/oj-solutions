#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N,K,Q; cin>>N>>K>>Q;
    vector<int> A(N+1);
    for(int i=1;i<=N;i++) cin>>A[i];
    vector<vector<int>> rel(K+1, vector<int>(K+1,0));
    vector<int> maxEnd(N+1,N);
    for(int x=1;x<=N;x++){
        int ok=N;
        for(int i=x;i<N;i++){
            int p=A[i], q=A[i+1];
            if(p==q){ ok=i; break; }
            bool pGreater = ((i-x)%2==0);
            if(pGreater){
                if(rel[q][p]==x){ ok=i; break; }
                rel[p][q]=x;
            } else {
                if(rel[p][q]==x){ ok=i; break; }
                rel[q][p]=x;
            }
        }
        maxEnd[x]=ok;
    }
    string out;
    while(Q--){
        int x,y; cin>>x>>y;
        out += (y<=maxEnd[x]) ? "YES\n" : "NO\n";
    }
    cout<<out;
    return 0;
}
// Time: O(N^2 + Q), Memory: O(K^2)
