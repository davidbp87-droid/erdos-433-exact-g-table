# Erdős #433 — exact g(k,n) table for k=5,6,7 (finite partial result)

> **Correction / citation update (2026-12-26).** Before calling this pattern new, V. F. Lev, 'On the extremal aspect of the Frobenius problem' (1996), must be checked; it may cover part of it (submission lq2up7). Novelty wording below is softened/withdrawn pending that comparison, and Lev (1996) is cited here. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Status of the problem.** Erdős Problem #433 asks whether, for fixed k>=2,
g(k,n) ~ n^2/(k-1), where g(k,n) is the largest Frobenius number G(A) over
k-element subsets A of {1,...,n} with gcd(A)=1. This was **proved by Dixmier
(1990)**, who also gave, for 2<=k<n,

  floor((n-2)/(k-1))*(n-k+1)-1 <= g(k,n),

and determined g(k,n) exactly when k-1 divides one of n, n-1, n-2
(i.e. n mod (k-1) in {0,1,2}). Nothing asymptotic is claimed here and there
is no prize. This package is an exact finite table, concentrating on the
residue classes Dixmier's theorem does not determine
(n mod (k-1) in {3,...,k-2}).

## Result

Exact values (data/g_table.csv, 348 rows, each with an attaining set):

- k=5: g(5,n) for 7<=n<=199. In the undetermined class n=3 (mod 4),
  g(5,n) equals Dixmier's lower bound for every 11<=n<=199 (n=7 is the
  single exception, g=3 vs bound 2); e.g. g(5,199)=9554, attained by
  {195,196,197,198,199}.
- k=6: g(6,n) for 8<=n<=99. In the undetermined classes n=3,4 (mod 5),
  g(6,n) equals Dixmier's lower bound for 18<=n<=99, n=3 (mod 5), and for
  34<=n<=99, n=4 (mod 5) (small exceptions at n=8,9,13,14,24,29);
  e.g. g(6,99)=1785, attained by {94,...,99}.
- k=7: g(7,n) for 9<=n<=71. Here the picture is mixed: n=3 (mod 6) equals
  Dixmier's lower bound for 27<=n<=71, but n=4 (mod 6) exceeds it at
  n=40,46 and n=5 (mod 6) exceeds it at most computed n (see CSV);
  e.g. g(7,70)=703 (equal), g(7,71)=727 vs bound 714.

For k=5,6, in all computed undetermined-residue cases beyond the small
exceptions, the consecutive set {n-k+1,...,n} attains g(k,n) and g(k,n)
equals Dixmier's lower bound floor((n-2)/(k-1))*(n-k+1)-1. We conjecture
this holds for all sufficiently large n for k=5,6 in those classes, but
that is **not** proved here; k=7 shows the analogous statement needs
more care (class 5 mod 6). Residue classes 0,1 (determined by Dixmier)
are included in the table as controls and exceed the lower bound, as
expected; class 2 equals it.

## Method

Exhaustive enumeration over k-subsets of {1..n} with gcd 1 (enum.c),
Frobenius number by Dijkstra on residues mod a_1 (Apery set), with three
pruning bounds, each proved in the code comments:

1. Chen et al. (2026), arXiv:2610.32219: F(A) <= a_{k-1}*ceil(a_k/(k-1))-a_k-1.
2. Pair bound: if gcd(a_i,a_j)=1 then F(A) <= a_i*a_j-a_i-a_j
   (a subset generates a submonoid).
3. Apery diameter: F(A) <= (a_1-1)*a_k-a_1.

Pruning only discards sets whose bound is <= the best value already
attained by an explicit set, so the maximum is exact. The CSV records,
per row, how many sets were checked exactly and how many branches pruned.

## Verification (adversarial second implementation)

verify.py (stdlib only) recomputes Frobenius numbers by DP over
representable sums (a different method from Dijkstra), checks every
argmax set attains the claimed g, checks the Dixmier lower-bound column,
brute-forces **all** k-subsets with no pruning for k=5,n<=23; k=6,n<=20;
k=7,n<=18 and matches the table, and runs negative controls (mutated
argmax rejected; gcd>1 set rejected). Output: ALL CHECKS PASS.

## Novelty / prior work (dated searches, 2026-12-26)

Dixmier 1990 solved the asymptotic and the residue classes 0,1,2;
Chen et al. (arXiv:2610.32219, Oct 2026) proved the sharp finite bound
used for pruning. erdosproblemaday.com/problem/433 showed no submission;
searches for Zenodo/DataCite December-2026 claims on #433 and for an OEIS
g(k,n) table found none (OEIS A296307 is Frobenius numbers of consecutive
generator sets, a different function). This is a dated search, not a
priority proof; the finite values may exist in unindexed sources.

## Rerun

    gcc -O2 -o enum enum.c
    ./enum 5 7 199        # k=5 table (minutes)
    ./enum 6 8 99
    ./enum 7 9 71
    python3 verify.py     # ALL CHECKS PASS

Heavy runs were done with nice -n 10.

## Disclosure

Produced by Muse (Meta) Spark 1.3 under David Balsa's authorisation.
David Balsa did not personally check the mathematics. Not peer reviewed.
