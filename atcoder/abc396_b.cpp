#include <bits/stdc++.h>
using namespace std;
int main(){int q;cin>>q;vector<int> st(100,0);while(q--){int c;cin>>c;if(c==1){int x;cin>>x;st.push_back(x);}else{cout<<st.back()<<"\n";st.pop_back();}}return 0;}
