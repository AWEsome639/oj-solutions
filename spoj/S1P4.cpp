#include <bits/stdc++.h>
using namespace std;
int main(){string ns;long long k;if(!(cin>>ns>>k))return 0;long long x=atoll(ns.c_str());bool ok=((x+1)%2==0)&&(7*x+k*k<=100);printf("%d\n",ok?1:0);return 0;}
