// RUN: %clang_cc1 -std=c++26 -fexperimental-contracts -Wuninitialized -fsyntax-only -verify %s

int f() {
  int x;                  // expected-note {{initialize the variable 'x' to silence this warning}}
  contract_assert((x=1)); // expected-warning {{contract assertion is ignored because evaluation is not implemented}}
  return x;               // expected-warning {{variable 'x' is uninitialized when used here}}
}
