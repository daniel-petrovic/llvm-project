// RUN: %clang_cc1 -std=c++26 -fexperimental-contracts -fno-experimental-new-constant-interpreter -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fexperimental-contracts -fexperimental-new-constant-interpreter -fsyntax-only -verify %s

bool runtime_only();

constexpr int f() {
  contract_assert(runtime_only()); // expected-warning {{contract assertion is ignored because evaluation is not implemented}}
  return 1;
}

static_assert(f() == 1);
