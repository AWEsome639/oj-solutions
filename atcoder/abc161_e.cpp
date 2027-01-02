#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,K,C; string S;
    if(!(cin>>N>>K>>C)) return 0;
    cin>>S;
    vector<int> L,R;
    int last=-1000000000;
    for(int i=0;i<N && (int)L.size()<K;i++){
        if(S[i]=='o' && i-last>C){ L.push_back(i); last=i; }
    }
    int nxt=2000000000;
    for(int i=N-1;i>=0 && (int)R.size()<K;i--){
        if(S[i]=='o' && nxt-i>C){ R.push_back(i); nxt=i; }
    }
    // R[0] is the latest chosen day
    for(int t=0;t<K;t++){
        if(L[t]==R[K-1-t]) cout<<L[t]+1<<"\n";
    }
    return 0;
}
