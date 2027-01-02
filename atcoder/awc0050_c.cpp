#include <bits/stdc++.h>
using namespace std;

int main(){ios::sync_with_stdio(false);cin.tie(nullptr);
int N;cin>>N;vector<long long>st;long long cur=0;
unordered_map<long long,int>last;
int idx=0;
for(int i=0;i<N;i++){string op;cin>>op;
 if(op=="PUT"){long long c;cin>>c;cur^=c;st.push_back(cur);}
 else if(op=="REMOVE"){st.pop_back();cur=st.empty()?0:st.back();}
 else{idx++;auto it=last.find(cur);cout<<(it==last.end()?-1:it->second)<<"\n";last[cur]=idx;}}
return 0;}
