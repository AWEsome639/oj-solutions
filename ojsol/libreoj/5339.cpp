#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin>>n;
    vector<long long> st;
    long long ans=0;
    for(int i=0;i<n;i++){
        long long d,w; cin>>d>>w;
        while(!st.empty() && st.back()>w) st.pop_back();
        if(st.empty()||st.back()!=w){ st.push_back(w); ans++; }
    }
    cout<<ans<<'\n';
    return 0;
}
