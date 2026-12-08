#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
int main(){double x;scanf("%lf",&x);double y;if(x<5)y=-x+2.5;else if(x<10)y=2-1.5*(x-3)*(x-3);else y=x/2-1.5;double e=(y>=0?1e-9:-1e-9);printf("%.3f\n",y+e);}
