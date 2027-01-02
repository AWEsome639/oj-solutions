#include <bits/stdc++.h>
using namespace std;
int main(){ios::sync_with_stdio(false);cin.tie(nullptr);

int N;cin>>N;long long cur=0,best=0,f=1;string out;
for(int i=0;i<N;i++){long long b;cin>>b;if(f){cur=b;best=b;f=0;}else{cur=(cur+b>b?cur+b:b);if(cur>best)best=cur;}
out+=to_string(best);out+="\n";}
cout<<out;return 0;}
