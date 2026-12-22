#include <bits/stdc++.h>
using namespace std;
typedef __int128 i128;
static void print128(i128 v){if(v==0){putchar('0');putchar('\n');return;}string s;while(v>0){s+=char('0'+v%10);v/=10;}reverse(s.begin(),s.end());fwrite(s.data(),1,s.size(),stdout);putchar('\n');}
int main(){int n;long long x;if(scanf("%d %lld",&n,&x)!=2)return 0;vector<long long> a(n);long long mn=LLONG_MAX;for(int i=0;i<n;i++){scanf("%lld",&a[i]);if(a[i]<mn)mn=a[i];}
 i128 lo=0,hi=(i128)x*mn;
 while(lo<hi){i128 mid=(lo+hi+1)/2;i128 s=0;for(int i=0;i<n;i++){s+=(mid+a[i]-1)/a[i];if(s>(i128)x)break;}if(s<=(i128)x)lo=mid;else hi=mid-1;}
 print128(lo);return 0;}
