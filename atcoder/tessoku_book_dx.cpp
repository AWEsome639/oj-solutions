#include <bits/stdc++.h>
using namespace std;
int main(){string S;if(!(cin>>S))return 0;vector<int>st;
for(int i=0;i<(int)S.size();i++){if(S[i]=='(')st.push_back(i);else{int l=st.back();st.pop_back();printf("%d %d\n",l+1,i+1);}}
return 0;}
