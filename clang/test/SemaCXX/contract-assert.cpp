// RUN: %clang_cc1 -std=c++26 -fexperimental-contracts -fsyntax-only -verify %s

struct ExplicitBool {
  explicit operator bool() const;
};

struct NoBool {};

void direct(ExplicitBool good, NoBool bad) {
  contract_assert(good); // expected-warning {{contract assertion is ignored because evaluation is not implemented}}
  contract_assert(bad); // expected-error {{value of type 'NoBool' is not contextually convertible to 'bool'}}
}

template <class T> void check(T x) {
  contract_assert(x); // expected-warning {{contract assertion is ignored because evaluation is not implemented}}
                      // expected-error@-1 {{value of type 'NoBool' is not contextually convertible to 'bool'}}
}

template void check(int);
template void check(NoBool); // expected-note {{in instantiation of function template specialization 'check<NoBool>' requested here}}
