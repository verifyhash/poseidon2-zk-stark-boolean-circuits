# Poseidon2 ZK-STARK Zero-NOT Boolean Circuits (`M31`, `KoalaBear`, `BabyBear`, `Goldilocks` — 22 Circuits, Exhaustive `2^31` S-Box Proofs)

Twenty-two verified, zero-NOT, zero-dead-gate straight-line Boolean circuits over `{AND, XOR, XNOR}` implementing the core nonlinear S-boxes (`x^d`), the `4x4` circulant external-layer matrix `M_4` (Plonky3 convention), and fused 4-word external round cores `M_4(S-box(x_0), ..., S-box(x_3))` of **Poseidon2** (Grassi, Khovratovich, and Schofnegger, AFRICACRYPT 2023 / IACR ePrint 2023/323) across four widely used ZK-STARK prime fields used in Plonky3, SP1, RISC0, Stwo, and Plonky2:

- **Mersenne-31 (`M31`, `p = 2^31 - 1`, Stwo / Circle-STARK / Plonky3):**
  - `m31_sbox5` (`x^5`): **`4,032` AND** (`min_and`) / **`4,582` AND, `AD = 40`** (`min_ad`, `GD = 108`) — **exhaustively proven over all `2,147,483,647` field elements**.
  - `m31_mds4` (`M_4`, `124 -> 124`): **`654` AND** (`min_and`) / **`1,449` AND, `AD = 10`** (`GD = 25`).
  - `m31_poseidon2_ext4` (full 4-word external round core): **`16,782` AND** / **`AD = 50`** (`GD = 133`).
- **KoalaBear (`p = 2^31 - 2^24 + 1`, Plonky3 / SP1-HyperCube):**
  - `koalabear_sbox3` (`x^3`): **`3,381` AND** (`min_and`) / **`5,846` AND, `AD = 45`** (`GD = 117`) — **exhaustively proven over all `2,130,706,433` field elements**.
  - `koalabear_mds4` (`M_4`, `124 -> 124`): **`1,022` AND** / **`AD = 13`**.
  - `koalabear_poseidon2_ext4`: **`14,546` AND** / **`AD = 58`**.
- **BabyBear (`p = 2^31 - 2^27 + 1`, RISC0 / SP1 / Plonky3):**
  - `babybear_sbox7` (`x^7`): **`6,942` AND** (`min_and`) / **`13,497` AND, `AD = 74`** (`GD = 194`) — **exhaustively proven over all `2,013,265,921` field elements**.
  - `babybear_mds4` (`M_4`, `124 -> 124`): **`1,022` AND** / **`AD = 13`**.
  - `babybear_poseidon2_ext4`: **`28,790` AND** / **`AD = 87`**.
- **Goldilocks (`p = 2^64 - 2^32 + 1`, Plonky2 / Polygon Miden / Plonky3):**
  - `goldilocks_sbox7` (`x^7`, 64-bit): **`19,236` AND** (`min_and`) / **`34,680` AND, `AD = 67`** (`GD = 171`).
  - `goldilocks_mds4` (`M_4`, `256 -> 256`): **`2,111` AND** / **`AD = 14`**.

## Complete Circuit Table (`0` NOT, `0` dead gates)

All metrics below are computed directly from `circuits/index.json`:

| Circuit | I/O Bits | `#AND` | `AD` | Total Gates | `GD` | Verification |
| --- | :---: | ---: | ---: | ---: | ---: | --- |
| `m31_sbox5_min_and` | `31 -> 31` | **`4,032`** | **`286`** | `11,833` | `837` | Exhaustive all `p` elems (`2,147,483,647` exact) |
| `m31_sbox5_min_ad` | `31 -> 31` | **`4,582`** | **`40`** | `12,706` | `108` | Exhaustive all `p` elems (`2,147,483,647` exact) |
| `m31_mds4_min_and` | `124 -> 124` | **`654`** | **`96`** | `2,403` | `287` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `m31_mds4_min_ad` | `124 -> 124` | **`1,449`** | **`10`** | `4,097` | `25` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `m31_poseidon2_ext4_min_and` | `124 -> 124` | **`16,782`** | **`382`** | `49,735` | `1,124` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `m31_poseidon2_ext4_min_ad` | `124 -> 124` | **`19,777`** | **`50`** | `54,918` | `133` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `koalabear_sbox3_min_and` | `31 -> 31` | **`3,381`** | **`309`** | `10,902` | `943` | Exhaustive all `p` elems (`2,130,706,433` exact) |
| `koalabear_sbox3_min_ad` | `31 -> 31` | **`5,846`** | **`45`** | `19,907` | `117` | Exhaustive all `p` elems (`2,130,706,433` exact) |
| `koalabear_mds4_min_and` | `124 -> 124` | **`1,022`** | **`97`** | `4,019` | `298` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `koalabear_mds4_min_ad` | `124 -> 124` | **`3,633`** | **`13`** | `9,488` | `33` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `koalabear_poseidon2_ext4_min_and` | `124 -> 124` | **`14,546`** | **`405`** | `47,709` | `1,240` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `koalabear_poseidon2_ext4_min_ad` | `124 -> 124` | **`27,017`** | **`58`** | `89,316` | `149` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `babybear_sbox7_min_and` | `31 -> 31` | **`6,942`** | **`464`** | `22,713` | `1,421` | Exhaustive all `p` elems (`2,013,265,921` exact) |
| `babybear_sbox7_min_ad` | `31 -> 31` | **`13,497`** | **`74`** | `47,771` | `194` | Exhaustive all `p` elems (`2,013,265,921` exact) |
| `babybear_mds4_min_and` | `124 -> 124` | **`1,022`** | **`97`** | `4,067` | `298` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `babybear_mds4_min_ad` | `124 -> 124` | **`3,501`** | **`13`** | `9,328` | `33` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `babybear_poseidon2_ext4_min_and` | `124 -> 124` | **`28,790`** | **`560`** | `94,945` | `1,718` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `babybear_poseidon2_ext4_min_ad` | `124 -> 124` | **`57,489`** | **`87`** | `200,610` | `226` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `goldilocks_sbox7_min_and` | `64 -> 64` | **`19,236`** | **`680`** | `63,286` | `2,061` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `goldilocks_sbox7_min_ad` | `64 -> 64` | **`34,680`** | **`67`** | `111,415` | `171` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `goldilocks_mds4_min_and` | `256 -> 256` | **`2,111`** | **`196`** | `8,008` | `595` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |
| `goldilocks_mds4_min_ad` | `256 -> 256` | **`8,196`** | **`14`** | `20,511` | `35` | 1,024 exact vecs + `min_and === min_ad` + neg-ctrl |

