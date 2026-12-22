#include <bits/stdc++.h>
using namespace std;

bool is_leap(int y) {
    return (y%4==0 && (y%100!=0 || y%400==0));
}

int mdays(int m, int y) {
    static int days[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    if(m==2) return days[1]+is_leap(y);
    return days[m-1];
}

int main() {
    int t;
    scanf("%d",&t);
    while(t--) {
        char s[15];
        int d,m,y;
        scanf("%s",s);
        sscanf(s,"%2d-%2d-%4d",&d,&m,&y);
        int x;
        scanf("%d",&x);
        while(x>0) {
            int nd=mdays(m,y)-d+1;
            if(x<nd) {
                d+=x;
                x=0;
            } else {
                x-=nd;
                d=1;
                m++;
                if(m>12) {
                    m=1;
                    y++;
                }
            }
        }
        printf("%02d-%02d-%04d\n",d,m,y);
    }
    return 0;
}