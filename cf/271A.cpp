#include <bits/stdc++.h>
using namespace std;
int main(){int y;cin>>y;for(int x=y+1;;x++){string s=to_string(x);set<char> st(s.begin(),s.end());if(st.size()==s.size()){cout<<x<<"\n";return 0;}}}
