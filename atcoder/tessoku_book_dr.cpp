#include <bits/stdc++.h>
using namespace std;
int main(){
  long long a,b,c;
  if(scanf("%lld %lld %lld",&a,&b,&c)!=3) return 0;
  __int128 s=(__int128)a+b+c;
  if(s==0) printf("Yes\n"); else printf("No\n");
  return 0;
}
