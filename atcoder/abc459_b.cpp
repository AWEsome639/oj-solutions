#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;const char* d="22233344455566677778889999";string out;for(int i=0;i<N;i++){string s;cin>>s;out+=d[s[0]-'a'];}cout<<out<<"\n";return 0;}
