#include <vector>
#include "doll.h"

namespace {

std::vector<int> gX, gY;
const std::vector<int> *gA;
int gN, gEntries;
std::vector<int> gFirst, gLast;   // first/last occurrence of each trigger (1..M)
std::vector<int> gAction;         // action of each event slot

int bitrev(int x, int d) {
    int r = 0;
    for (int i = 0; i < d; ++i) r |= ((x >> i) & 1) << (d - 1 - i);
    return r;
}

// tree of depth a covering leaves [lo,hi) (hi-lo = 2^a); event of leaf l is gAction[evStart+bitrev(l,a)]
int build(int a, int lo, int hi, int evStart) {
    if (hi - lo == 1) return gAction[evStart + bitrev(lo, a)];
    int mid = (lo + hi) >> 1;
    int x = build(a, lo, mid, evStart);
    int y = build(a, mid, hi, evStart);
    gX.push_back(x);
    gY.push_back(y);
    return -(int)gX.size();
}

}  // namespace

void create_circuit(int M, std::vector<int> A) {
    const int N = (int)A.size();
    gA = &A; gN = N;
    gX.clear(); gY.clear();
    gEntries = N + 1;
    gAction.assign(gEntries, 0);
    for (int k = 0; k < N; ++k) gAction[k] = A[k];
    gAction[N] = 0;                       // last event returns to the start

    // fastest correct path: the whole event list is a power of two long
    {
        int dA = 0; while ((1 << dA) < N + 1) ++dA;
        int dB = 0; while ((1 << dB) < N) ++dB;
        bool useA = ((1 << dA) == N + 1);
        bool useB = ((1 << dB) == N) && N >= 2;
        if (useA || useB) {
            int d = useA ? dA : dB;
            std::vector<int> ev;
            if (useA) { ev.assign(gEntries, 0); for (int k = 0; k < N; ++k) ev[k] = A[k]; }
            else { ev.assign(N, 0); for (int k = 0; k + 1 < N; ++k) ev[k] = A[k + 1]; }
            gAction = ev;
            int root = build(d, 0, 1 << d, 0);
            std::vector<int> C(M + 1, root);
            if (!useA) C[0] = A[0];
            answer(C, gX, gY);
            return;
        }
    }

    gFirst.assign(M + 1, gEntries + 1);
    gLast.assign(M + 1, -1);
    for (int k = 0; k < N; ++k) {
        int w = A[k];
        if (gFirst[w] > k) gFirst[w] = k;
        gLast[w] = k;
    }

    // split events into power-of-two blocks, scanning from the end
    std::vector<int> blockStart;   // block [bStart[i], bEnd[i])
    std::vector<int> blockEnd;
    int S = gEntries;
    bool ok = true;
    while (S > 0) {
        int chosen = -1, chosenL = -1;
        for (int a = 0; (1 << a) <= S; ++a) {
            int L = S - (1 << a);
            // the slot just before this block must be a unique trigger (or none)
            if (L > 0) {
                int wb = gAction[L - 1];
                if (wb < 1 || gFirst[wb] != L - 1) continue;
            }
            // every trigger used inside must live entirely inside
            bool good = true;
            for (int k = L; k < S && good; ++k) {
                int w = gAction[k];
                if (w >= 1 && !(gFirst[w] >= L && gLast[w] < S)) good = false;
            }
            if (!good) continue;
            // last slot of this block: unique trigger, or the global final "return"
            if (S - 1 != gEntries - 1) {
                int wl = gAction[S - 1];
                if (wl < 1 || gFirst[wl] != S - 1) continue;
            }
            chosen = a; chosenL = L; break;
        }
        if (chosen < 0) { ok = false; break; }
        blockStart.push_back(chosenL);
        blockEnd.push_back(S);
        S = chosenL;
    }

    std::vector<int> C(M + 1, 0);
    if (!ok) {                            // fallback: single full tree (may be wrong for non 2^d)
        int d = 0; while ((1 << d) < gEntries) ++d;
        std::vector<int> ev(gEntries);
        for (int k = 0; k < gEntries; ++k) ev[k] = gAction[k];
        gAction = ev;
        int root = build(d, 0, 1 << d, 0);
        for (int i = 0; i <= M; ++i) C[i] = root;
        C[0] = root;
        answer(C, gX, gY);
        return;
    }

    // blocks are collected from the end; build them and wire them
    const int nb = (int)blockStart.size();
    std::vector<int> rootOf(nb);
    for (int i = 0; i < nb; ++i) {
        int L = blockStart[i], R = blockEnd[i];
        int a = 0; while ((1 << a) < R - L) ++a;
        rootOf[i] = build(a, 0, R - L, L);
    }
    // rootOf[0] is the last block; wire backwards
    for (int i = 0; i < nb; ++i) {
        int L = blockStart[i], R = blockEnd[i];
        int nextRoot = (i == 0) ? 0 : rootOf[i - 1];
        // all triggers inside this block (except its final slot) return to this block's root
        for (int k = L; k < R - 1; ++k) {
            int w = gAction[k];
            if (w >= 1 && w <= M) C[w] = rootOf[i];
        }
        if (R - 1 != gEntries - 1) {
            int wl = gAction[R - 1];
            if (wl >= 1 && wl <= M) C[wl] = nextRoot;
        }
    }
    C[0] = rootOf[nb - 1];
    answer(C, gX, gY);
}
