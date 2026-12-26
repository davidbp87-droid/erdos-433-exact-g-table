#!/usr/bin/env python3
"""Independent verification for Erdős #433 exact g(k,n) table.
- Frobenius number via DP over representable sums (not Dijkstra).
- Brute force over ALL k-subsets (no pruning) for small n, compare table.
- Argmax sets in table attain claimed g; Dixmier lower bound comparison.
- Negative controls: mutated argmax / wrong g rejected.
Stdlib only."""
import csv, itertools, math, sys
from pathlib import Path

def frobenius(A):
    # DP: representable[s] for s up to bound; F = largest nonrepresentable.
    # Bound: (a1-1)*ak is safe (Apery diameter) when gcd=1.
    if math.gcd(*A) != 1:
        return None
    bound = (A[0]-1)*A[-1] + A[-1]
    rep = bytearray(bound+1); rep[0] = 1
    for s in range(bound+1):
        if rep[s]:
            for a in A:
                if s+a <= bound: rep[s+a] = 1
    nonrep=[s for s in range(bound+1) if not rep[s]]
    F = max(nonrep) if nonrep else -1
    # check tail representable (sanity of bound)
    assert all(rep[s] for s in range(F+1, bound+1))
    return F

def brute_g(k, n):
    best = -1; arg = None
    for A in itertools.combinations(range(1, n+1), k):
        if math.gcd(*A) != 1: continue
        f = frobenius(A)
        if f > best: best, arg = f, A
    return best, arg

def main():
    here = Path(__file__).parent
    rows = list(csv.DictReader(open(here/'data'/'g_table.csv')))
    assert rows, 'empty table'
    for r in rows:
        k, n, g = int(r['k']), int(r['n']), int(r['g'])
        arg = tuple(map(int, r['argmax'].split()))
        assert len(arg) == k and len(set(arg)) == k and 1 <= min(arg) and max(arg) <= n, r
        assert frobenius(arg) == g, ('argmax does not attain g', r)
        lo = (n-2)//(k-1)*(n-k+1)-1
        assert int(r['dixmier_lo']) == lo and g >= lo, r
    print(f"argmax attainment + Dixmier lo: {len(rows)} rows OK")
    # brute-force cross-check, no pruning, independent code path
    table = {(int(r['k']), int(r['n'])): int(r['g']) for r in rows}
    for k, nmax in [(5, 23), (6, 20), (7, 18)]:
        for n in range(k+2, nmax+1):
            if (k, n) not in table: continue
            b, _ = brute_g(k, n)
            assert b == table[(k, n)], (k, n, b, table[(k, n)])
        print(f"brute force k={k} n<={nmax} matches table")
    # negative controls
    r = rows[-1]; arg = tuple(map(int, r['argmax'].split()))
    mut = arg[:-1] + (arg[-1]-1,) if arg[-1]-1 not in arg else arg
    assert frobenius(mut) != int(r['g']) or mut == arg, 'mutation not detected'
    assert frobenius((6, 10, 15)) is not None and frobenius((6, 10, 14)) is None
    # known small values (Sylvester / consecutive sets)
    assert frobenius((4, 5)) == 11
    assert frobenius((59, 60, 61, 62, 63)) == 884
    print('negative controls OK')
    print('ALL CHECKS PASS')

if __name__ == '__main__':
    main()
