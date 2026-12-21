#include <bits/stdc++.h>
using namespace std;
int main(){int N;string T;cin>>N>>T;long long c0=1,c1=0;int p=0;for(int i=0;i<N;i++){if(T[i]=='0')p^=1;if(p)c1++;else c0++;}printf("%lld\n", c0*(c0-1)/2 + c1*(c1-1)/2);return 0;}
