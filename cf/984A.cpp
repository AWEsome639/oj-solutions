#include <bits/stdc++.h>
using namespace std;
int main(){int n;if(scanf("%d",&n)!=1)return 0;vector<int>a(n);for(int i=0;i<n;i++)scanf("%d",&a[i]);sort(a.begin(),a.end());printf("%d\n",a[(n-1)/2]);return 0;}
