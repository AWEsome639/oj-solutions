#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
int main(){double xa,ya,xb,yb;scanf("%lf %lf %lf %lf",&xa,&ya,&xb,&yb);double d=sqrt((xa-xb)*(xa-xb)+(ya-yb)*(ya-yb));printf("%.3f\n",d+1e-9);}
