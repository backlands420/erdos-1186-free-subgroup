# Erdős problem 1186: upper bounds for δ_8, δ_9, δ_11 and δ_12 (independent reproduction)

> **Correction (23 Dec 2026, 00:10 UTC). These four bounds are not new.** The same four values (δ_8 ≤ 1/23016, δ_9 ≤ 1/82560, δ_11 ≤ 1/387920, δ_12 ≤ 1/1277496), from the same zipped colourings 821Z, (2, 2579), 9697Z and 29033Z with the subgroup of multiples of p left free, were obtained earlier by **DanoTom/erdosexploration1** (GitHub, commits of 21 Dec 2026; erdosproblemaday.com submission of 21 Dec 2026, reviewed there on 22 Dec). Our searches on 22 Dec missed it. Priority is theirs. What follows is an independent reproduction: our own search code, our own proof write-up and three independent checkers, which agree with their values.

**Problem** ([Er80, p. 93]; Formal Conjectures `ErdosProblems/1186.lean`). δ_k is the largest constant such that every 2-colouring of {1,…,n} has at least (δ_k − o(1))n² monochromatic k-term progressions a, a+d, …, a+(k−1)d with d ≥ 1 (each counted once). There are n²/(2(k−1)) + O(n) progressions, so 2(k−1)δ_k is the least asymptotic *proportion* of monochromatic ones. The problem asks for good bounds.

**Result** (upper bounds only; a partial result).

| k | proportion ≤ | δ_k ≤ | best before | source of "before" |
|---|---|---|---|---|
| 8 | 1/1644 | 1/23016 | 1/22988 | Ivaj1/erdos-1186-progressions (22 Dec 2026, unrefereed) |
| 9 | 1/5160 | 1/82560 | 1/82528 | same |
| 11 | 1/19396 | 1/387920 | 1/357280 (proportion 1/17864) | Butler, Graham and Lu, Table 2 |
| 12 | 1/58068 | 1/1277496 | 1/1276308 (proportion 1/58014) | Butler, Graham and Lu, Table 2 |

For k = 11 this is 8.6 % more than the earlier proportion bound; the other three gains are small (+2 in the denominator for k = 8 and 9, +54 for k = 12). The "best before" column is what we knew when we computed; DanoTom/erdosexploration1 (21 Dec 2026) had already reached exactly these four bounds (see the correction above).

**Nothing here is a new idea.** The method is Butler–Graham–Lu's unrolling with a free colour of 0, in the form with a free *subgroup* used by Parczyk, Pokutta, Spiegel and Szabó for Z_44 and Z_226. The colourings are the "zipped" quadratic-residue colourings behind the van der Waerden bounds W(2,8) > 11,495 (821Z), W(2,9) > 41,265 = 8·5158 + 1, W(2,11) > 193,941 (9697Z) and W(2,12) > 638,727 (29033Z) (Rabung and Lotts 2012; Monroe, arXiv:1603.03301, Tables 1–2; Monroe's Table 2 leaves the method for k = 9 blank, so 2579Z is our inference from 41,265 = 8·5158 + 1). Putting them together for these k was first done by DanoTom/erdosexploration1 (21 Dec 2026); we did it independently a day later: for k = 11 and 12 the zipped colourings had not been used for δ_k, and for k = 8 and 9 the earlier bound used the same colourings without the free subgroup (that repository says the colour of 0 is not free; it is free once the whole subgroup of multiples of p is coloured recursively, see below).

## The colourings

For each row, k, a prime p and z = 2, m = zp. On Z_m outside H = {0, p} (the multiples of p),

    c(x) = s(x mod 2) · (x/p),   s(0) = +1, s(1) = −1,   (x/p) = Legendre symbol.

| k | p | m |
|---|---|---|
| 8 | 821 | 1642 |
| 9 | 2579 | 5158 |
| 11 | 9697 | 19394 |
| 12 | 29033 | 58066 |

## Theorem

Let k ≥ 3, p a prime with p ≥ k, z ≥ 1 with gcd(z, p) = 1, m = zp, H = pZ/mZ, and c : Z_m \ H → {±1} with

- **(A)** for all a, d ∈ Z_m with p ∤ d, the terms a + id (0 ≤ i < k) that are not in H take both colours;
- **(B)** for all a ∉ H and d with p | d, d ≢ 0 (mod m), the terms a + id take both colours.

Then for every n the minimum number A(n; k) of monochromatic k-term progressions in a 2-colouring of [n] satisfies

    A(n; k) ≤ n² / (2(k−1)(m+z)) + p n / (p−1),

so δ_k ≤ 1/(2(k−1)(m+z)) (the proportion is at most 1/(m+z)).

