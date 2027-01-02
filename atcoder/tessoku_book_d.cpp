#include <bits/stdc++.h>
using namespace std;
int main(){int n;cin>>n;string s;for(int b=9;b>=0;b--)s+=((n>>b)&1)?'1':'0';cout<<s<<"\n";}
