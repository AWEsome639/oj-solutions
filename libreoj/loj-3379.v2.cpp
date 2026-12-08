#include <cstdio>

// LOJ-3379 "CSP-S 2020" Julian Day
// r is the Julian Day Number (integer, noon): JD 0 = 4713 BC January 1, noon.
// Switch point: JD 2299160 = 1582-10-04 (last Julian-calendar day),
//               JD 2299161 = 1582-10-15 (first Gregorian-calendar day).
// The ten deleted days (1582-10-05 .. 10-14) do not exist as JD values, so the
// two branches join without a gap.
// Both branches use the standard integer JDN->date formulas with astronomical
// year numbering (year 0 == 1 BC); BC is printed as 1-year.
// Everything is long long: answer year can reach 1e9, so r can reach ~3.65e11
// and the intermediate 4*a reaches ~1.5e12.
//
// File IO: judgeInfo.fileIo = julian.in / julian.out. The old stdin/stdout only
// draft died with FileError (timeUsed = 0) because julian.out was never created.
// Probe julian.in: when it exists redirect, otherwise keep stdin/stdout so the
// samples still run locally.

typedef long long ll;

static void openFileIO(const char *inName, const char *outName) {
    if (FILE *f = fopen(inName, "r")) {
        fclose(f);
        freopen(inName, "r", stdin);
        freopen(outName, "w", stdout);
    }
}

int main() {
    openFileIO("julian.in", "julian.out");

    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    while (Q--) {
        ll r;
        if (scanf("%lld", &r) != 1) return 0;
        ll day, mon, year;
        if (r <= 2299160LL) {
            // Proleptic Julian calendar.
            ll c = r + 32082;
            ll d = (4 * c + 3) / 1461;
            ll e = c - (1461 * d) / 4;
            ll mth = (5 * e + 2) / 153;
            day = e - (153 * mth + 2) / 5 + 1;
            mon = mth + 3 - 12 * (mth / 10);
            year = d - 4800 + mth / 10;
        } else {
            // Gregorian calendar.
            ll a = r + 32044;
            ll b = (4 * a + 3) / 146097;
            ll c = a - (146097 * b) / 4;
            ll d = (4 * c + 3) / 1461;
            ll e = c - (1461 * d) / 4;
            ll mth = (5 * e + 2) / 153;
            day = e - (153 * mth + 2) / 5 + 1;
            mon = mth + 3 - 12 * (mth / 10);
            year = 100 * b + d - 4800 + mth / 10;
        }
        if (year <= 0)
            printf("%lld %lld %lld BC\n", day, mon, 1 - year);
        else
            printf("%lld %lld %lld\n", day, mon, year);
    }
    return 0;
}
