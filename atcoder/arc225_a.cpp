#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(!(cin>>n))return 0;int m[5]={0,2,4,1,3};
 for(int i=0;i<n;i++){for(int j=0;j<n;j++){int x;cin>>x;if(j)cout<<' ';cout<<m[x];}cout<<'\n';}
 return 0;}
