#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;string S,T;if(!(cin>>N>>M>>S>>T))return 0;bool inS[26]={false},inT[26]={false};for(char c:S)inS[c-'a']=true;for(char c:T)inT[c-'a']=true;int Q;cin>>Q;while(Q--){string w;cin>>w;bool okS=true,okT=true;for(char c:w){if(!inS[c-'a'])okS=false;if(!inT[c-'a'])okT=false;}if(okS&&okT)puts("Unknown");else if(okS)puts("Takahashi");else puts("Aoki");}return 0;}