> **Poseidon2 `M_4` matrix & I/O convention:** The `mds4` and `poseidon2_ext4` circuits follow **Plonky3's `MDSMat4` external-layer convention**, using the `4x4` circulant matrix `M_4 = circ(2, 3, 1, 1) = [[2, 3, 1, 1], [1, 2, 3, 1], [1, 1, 2, 3], [3, 1, 1, 2]]` referenced at the start of Appendix B of Grassi et al. (IACR ePrint 2023/323) — **not** the Section 5.1 / HorizenLabs matrix `[[5, 7, 1, 3], [4, 6, 1, 1], [1, 3, 5, 7], [1, 1, 4, 6]]`. All field elements are encoded in LSB-first unsigned little-endian binary (`31` bits for M31/KoalaBear/BabyBear, `64` bits for Goldilocks) over `[0, p - 1]`. 4-word circuits concatenate `x0 || x1 || x2 || x3`.

## Constructions and Attribution

> **Scope and attribution note:** While Poseidon2 is widely implemented in software and arithmetic ZK circuits (Plonky3, SP1, RISC0, Stwo, HorizenLabs), standalone gate-level zero-NOT `{AND, XOR, XNOR}` Boolean circuits for Poseidon2 S-boxes, `M_4` layers, and external rounds over M31/KoalaBear/BabyBear/Goldilocks have not previously been published as an exhaustively verified benchmark archive. The constructions combine established binary arithmetic techniques:
> - **Symmetric Solinas & Mersenne squaring:** Standard symmetric 31-bit squarers (`C(31, 2) = 465` cross-product AND gates) and Karatsuba 64-bit squarers (`base_case = 12`) halve partial-product counts inside `x^3`, `x^5`, and `x^7` S-boxes; `x^7` uses the depth-optimal 3-stage parallel tree `x -> x^2 -> {x^3, x^4} -> x^7` (`2 sqr + 2 mul`).
> - **CSA-folded single-Sklansky Solinas reduction (`min_ad`):** Circular Wallace compression for M31 (`2^31 === 1`), direct NAF-folded carry-save Wallace compression for KoalaBear/BabyBear/Goldilocks, and parallel CSA-folded final subtractions collapse two sequential Sklansky adders per multiply into one.
> - **Integer-shared & one-shot Wallace `M_4`:** In `min_and`, `t01 = x0+x1`, `t23 = x2+x3`, `t0123 = t01+t23` are computed over `Z` and reduced mod `p` only once at the outputs; in `min_ad`, each output sums 5 shifted rows in one circular/Solinas Wallace tree (`AD = 10` for M31, `AD = 13` for KoalaBear/BabyBear, `AD = 14` for Goldilocks).
> - No claim of global gate-count or depth optimality is made.

## Exhaustive `2^31` S-Box Verification (`12,582,912,002` Evaluations)

All **6 31-bit S-box circuits (`m31_sbox5`, `koalabear_sbox3`, `babybear_sbox7`, both `min_and` & `min_ad`)** have been **exhaustively evaluated across EVERY SINGLE canonical field element `x in [0, p - 1]`** (`12,582,912,002` total evaluations, **`0` errors**, exact bit-for-bit `min_and === min_ad` hash match) via the bundled C/OpenMP verifier, and all 22 circuits are verified across 1,024 structured + random vectors with negative mutation controls via `verify_poseidon2.py`:

```bash
# 1. Fast standalone Python check (all 22 circuits, 1,024 exact vectors each, stats, filename parity, negative controls):
python3 verify_poseidon2.py
sha256sum -c SHA256SUMS

# 2. Reproduce exhaustive 2^31 proofs on all 6 31-bit S-boxes (12,582,912,002 evaluations):
gcc -O3 -march=native -fopenmp verify_exhaustive_sbox_2p31.c -o verify_exhaustive_sbox_2p31
./verify_exhaustive_sbox_2p31
```

## References

- L. Grassi, D. Khovratovich, and M. Schofnegger, *Poseidon2: A Faster Version of the Poseidon Hash Function*, AFRICACRYPT 2023 (IACR ePrint 2023/323).
- L. Grassi, D. Khovratovich, C. Rechberger, A. Roy, and M. Schofnegger, *Poseidon: A New Hash Function for Zero-Knowledge Proof Systems*, USENIX Security 2021.
- Polygon Zero / Plonky3 (`Plonky3/Plonky3`), Succinct SP1, RISC Zero, StarkWare Stwo (M31 Circle-STARK), Polygon Plonky2 (Goldilocks).
- A. Karatsuba and Y. Ofman (1962); C. S. Wallace (1964); J. Sklansky (1960).
- N. P. Smart et al., *Bristol Fashion MPC Circuits*; D. Demmler et al., *ABY*, ACM CCS 2015.

## License

MIT License — see [LICENSE](LICENSE).
