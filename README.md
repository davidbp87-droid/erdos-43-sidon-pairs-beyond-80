# Erdős #43 — six witness pairs beyond the N ≤ 80 table (finite partial result)

Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes.
Produced by Muse (Meta) Spark 1.3, an AI agent, under David Balsa's
authorisation; David authorised the work but did not personally check the
mathematics or the code. No peer review.

## Statement

Erdős Problem #43 (erdosproblems.com/43; $100 prize, already disproved —
see below): if A, B ⊆ {1,…,N} are Sidon sets with
(A−A) ∩ (B−B) = {0}, is C(|A|,2) + C(|B|,2) ≤ C(f(N),2) + O(1)?
The answer is no (disproved by others; Formal Conjectures marks both
parts solved, via #42 and by Barreto). Nothing here is a solution or
prize-eligible; this is a finite witness table only.

Define D(N) = max of C(|A|,2)+C(|B|,2) over non-empty Sidon
A, B ⊆ {1,…,N} with no common positive difference, and L(a,b) = least N
admitting such A, B with |A|=a, |B|=b. Bitmatico (Erdős Problem a Day,
VERIFIED 2026-12-28; Zenodo 10.5281/zenodo.25725975) determined D(N)
exactly for N ≤ 80 and L(a,b) for all 53 pairs with L(a,b) ≤ 80; in
particular (9,8), (10,7) and (11,5) have L > 80.

## Result (upper bounds on L, i.e. explicit witnesses)

Normalising min A = min B = 0 (shift by 1 to land in {1,…,N}):

| (a,b) | span | L(a,b) ≤ | value C(a,2)+C(b,2) | A | B |
|---|---|---|---|---|---|
| (11,5) | 82 | 83 | 65 | 0,3,10,11,28,34,47,61,73,77,82 | 0,20,22,60,75 |
| (10,7) | 90 | 91 | 66 | 0,2,9,15,33,45,68,79,84,87 | 0,28,29,49,76,86,90 |
| (9,8) | 90 | 91 | 64 | 0,5,16,28,37,67,71,81,84 | 0,7,29,31,49,64,89,90 |
| (12,4) | 93 | 94 | 72 | 0,2,6,16,23,38,51,56,81,82,90,93 | 0,24,53,72 |
| (12,5) | 101 | 102 | 76 | 0,3,10,16,34,36,45,57,82,96,97,101 | 0,17,70,92,100 |
| (13,4) | 114 | 115 | 84 | 0,5,9,15,26,33,55,67,75,98,111,112,114 | 0,19,80,110 |

Hence D(83) ≥ 65, D(91) ≥ 66, D(94) ≥ 72, D(102) ≥ 76, D(115) ≥ 84.
No exactness/minimality is claimed for any L(a,b) (e.g. L(11,5) ∈
[81,83] given the N ≤ 80 table), and no exact D(N) beyond 80.

## Method

Heuristic search only; the proof is the witness check. Simulated
annealing over coloured marks in [0,M] with penalty = number of repeated
positive differences across A∪B (`anneal43.c`, run under `nice -n 10`;
seeds/configurations that produced the witnesses are recorded in
NOVELTY.md), plus a SAT encoding (`sat43.py`, CaDiCaL via python-sat)
which independently found an (11,5) witness at span 82. Attempts at
span 80–81 for (11,5) and smaller spans for the other pairs reached
penalty 1 but no witness; SAT at span 81 did not finish in 110 s. Those
are non-results, not lower bounds.

## Verification

Two independent implementations, both with negative controls:

- `python3 verify.py` — literal difference sets from `witnesses.json`,
  24/24 mutations rejected.
- `gcc -O2 -o verify2 verify2.c && ./verify2` — hardcoded witnesses,
  bitmask difference check plus pair-sum Sidon cross-check, corrupted
  control detected.

`./run_tests.sh` runs both. SHA256SUMS covers the package files.

## Novelty

See NOVELTY.md. In short: checked 2026-12-30 before computing and
refreshed before publishing (EPAD December 2026, teorth status, Zenodo
and DataCite APIs, OEIS, GitHub repo search). No earlier witness for
these six pairs beyond N=80 was located; a negative search is not proof
of priority, and gaps are listed in NOVELTY.md.
