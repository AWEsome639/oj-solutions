/* bzoj#P4147 [AMPPZ2014] Euclidean Nim   (Hydro id 3697, hard=5, 39 tried / 17 AC)
 *
 * RULES
 *   A pile of n stones.  Euclid moves first and owns the modulus p:
 *     - n <  p : the ONLY legal move is to ADD p stones (n += p);
 *     - n >= p : he may REMOVE any positive multiple of p (n -= k*p, k >= 1);
 *                removing everything wins at once.
 *   Pythagoras owns the modulus q and plays the very same way.
 *   Print 'E' if Euclid (the first player) wins, 'P' if Pythagoras wins,
 *   'R' if the game can never end.  t <= 1000 groups, 1 <= p,q,n <= 1e9.
 *
 * DERIVATION
 *   (1) INVARIANT.  Every move changes n by a multiple of d = gcd(p,q), so the
 *       residue n mod d is invariant.  If d does not divide n, the value 0 is
 *       unreachable, nobody can ever win, the game runs forever -> 'R'.
 *       If d | n, divide p,q,n by d: now gcd(p,q) = 1 and (see below) one of the
 *       two players always has a win, so 'R' occurs exactly when n % d != 0.
 *
 *   From here on gcd(p,q) = 1.
 *
 *   (2) LEMMA I  ("the larger modulus, forced to add, dies").
 *       Let m > M be the two moduli and let the owner of m be to move with
 *       n < m.  He is forced to n + m > M, so the opponent (owner of M) is on
 *       move and may subtract: he goes to (n+m) mod M < M.  The owner of m is
 *       again below m and adds m again, while the residue the opponent sees
 *       advances by m modulo M.  As gcd(m,M) = 1, that step generates Z_M, so
 *       within M rounds the residue becomes 0 and the opponent empties the pile.
 *       => larger modulus + forced add = loss.
 *
 *   (3) LEMMA II.  With m > M, if the owner of M is to move with n >= M he
 *       wins: he subtracts down to n mod M < M, the opponent must add m, and
 *       the same coprime cycle hands him the residue 0.  In particular the
 *       larger-modulus player is only safe when his move lands strictly below
 *       the opponent's modulus.
 *
 *   (4) CASE p > q  (Euclid owns the larger modulus).  Put r = n mod p.
 *       * n <  p : lemma I kills Euclid -> 'P'.
 *       * n >= p : every Euclid move keeps the value = r (mod p), so the
 *         reachable values are r, r+p, ..., n-p.  r = 0 means he takes all -> 'E'.
 *         - r >= q : all options are >= q, lemma II gives Pythagoras the win -> 'P'.
 *         - r <  q : the only landing spot below q is r itself.  Pythagoras is
 *           forced to add q, handing Euclid r+q; if r+q < p lemma I kills Euclid.
 *           Otherwise Euclid subtracts p once and reaches r-(p-q) (< q, >= 0),
 *           and the same picture repeats with the residue lowered by p-q.  The
 *           residues walk r, r-(p-q), r-2(p-q), ... so Euclid wins iff the walk
 *           lands exactly on 0, i.e. iff (p-q) | r.
 *         => 'E' iff (r < q && r % (p-q) == 0), else 'P'.
 *
 *   (5) CASE p < q  (Euclid owns the smaller modulus).
 *       * n >= p : Euclid lands on r = n mod p < p < q, i.e. strictly below
 *         Pythagoras' modulus, so lemma I hits Pythagoras (forced add) -> 'E'.
 *       * n <  p : Euclid is forced to add p, leaving v = n+p to Pythagoras.
 *         - v <  q : Pythagoras is forced to add -> lemma I -> 'E'.
 *         - v >= q : exactly case (4) with the roles exchanged, so Pythagoras
 *           wins iff (v % q) < p and (v % q) % (q-p) == 0; otherwise 'E'.
 *
 *   (6) CASE p == q.  After normalisation gcd(p,q)=p, hence p = q = 1, so
 *       Euclid removes the whole pile -> 'E'.
 *
 * COMPLEXITY  O(log max(p,q)) per group (one gcd), O(1) memory, O(t) total.
 *
 * NOTE ON THE SAMPLE.  The statement's sample block on Hydro literally holds
 * four data rows   "3 2 1 / 2 3 1 / 3 4 5 / 2 4 3"  but only three output rows
 * "P / E / R", i.e. the block itself is corrupt (4 data rows cannot serve 3
 * answers).  Feeding the last three rows as the three groups of the documented
 * format, i.e.  "3"  then  "2 3 1", "3 4 5", "2 4 3", reproduces the printed
 * sample output byte for byte:  P / E / R.  The first row "3 2 1" is the group
 * the statement's hint talks about (Euclid adds p=3 stones, Pythagoras then
 * takes 4 = 2*2 and wins -> 'P'), which confirms the (p,q,n) reading.
 */
#include <cstdio>

typedef long long ll;

static ll gcdll(ll a, ll b)
{
    while (b) { ll t = a % b; a = b; b = t; }
    return a;
}

int main(void)
{
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--)
    {
        ll p, q, n;
        if (scanf("%lld %lld %lld", &p, &q, &n) != 3) return 0;

        ll d = gcdll(p, q);
        if (n % d != 0)              /* (1) n mod gcd(p,q) is invariant          */
        {
            printf("R\n");
            continue;
        }
        p /= d; q /= d; n /= d;      /* now gcd(p,q) = 1                         */

        char ans;
        if (p == q)                  /* (6) collapses to p = q = 1               */
        {
            ans = 'E';
        }
        else if (p > q)              /* (4) Euclid owns the larger modulus        */
        {
            if (n < p) ans = 'P';
            else
            {
                ll r = n % p;
                ans = (r < q && r % (p - q) == 0) ? 'E' : 'P';
            }
        }
        else                         /* (5) p < q: Euclid owns the smaller one    */
        {
            if (n >= p) ans = 'E';
            else
            {
                ll v = n + p;        /* Euclid is forced to add p                 */
                if (v < q) ans = 'E';
                else
                {
                    ll r = v % q;
                    ans = (r < p && r % (q - p) == 0) ? 'P' : 'E';
                }
            }
        }
        printf("%c\n", ans);
    }
    return 0;
}
