// RUN: %clang -std=c++26 -fexperimental-contracts -fsyntax-only -Xclang -verify=enabled -DTEST_CONTRACTS %s
// RUN: %clang -std=c++26 -fsyntax-only -Xclang -verify=disabled %s

#ifdef TEST_CONTRACTS

void valid() {
  contract_assert(true); // enabled-warning {{contract assertion is ignored because evaluation is not implemented}}
}

void missing_semicolon() {
  contract_assert(true) // enabled-warning {{contract assertion is ignored because evaluation is not implemented}}
                        // enabled-error@-1 {{expected ';' after contract_assert statement}}
}

void malformed_predicate() {
  contract_assert(1 + ); // enabled-error {{expected expression}}
}

#else
// disabled-no-diagnostics
void contract_assert(bool);

void ordinary_call() {
  contract_assert(true);
}
#endif
