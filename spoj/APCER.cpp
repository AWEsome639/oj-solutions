#include <cstdio>
#include <vector>
static inline long long days_from_civil(long long y,unsigned m,unsigned d){
    y -= m <= 2;
    long long era = (y >= 0 ? y : y-399) / 400;
    unsigned yoe = (unsigned)(y - era*400);
    unsigned doy = (153*(m + (m>2 ? -3 : 9)) + 2)/5 + d-1;
    unsigned doe = yoe*365 + yoe/4 - yoe/100 + doy;
    return era*146097 + (long long)doe - 719468;
}
static inline int weekday(long long z){ long long w=(z+4)%7; if(w<0) w+=7; return (int)w; } /* 0=Sunday */
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){ long long M,N; if(scanf("%lld %lld",&M,&N)!=2) break;
        long long total = days_from_civil(N,12,31) - days_from_civil(M,1,1) + 1;
        long long vuln = 0;
        for(long long y=M;y<=N;y++) for(unsigned m=1;m<=12;m++) if(weekday(days_from_civil(y,m,21))==5) vuln++;
        long long safe = total - vuln;
        long long kin = safe;
        long long k0 = kin%20; kin/=20;
        long long winal = kin%18; kin/=18;
        long long tun = kin%20; kin/=20;
        long long katun = kin%20; kin/=20;
        long long baktun = kin;
        printf("%lld.%lld.%lld.%lld.%lld\n", baktun,katun,tun,winal,k0);
    }
    return 0;}
