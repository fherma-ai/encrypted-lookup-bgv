# Lookup over BGV — Fermat's little theorem as a mask

> **The winning approach of the FHERMA Lookup Table challenge, published as
> the LookupTable component of
> [polycircuit](https://github.com/fairmath/polycircuit) (Apache-2.0)** —
> vendored in `solution/polycircuit/`, adapted to the FHERMA kernel
> contract. Answers
> [`lookup` / `u16@1.0.0`](https://fherma.io/kernels/lookup) on the FHERMA
> kernel catalogue.

The element at a secret index of a secret table: both the 2048-entry table
and the index arrive encrypted, and A[i] comes back — without anyone, the
machine included, learning i. The index is broadcast across the table's
slots by a ladder of eleven rotations; Fermat's little theorem turns "equals
the slot number" into a 0/1 mask (fast exponentiation to p−1 sends every
nonzero difference to one and the lone zero stays zero); the masked table is
folded back to slot zero by the same ladder. Twelve rotation keys in total.

```text
kernel lookup<N: uint>(
    %xs: secret<tensor<N x u16>>,
    %i: secret<u16>,
) -> %v: secret<u16>
```

## Layout

| | |
| --- | --- |
| [`solution/`](solution/) | the measured project: `solve.cpp` (the adaptation), `polycircuit/` (the vendored component), `config.jsonc` |
| [`solution/README.md`](solution/README.md) | the contract: what is measured, what is reviewed, how to run |

The vendored component departs from the published one in two recorded ways:
plaintext temporaries are materialized (OpenFHE 1.5 takes them by lvalue
reference), and the Fermat exponent follows the modulus — the challenge ran
modulo 65537 = 2¹⁶+1 (sixteen squarings), while the platform's security
floor puts the ring at 65536, where 65537 no longer packs, so the kernel
runs modulo 786433 = 3·2¹⁸+1: a cube and eighteen squarings, same argument.

## Running it

```sh
cd solution
docker run --rm -v "$PWD":/solution -w /solution fherma/openfhe:1.5.1 \
    sh -c "cmake -B build && cmake --build build -j && ./build/solution <point-dir>"
```

## License

Apache-2.0, as published in polycircuit.
