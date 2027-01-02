#include <cstdio>
#include <cstring>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <queue>
#include <deque>
#include <cmath>
using namespace std;
typedef long long ll;

int main(){ios::sync_with_stdio(false);cin.tie(0);
 int Q;cin>>Q;
 while(Q--){ll n;cin>>n; ll r=(ll)sqrt((long double)n);
  while(r*r>n)r--; while((r+1)*(r+1)<=n)r++;
  while(n%r!=0)r--;
  cout<<r<<"\n";}
 return 0;}
