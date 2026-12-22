#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(!(cin>>N))return 0;vector<string>S(N);int m=0;for(int i=0;i<N;i++){cin>>S[i];if((int)S[i].size()>m)m=S[i].size();}
 for(int i=0;i<N;i++){int k=(m-(int)S[i].size())/2;cout<<string(k,'.')<<S[i]<<string(k,'.')<<"\n";}return 0;}
