"""Check the four colourings of the README (standard library only, a few seconds).

For (k, p, z) and m = z*p, the colouring of Z_m outside H = {multiples of p} is
    c(x) = s(x mod z) * (x / p),   s = (+1, -1) for z = 2,   (x/p) the Legendre symbol.
Conditions (README, Theorem):
  (A) for all a, d in Z_m with p not dividing d: the terms a + i d (0 <= i < k) outside H take both colours;
  (B) for all a not in H and d = t p (0 < t < z): the terms a + i d take both colours.
(A) is checked for d = 1 (mod p) only, which is enough by the symmetry x -> u x with u = 1 (mod z)
(README, Lemma 2). Use --all to check (A) for every d instead (slow for k >= 11).
"""
import sys

CASES = [(8, 821, 2), (9, 2579, 2), (11, 9697, 2), (12, 29033, 2)]
SIGN = {2: (1, -1)}

def colouring(p, z):
    m = z * p
    return [0 if x % p == 0 else SIGN[z][x % z] * (1 if pow(x, (p - 1) // 2, p) == 1 else -1) for x in range(m)]

def both(cols):
    return (1 in cols) and (-1 in cols)

def check(k, p, z, all_d=False):
    assert k <= p
    m = z * p
    c = colouring(p, z)
    # sanity: p prime (trial division) and Euler's criterion gives +-1 only
    assert all(p % q for q in range(2, int(p ** 0.5) + 1))
    ds = [d for d in range(1, m) if d % p] if all_d else [d for d in range(1, m) if d % p == 1]
    bad = 0
    for d in ds:
        for a in range(m):
            if not both([c[(a + i * d) % m] for i in range(k)]):  # H terms have value 0 and are ignored
                bad += 1
    for t in range(1, z):
        d = t * p
        for a in range(m):
            if a % p and not both([c[(a + i * d) % m] for i in range(k)]):
                bad += 1
    return bad

if __name__ == "__main__":
    all_d = "--all" in sys.argv
    for k, p, z in CASES:
        b = check(k, p, z, all_d)
        m = z * p
        print(f"k={k} m={m} ({z}*{p}): violations={b}  ->  proportion <= 1/{m + z}, delta_{k} <= 1/{2 * (k - 1) * (m + z)}")
