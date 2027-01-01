#include <bits/stdc++.h>
using namespace std;
int main(){ long long N,A,B; if(!(cin>>N)) return 0; cin>>A>>B;
  if(A>B) cout<<"Takahashi"<<endl;
  else if(A<B) cout<<(N<=A?"Takahashi":"Aoki")<<endl;
  else cout<<(N%(A+1)!=0?"Takahashi":"Aoki")<<endl;
  return 0; }
