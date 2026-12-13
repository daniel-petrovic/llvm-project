// RUN: %clang_cc1 -std=c++26 -fexperimental-contracts -ast-dump %s | FileCheck %s

template <class T> void check(T x) {
  contract_assert(x);
}

template void check(int);

// CHECK-LABEL: FunctionDecl {{.*}} check 'void (int)' explicit_instantiation_definition
// CHECK:       CompoundStmt
// CHECK-NEXT:  {{.*}}ContractAssertStmt
// CHECK-NEXT:  {{.*}}ImplicitCastExpr {{.*}} 'bool' <IntegralToBoolean>
