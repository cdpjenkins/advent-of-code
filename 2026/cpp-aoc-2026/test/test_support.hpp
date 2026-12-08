#pragma once

// Include this instead of doctest.h directly: it teaches doctest how to print
// containers, so failed CHECKs show actual values rather than {?}.

#include <format>
#include <string>
#include <vector>

#include "doctest.h"

namespace doctest {

template <typename T>
struct StringMaker<std::vector<T>> {
    static String convert(const std::vector<T>& v) {
        std::string s = "{";
        for (std::size_t i = 0; i < v.size(); ++i) {
            if (i > 0) s += ", ";
            s += StringMaker<T>::convert(v[i]).c_str();
        }
        s += "}";
        return String{s.c_str()};
    }
};

template <>
struct StringMaker<std::string> {
    static String convert(const std::string& s) {
        return String{std::format("\"{}\"", s).c_str()};
    }
};

} // namespace doctest
