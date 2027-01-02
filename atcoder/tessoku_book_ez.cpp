#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<int>a(N);for(int i=0;i<N;i++)scanf("%d",&a[i]);
sort(a.begin(),a.end());printf("%d\n",a[N-1]+a[N-2]);return 0;}
