# Binary Chvátal–Sankoff Upper Bound ($C_{31a} < 0.816743519061080$)

Sonny (`GoCheckYourself.org`) · 28 December 2026 · Unrefereed

A strict upper bound on the binary Chvátal–Sankoff constant $\gamma_2 = C_{31a}$:

$$
C_{31a} < \frac{816743519061080}{10^{15}} = 0.816743519061080^*
$$

This improves on Jiarui Xu's signed-potential bound `[Xu2026-31a-signed]` ($< 0.81674708517119^*$) by $> 3.5661 \times 10^{-6}$ (and improves on the preceding uniform-rescaling bound `0.816746373389156*` by $> 2.8543 \times 10^{-6}$). Ten deterministic damped integer residual sweeps (five at `origin.txt`, five at `middle.txt`) starting from `signed.i64` (regenerated from Xu's public seed `c81675.i32`) produce the final width-eight signed table (`66,394,558` keys, `2,124,625,856` bytes, SHA-256 `b392e78693f119333c89640b34d76285f2c4908742faf2e49e7cb11d9c12daf6`), paired with jointly optimized `y` and `256` unrestricted history prices in `prices.txt` (scale `10^16`, no reciprocity rule $Z(v,0)Z(v,1)=1$).

Two integer C++17 checkers verify the witness with zero floating-point arithmetic: `relative.cpp` (`531,221,232` swap-reduced tests at scale `10^19`, `min gap = 5835200165687232480`, `bad = 0`) and `ordered.cpp` (`1,062,312,928` outward-rounded signed 128-bit ordered inequalities at scale `10^18`, `0` tight), plus excessive-price negative controls rejected by both. Two exact integer logarithm series (`atanh` and $-\log(1 - v)$) bracket the quotient strictly below `0.816743519061080`. See [PROOF.md](PROOF.md). Marked `*` pending independent third-party replay.

## Verification and replay

Requirements: little-endian 64-bit Linux, Python 3.11+, `g++` (C++17 with `__int128_t` and OpenMP), `>= 8 GiB` available RAM, and `>= 8 GiB` free disk beyond the input. Download Xu's public `1,062,312,928`-byte seed [`c81675.i32`](https://github.com/kryptonite309/binary-lcs-signed-potentials/releases/download/v1.0/c81675.i32) (SHA-256 `f7dcdd058d05567103877775874323b407bc53628e79f2d6c57f0f44681a2dd0`).

```sh
# 1. Verify repository digests and exact rational log enclosures (no seed needed)
sha256sum --strict -c SHA256SUMS.txt
python3 -B -I -S -O -W error verify.py --summary

# 2. Full regeneration and dual integer replay (~1:08 wall, ~5.2 GiB peak RSS at 16 threads)
OMP_NUM_THREADS=16 python3 -B -I -S -O -W error verify.py /path/to/c81675.i32
```

The output matches [replay.log](replay.log) line-for-line. Temporary witness files are deleted when `verify.py` exits.

## Provenance and disclosures

Credits, upstream commit SHAs, and checksums are listed in [SOURCES.md](SOURCES.md). Prepared using the GCY Standard AI-enabled workflow under Sonny's direction (GoCheckYourself.org); Sonny reviewed the claims, references, checksums, and verification outputs and takes responsibility for the submission.
