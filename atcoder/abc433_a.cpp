#include <bits/stdc++.h>
using namespace std;
int main(){long long X,Y,Z;cin>>X>>Y>>Z;long long num=X-Z*Y,den=Z-1;if(num>=0&&num%den==0)puts("Yes");else puts("No");return 0;}
