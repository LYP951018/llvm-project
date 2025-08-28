#include <typeinfo>

// RUN: %clang_cc1 -std=c++2c -verify %s

// expected-no-diagnostics
void typeid_capture() {
  auto ltid = [=] { typeid(x); };
  static_assert(sizeof(ltid) == sizeof(int));
}
