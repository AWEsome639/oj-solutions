#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
 int Q; if(!(cin>>Q)) return 0;
 unordered_set<long long> st; st.reserve(1<<20);
 string out; out.reserve(4*Q);
 for(int i=0;i<Q;i++){ int t; long long x; cin>>t>>x;
   if(t==1) st.insert(x);
   else out += (st.count(x)? "Yes\n":"No\n"); }
 cout<<out; return 0;}
