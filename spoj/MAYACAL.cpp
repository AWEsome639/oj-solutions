#include <bits/stdc++.h>
using namespace std;

static const char *TZ_NAMES[20] = {
    "Imix", "Ik", "Akbal", "Kan", "Chikchan", "Kimi", "Manik", "Lamat", "Muluk", "Ok",
    "Chuen", "Eb", "Ben", "Ix", "Men", "Kib", "Kaban", "Etznab", "Kawak", "Ajaw"
};
static const char *HAAB_MONTHS[19] = {
    "Pohp", "Wo", "Sip", "Zotz", "Sek", "Xul", "Yaxkin", "Mol", "Chen", "Yax",
    "Sak", "Keh", "Mak", "Kankin", "Muan", "Pax", "Kayab", "Kumku", "Wayeb"
};

int main() {
    int d;
    if (scanf("%d", &d) != 1) return 0;
    while (d--) {
        int tzNum, haabDay;
        char tzName[32], haabMonth[32];
        scanf("%d %s %d %s", &tzNum, tzName, &haabDay, haabMonth);
        int tzIdx = -1, monthIdx = -1;
        for (int i = 0; i < 20; i++) if (strcmp(tzName, TZ_NAMES[i]) == 0) { tzIdx = i; break; }
        for (int i = 0; i < 19; i++) if (strcmp(haabMonth, HAAB_MONTHS[i]) == 0) { monthIdx = i; break; }
        vector<int> ans;
        if (tzIdx >= 0 && monthIdx >= 0 && tzNum >= 1 && tzNum <= 13 && haabDay >= 1 && haabDay <= 20) {
            for (int t = 0; t < 288000; t++) {
                int c = ((9 - 1 + t) % 13) + 1;
                if (c != tzNum) continue;
                if ((19 + t) % 20 != tzIdx) continue;
                int doy = (42 + t) % 365;
                int m = doy / 20;
                int day = doy % 20 + 1;
                if (m == monthIdx && day == haabDay) ans.push_back(1152000 + t);
            }
        }
        printf("%d\n", (int)ans.size());
        for (size_t i = 0; i < ans.size(); i++) {
            int total = ans[i];
            int b = total / 144000; total %= 144000;
            int k = total / 7200; total %= 7200;
            int tu = total / 360; total %= 360;
            int w = total / 20;
            int kin = total % 20;
            printf("%d.%d.%d.%d.%d\n", b, k, tu, w, kin);
        }
    }
    return 0;
}
