# Erdős Problem #455 — explicit 17,500-term prime sequence with nondecreasing gaps

## Statement
Let q_1<q_2<... be primes with nondecreasing gaps q_{n+1}-q_n >= q_n-q_{n-1}.
Must q_n/n^2 -> infinity? Let Q(k) be the least possible last term of a
k-term finite sequence of primes with nondecreasing gaps.

## Result (finite partial advance only)
`witness.txt` is an explicit sequence of **17,500 primes** with
nondecreasing gaps, first term 48857, last term **1,229,313,317**.
Hence Q(17500) <= 1229313317, and by taking prefixes Q(k) <= q_k for all
k <= 17500; in particular q_15953 = 1008978473, q_16000 = 1015331071,
q_17000 = 1155551941. The endpoint ratio is q_17500/17500^2 = 4.01408...

This is **not** a solution of #455 and not prize-eligible. It extends
explicit finite data beyond the previously located exact table
(Q(k), k <= 15952, longest sequence among primes <= 10^9 has 15952 terms;
satorunet claim submitted 2026-10-06). No exactness is claimed for
k > 15952: these are upper bounds on Q(k) from one explicit witness.

## Prior work declared
- July 2026 Erdős Problem a Day working report (2026-07-28): liminf bound
  > 0.543448148339064 and exact Q(250)=99119, longest length 250 among
  primes <= 100000.
- Lin (2026-09-27, Lean) liminf >= 0.864289; satorunet (2026-10-06)
  liminf >= 0.9200 and exact DP to 10^9 (15952 terms).
- Howe–Huffman–Kohlmeyer–Kruer, Hexagon 2612.03252v1 (2026-12-17),
  claim a full proof q_N > N^2 (log log N)^{1/16}. Not re-proved here.
- Searches on 2026-12-25 located no Erdős Problem a Day submission and
  no December-2026 Zenodo claim for #455 (dated-search statement, not a
  priority proof). Strict "untouched" does not hold.
- OEIS checked 2026-12-25: no OEIS sequence for Q(k) located; A005115
  (minimal last term of prime arithmetic progressions) is a different
  problem. No novelty claim rests on OEIS.

## Method
Beam search (`beam455.c`, run under `nice -n 10`): sieve primes to
1.7e9, states (last prime, last gap), branch to the next 8 primes at or
after p+g, keep 1500 states per length scored by p+100g, starts include
(2,3) and sampled twin-prime pairs. Heuristic search only; the witness
itself is the certificate and is checked independently.

## Verification
`python3 verify.py` — deterministic Miller–Rabin (bases valid < 3.3e24),
gap monotonicity, length/endpoint, negative controls (mutated term and
swapped terms must fail).
`python3 alt_verify.py` — independent primality via trial division by
sieved primes up to sqrt(q) for a sample plus sympy if available, and
re-derivation of prefix bounds.
