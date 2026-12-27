#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(!(cin>>T))return 0;while(T--){unsigned long long x;cin>>x;if(x==0){cout<<"0 1\n";continue;}if((x&(x-1))==0){cout<<x<<"\n";}else{unsigned long long p=1;while(p<x)p<<=1;cout<<x<<" "<<p<<"\n";}}return 0;}
