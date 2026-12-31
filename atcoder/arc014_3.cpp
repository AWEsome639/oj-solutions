#include <bits/stdc++.h>
using namespace std;
int main(){int n;string s;if(!(cin>>n))return 0;cin>>s;int c[3]={0,0,0};for(char ch:s){if(ch=='R')c[0]++;else if(ch=='G')c[1]++;else c[2]++;}cout<<(c[0]%2+c[1]%2+c[2]%2)<<endl;}