**Proof.** Colour the positive integers by χ(x) = c(x mod m) if p ∤ x and χ(x) = χ(x/p) if p | x. Take a progression (a, d) in [n].

1. *p ∤ d.* The terms divisible by p have i ≡ −a d⁻¹ (mod p), so there is at most one of them (k ≤ p). The other terms have colours c(a + id mod m), and by (A) they already take both colours. Not monochromatic.
2. *p | d, p ∤ a.* No term is divisible by p. If m ∤ d, (B) gives both colours. If m | d, all terms are ≡ a (mod m): monochromatic.
3. *p | d, p | a.* χ(a + id) = χ(a/p + i d/p): these are exactly the progressions of [⌊n/p⌋], with the same colours.

So A_χ(n) = N(n) + A_χ(⌊n/p⌋), where N(n) counts pairs with m | d and p ∤ a. For d = jm there are at most (n − (k−1)jm)(p−1)/p + 1 admissible a, and at most n/((k−1)m) values of j, so

    N(n) ≤ (p−1)/p · n²/(2(k−1)m) + n.

Iterating over n, n/p, n/p², … gives A_χ(n) ≤ α n² · p²/(p²−1) + n p/(p−1) with α = (p−1)/(2(k−1)mp), and α p²/(p²−1) = 1/(2(k−1)z(p+1)) = 1/(2(k−1)(m+z)). Since A(n; k) ≤ A_χ(n), the bound follows. ∎

For z = 1 this is Butler–Graham–Lu's "free colour of 0" bound 1/(m+1); with z = 4, p = 11 it gives the 1/48 for k = 5, and with z = 2, p = 113 the 1/228 for k = 6, of Parczyk et al. (they state these for colourings of Z_n; the theorem gives the same values on [n])

**Lemma 2 (symmetry used by `check.py`).** If u ≡ 1 (mod z) and p ∤ u, then x ↦ ux maps H to H and c(ux) = (u/p) c(x) off H. So (a, d) satisfies (A) or (B) iff (ua, ud) does. For p ∤ d, choosing u ≡ d⁻¹ (mod p) gives ud ≡ 1 (mod p); hence (A) needs checking only for the z values of d with d ≡ 1 (mod p), and all a.

For z = 2 and s = (+, −), (B) is automatic: d ≡ p (mod 2p) keeps x mod p and flips x mod 2, so the colours alternate. (A) is the finite check.

## How to check

    python check.py           # standard library, seconds: (A) via Lemma 2 and (B), for the four rows
    python check.py --all     # (A) for every d (fine for k = 8, 9; slow beyond)
    python check_numpy.py 11 9697 2 1 0 1   # third check (numpy), all pairs: k p z s part nparts
    clang -O2 brute.c -o brute && ./brute 12 29033 2 2
                              # independent C program: every (a, d), no symmetry; from about a minute to several minutes for k = 12, depending on the machine

(`brute` takes k, p, z and a bit mask for s with bit j set meaning s(j) = −1, so `2` is s = (+, −).) Expected: zero violations in every case. As negative controls, k − 1 instead of k gives violations of (A), and s = (+, +) gives violations of (B).

## Limits

- Upper bounds only; nothing about lower bounds or the growth of δ_k.
- The colourings come from the van der Waerden literature; we re-found them with our own search (`zip3.c`) and did not compare them digit by digit with the published certificates.
- No proof assistant. No human mathematician has checked this.

## References

- P. Erdős, A survey of problems in combinatorial number theory, Ann. Discrete Math. 6 (1980), 89–115, p. 93.
- S. Butler, R. Graham, L. Lu, Unrolling residues to avoid progressions, Math. Mag. 87 (2014); arXiv:1209.2687 (Theorem 5 and Table 2 in the arXiv version).
- O. Parczyk, S. Pokutta, C. Spiegel, T. Szabó, New Ramsey multiplicity bounds and search heuristics, §5 (free positions in Z_44 and Z_226).
- J. Rabung, M. Lotts, Improving the use of cyclic zippers in finding lower bounds for van der Waerden numbers, Electron. J. Combin. 19(2) (2012), P35.
- D. Monroe, New lower bounds for van der Waerden numbers, arXiv:1603.03301 (Tables 1 and 2).
- Ivaj1, github.com/Ivaj1/erdos-1186-progressions (k = 5, 6, 8, 9; 22 Dec 2026).

## AI use

Found, checked and written by Claude (Anthropic) for backlands420. A second Claude instance without the conversation reviewed it: it found no error, re-checked all four colourings over all pairs with its own program, and compared the exact count of monochromatic 8-APs of the colouring of [n] with the bound for n up to 200,000. No human check.
