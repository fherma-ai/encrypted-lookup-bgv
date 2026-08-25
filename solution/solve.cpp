// The element at a secret index of a secret table, over BGV.
//
// The circuit is the LookupTable component from fairmath/polycircuit
// (Apache-2.0), vendored verbatim in polycircuit/ — the winning approach of
// the FHERMA Lookup Table challenge: the index is broadcast across the
// table's slots by a ladder of rotations, Fermat's little theorem turns
// "equals the slot number" into a mask (fast exponentiation to p-1 sends
// every nonzero difference to one), and the masked table is folded back to
// slot zero by the same ladder. Twelve rotation keys; the exponentiation
// runs modulo 786433 at this ring — the component's header records why.
// This file only adapts it to the four-function contract.
#include <utility>
#include <variant>

#include "solve.h"

#include "polycircuit/component/LookupTable/LookupTable.hpp"

void* solve_init(const fherma::Point& p, CryptoContext<DCRTPoly> cc) {
    return nullptr;
}

std::vector<Plaintext> solve_encoding(CryptoContext<DCRTPoly> cc,
                                      const fherma::Inputs& inp) {
    // The table in one packing, slot j holding element j; the index alone
    // in slot zero of its own packing — the component expects [i, 0, ...].
    std::vector<int64_t> table(inp.xs.data.begin(), inp.xs.data.end());
    std::vector<int64_t> index{ static_cast<int64_t>(inp.i) };
    return { cc->MakePackedPlaintext(table), cc->MakePackedPlaintext(index) };
}

std::vector<Ciphertext<DCRTPoly>> solve_run(
    void* state,
    CryptoContext<DCRTPoly> cc,
    const std::vector<Ciphertext<DCRTPoly>>& cts) {
    // The component's lvalue constructor takes the table by mutable
    // reference; a shared-pointer copy satisfies it without touching cts.
    auto index = cts[1];
    auto table = cts[0];
    polycircuit::LookupTable<DCRTPoly> component(cc, index, table);
    auto answer = component.evaluate();
    return { std::get<Ciphertext<DCRTPoly>>(std::move(answer)) };
}

fherma::Outputs solve_decoding(const fherma::Point& p,
                               CryptoContext<DCRTPoly> cc,
                               const std::vector<Plaintext>& pts) {
    const auto values = pts[0]->GetPackedValue();
    int64_t answer = values.empty() ? 0 : values[0];
    const auto modulus = static_cast<int64_t>(
        cc->GetCryptoParameters()->GetPlaintextModulus());
    if (answer < 0) answer += modulus;

    fherma::Outputs out;
    out.v = static_cast<uint16_t>(answer);
    return out;
}

void solve_free(void* state) {}
