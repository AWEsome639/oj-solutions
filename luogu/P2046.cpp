#include <cstdio>
#include <cmath>
#include <cstring>
int main(){double d;scanf("%lf",&d);double walk=d/1.2, bike=27+23+d/3.0;if(bike<walk)printf("Bike\n");else if(walk<bike)printf("Walk\n");else printf("All\n");}
