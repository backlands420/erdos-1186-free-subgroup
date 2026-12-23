# Research log (22 Dec 2026)

Goal: an upper-bound colouring better than the records for δ_k (problem 1186), k = 4, 5 or 6 first.

## Prior work found before computing
GitHub (all repositories named erdos-1186 and similar), Zenodo, arXiv, web: lower bounds for δ_3 and δ_4 (several certificates, Nov–Dec 2026); δ_3 = 117/2192 claimed (Toledo) and formalised; upper bounds by periodic colourings: Lu–Peng (k = 4: proportion 1/12), Butler–Graham–Lu (Table 2), Parczyk–Pokutta–Spiegel–Szabó (k = 5: 1/48, k = 6: 1/228), Ivaj1 (k = 5, 6, 8, 9 by zipped colourings, 22 Dec 2026), pandakingpunc (independent rediscovery, negative search for k = 7). We concluded nobody had k = 11 or 12. **That was wrong:** DanoTom/erdosexploration1 (21 Dec 2026, also submitted to erdosproblemaday.com on 21 Dec) has the same four bounds for k = 8, 9, 11, 12 by the same method. We missed it because the repository name does not contain "1186". Found on 23 Dec 2026 at 00:08 UTC, before submitting anything.

## What did not work (k = 4, 5)
- Block-periodic colourings: [n] cut into L = 12 or 24 equal blocks, each coloured periodically mod b, exact count of monochromatic APs by cell areas, simulated annealing. k = 4, b ≤ 28 and b = 121: best proportion 1/11.96, worse than 1/12.
- Periodic colourings mod b ≤ 120 by annealing: best 1/11.86 (b = 55).
- Colourings of Z_b × Z_m with a quadratic phase: worse.
- Colourings of Z_b invariant under x ↦ ux (+ sign, ± negation, half shift), with free positions, b ≤ ~440 (k = 4) and ≤ ~440 (k = 5), annealing: best exactly 1/12 and 1/48 (the known records), nothing better.

## What worked
Zipped quadratic-residue colourings with the multiples of p left free (search `zip3.c`, up to z = 6). It reproduces 12, 48, 228, 618 for k = 4..7 and gives 1644, 5160, 19396, 58068 for k = 8, 9, 11, 12. For k = 10 (11498) and 13–16 nothing better than Butler–Graham–Lu: there the best van der Waerden certificates are unzipped primes (Monroe, Table 2), which give m + 1 as before.

## Checks
- `check.py` (Python, symmetry reduction) and `brute.c` (C, all pairs): 0 violations for the four colourings; `check_numpy.py` over all pairs for k = 8, 9, 11: 0 violations. Blind reviewer's own all-pairs checker: 0 violations for all four.
- Negative controls: s = (+, +) and k − 1 give violations.
