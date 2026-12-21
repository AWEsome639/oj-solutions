#include <bits/stdc++.h>
using namespace std;
int main(){int q;cin>>q;queue<int> qu;while(q--){int t;cin>>t;if(t==1){int x;cin>>x;qu.push(x);}else{cout<<qu.front()<<"\n";qu.pop();}}return 0;}
