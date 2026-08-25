// GENERATED from lookup/lookup@1.0.0. Do not edit — `--update` rewrites it.
//
// The types your answer is written against, derived from the signature: one
// field per value parameter, per argument, per result. A tensor is typed,
// because the signature already settled what its elements are.
#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

namespace fherma {

template <class T>
struct Tensor {
    std::vector<int64_t> shape;
    std::vector<T> data;          // row-major

    int64_t count() const {
        int64_t total = 1;
        for (auto d : shape) total *= d;
        return total;
    }
};

struct Point {
    uint64_t N = 0;   // uint
};

struct Inputs {
    Tensor<uint16_t> xs;   // tensor<N x u16>
    uint16_t i = 0;   // u16
};

struct Outputs {
    uint16_t v = 0;   // u16
};

}  // namespace fherma

// The four functions you write are declared in solve.h.
