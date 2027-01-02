#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;cin>>N>>K;
 for(int i=0;i<N;i++){int m;cin>>m;int c=0;for(int j=0;j<m;j++){int s;cin>>s;if(s>=K)c++;}cout<<c<<"\n";}
 return 0;}
