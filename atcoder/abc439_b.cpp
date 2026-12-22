#include <bits/stdc++.h>
using namespace std;
int f(int n){int s=0;while(n){int d=n%10;s+=d*d;n/=10;}return s;}
int main(){int N;cin>>N;int x=N;for(int i=0;i<1000&&x!=1;i++)x=f(x);cout<<(x==1?"Yes":"No")<<"\n";return 0;}
