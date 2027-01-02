#include <cstdio>
#include <iostream>
#include <cstdio>
using namespace std;
typedef long long ll;
int main(){ios::sync_with_stdio(false);cin.tie(0);
 int N;ll K;cin>>N>>K;
 ll sum=0;ll c=0;
 for(int i=0;i<N;i++){ll s;cin>>s;if(s>=K){sum+=s;c++;}}
 if(c==0){cout<<-1<<endl;return 0;}
 printf("%.10f\n",(double)sum/(double)c);return 0;}
