# Novelty check — Erdős #43 witness pairs (2026-12-30)

Checked before computing and refreshed before publishing, 2026-12-30.
A negative search is not proof of priority.

## Frontier located

- Erdős Problem a Day (EPAD) submission xuaolj, Bitmatico, VERIFIED
  2026-12-28 (review 2026-12-30): exact D(N) for N ≤ 80, L(a,b) for all
  53 pairs with L(a,b) ≤ 80, Zenodo 10.5281/zenodo.25725975 (v1.0,
  2026-12-28). Reviewer explicitly excluded (9,8), (10,7), (11,5) up to
  length 79 (span) and found no 12-mark Golomb ruler of length ≤ 79.
  Earlier values N=2–60,62,63 in agentic-erdos repo notes (March 2026).
- teorth/EPAD board (2026-12-28): #43 DISPROVED (Lean), $100 prize,
  both parts solved (via #42 and Barreto). So no complete/prize claim
  is possible here; finite witnesses only.
- Zenodo API "Erdos Problem 43": 25725975 (2026-12-28, the table above),
  18704246 (2026-02-19), 25783863 (2026-12-30, quantitative #42, Sidon
  sets with disjoint differences — asymptotic, no L(a,b) table located
  in its metadata). DataCite API query "Erdos 43 Sidon": same records
  (25725975/25725974, 25783863/25783862) plus unrelated collections.
- OEIS: searches "Sidon disjoint differences" and
  '"disjoint differences" Sidon' returned no sequence for D(N)/L(a,b)
  (only unrelated hits), so no b-file/Links to inspect for this table.
  Neighbouring Golomb-ruler sequences (A003022 etc.) give single-ruler
  lengths only.
- GitHub repo search "erdos-43": palmentropyc/erdos-43 (updated
  2026-12-29) — multi-set generalisation theorems, README inspected, no
  L(a,b)/D(N) table beyond 80; vibemathing problem repos (Sep 2026).
  Own repos: 559 repos under davidbp87-droid on 2026-12-30, none for
  #43.
- Literature: arXiv:2409.14409 (disjoint Golomb rulers, equal sizes
  only) via EPAD review; no unequal-size L(a,b) table located.

## Gaps

- erdosproblems.com forum thread for #43 not read in full (site excludes
  AI agents since 2026-11-19 per EPAD).
- Zenodo/DataCite searches are metadata-only; the #42 quantitative
  record 25783863 was not read in full.
- GitHub code search not exhaustive; agentic-erdos notes beyond the
  cited commit not inspected.
- OEIS absence is from keyword search, not a proof no sequence exists.

## Search log (witness provenance)

Annealing (`anneal43.c`, nice -n 10, 400k iterations/restart):
(10,7) span 90 seed 2; (11,5) span 82 seed 12 (also SAT span 82,
CaDiCaL, 13.5 s, different witness); (12,4) span 93 (config M=95)
seed 32; (12,5) span 101 (M=105) seed 34; (9,8) span 90 seed 41;
(13,4) span 114 (M=115) seed 44. Failed attempts (penalty 1, no
witness): (11,5) spans 80,81; (10,7) spans 84,86,88,89; (9,8) spans
80,82,84,85,87; (12,4) spans 88,92; (12,5) span 100. SAT (11,5) span 81
unfinished at 110 s; span 80 unfinished at 55 s. No lower bound beyond
the published N ≤ 80 table is claimed from these.

Also attempted in this batch and abandoned: Erdős #14 exact E(N) beyond
191 (EPAD zfb7fe, PARTIAL 2026-12-24; OEIS A402845 incl. b-file to
n=80). Own branch-and-bound validated at N=80/90 but did not close
N=120 K=18 in 120 s; MILP (HiGHS) and SAT (CaDiCaL) encodings were
worse. No result claimed for #14.
