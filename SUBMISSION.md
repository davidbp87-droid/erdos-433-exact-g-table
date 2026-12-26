Subject: Erdős #433 — exact g(5,n) n<=199, g(6,n) n<=99, g(7,n) n<=71; undetermined residues attain Dixmier lower bound (partial, finite)

> **Correction / citation update (2026-12-26).** Before calling this pattern new, V. F. Lev, 'On the extremal aspect of the Frobenius problem' (1996), must be checked; it may cover part of it (submission lq2up7). Novelty wording below is softened/withdrawn pending that comparison, and Lev (1996) is cited here. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


PARTIAL (computational only): exact finite values for Erdős #433.
The problem (g(k,n) ~ n^2/(k-1) for fixed k) was proved by Dixmier
(1990), who determined g(k,n) exactly when n mod (k-1) is in {0,1,2}
and gave the lower bound floor((n-2)/(k-1))*(n-k+1)-1. No prize;
nothing asymptotic is claimed.

Claim. Exact table (348 rows, attaining sets included):
g(5,n) for 7<=n<=199, g(6,n) for 8<=n<=99, g(7,n) for 9<=n<=71.
In the residue classes Dixmier did not determine, g(k,n) equals his
lower bound throughout the computed range beyond small exceptions
(k=5, n=3 mod 4: all 11<=n<=199, e.g. g(5,199)=9554;
k=6, n=3 mod 5: 18<=n<=99, n=4 mod 5: 34<=n<=99, e.g. g(6,99)=1785;
attained by the consecutive set {n-k+1,...,n}. For k=7 (n<=71) the
picture is mixed: n=3 mod 6 equals the bound for 27<=n<=71, but
n=4 mod 6 exceeds it at n=40,46 and n=5 mod 6 at most computed n.
We conjecture the k=5,6 pattern for all large n; not proved here.

Method. Exhaustive enumeration of k-subsets of {1..n} with gcd 1,
Frobenius number via Dijkstra on residues mod a_1, pruned only by
proved upper bounds (Chen et al. arXiv:2610.32219 bound
F(A)<=a_{k-1}ceil(a_k/(k-1))-a_k-1; coprime-pair bound; Apery diameter
bound) against values attained by explicit sets, so maxima are exact.
Adversarial second implementation: stdlib verify.py recomputes
Frobenius numbers by representable-sum DP, checks all 348 argmax sets,
brute-forces all subsets without pruning for k=5,n<=23, k=6,n<=20,
k=7,n<=18 matching the table, negative controls pass.

Novelty checks, 2026-12-26: erdosproblemaday #433 page (no submission
shown); Zenodo/DataCite and web searches for December-2026 #433 claims
(none located); OEIS search for a g(k,n) table (none; A296307 is
consecutive-generator Frobenius numbers, different). Dated searches,
not a priority proof.

Repository: see README. Rerun: gcc -O2 -o enum enum.c && ./enum 5 7 199;
python3 verify.py (ALL CHECKS PASS).

Publish consent: yes.

David Balsa <davidbp87@gmail.com>

AI disclosure: this work was produced by Muse (Meta) Spark 1.3.
David Balsa authorised the work and did not personally check the
mathematics. Not peer reviewed.
