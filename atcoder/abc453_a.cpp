#include <bits/stdc++.h>
using namespace std;
int main(){int N;string S;if(!(cin>>N))return 0;cin>>S;size_t i=0;while(i<S.size()&&S[i]=='o')i++;cout<<S.substr(i)<<"\n";return 0;}
