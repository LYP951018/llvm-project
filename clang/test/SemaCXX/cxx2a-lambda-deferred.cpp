// RUN: %clang_cc1 -std=c++2c -verify %s

struct Bar {};


void deferred_lambda_use_captures() {
  auto implicit_captures = [](auto a, auto b) {
    return [=](auto c) {
      if constexpr (__is_same(decltype(a), int) && __is_same(decltype(c), int)) {
        return a + b + c;
      } else {
        return float(b + c);
      }
    };
  };

  static_assert(__is_same(decltype(implicit_captures(Bar{}, 2)(3)), float));
  static_assert(__is_same(decltype(implicit_captures(1, 2)(3)), int));
}


void implicit_this_dependent() {
  class C {
    public:
    int f(int) { return 0;}
    static Bar f(const Bar*) { return {}; }

    void g() {
      auto L = [&](auto* x) {
        return [=](auto y) {
          if constexpr(__is_same(decltype(x), int*) && __is_same(decltype(y), int)) {
            return f(y);
          } else {
            return f(x);
          }
        };
      };
      int i = 0;
      Bar b{};
      auto innerInt = L(&i);
      static_assert(sizeof(innerInt) == sizeof(void*) * 2);
      auto innerBar = L(&b);
      static_assert(sizeof(innerBar) == sizeof(void*) * 2);
      static_assert(__is_same(decltype(innerInt(1)), int));
      static_assert(__is_same(decltype(innerBar(1)), Bar));
    }
  };
}


//https://godbolt.org/z/6rxa8YW7v

// template<typename... Ts>
// struct TypeList {};

// template<typename... ExpectedTs>
// void sink(auto... v) {
//   static_assert(__is_same(TypeList<ExpectedTs...>, TypeList<decltype(v)...>));
// }

// template<int>
// struct V_ {};

// template<int N>
// constexpr auto V = V_<N>{};

// void local_class_inner() {
//   auto L = []<typename T>(T x) {
//     return []<typename U>(U y) -> int {
//       struct LocalClass {
//         void Method() {
//           if constexpr (__is_same(U, int) && __is_same(T, int)) {
//             int y = T{} + 1;
//           }
//         }
//       };
//       LocalClass{}.Method();
//       return 0;
//     };
//   };
//   L(1)(1);            // ok
//   auto l1 = L(Bar{}); // ok
//   l1(1);              // ok
// }

// void variadic_params() {
//   auto L =
//       [&]<typename... T>(T... x) {
//         return [=]<typename... ExpectedTs, typename U>(U y) {
//           if constexpr (sizeof...(T) > 2 && __is_same(U, int)) {
//             auto z = x...[2] + y;
//             sink<ExpectedTs...>(x..., y);
//           } else {
//             sink<ExpectedTs...>(x..., y);
//           }
//         };
//       };
//   auto L0 = L(V<0>, V<1>); // ok
//   L0.template operator()<V_<0>, V_<1>, int>(0); // ok
//   // L(V<0>, V<1>, V<2>)(0); // failed
// }

// void dependent_inner_lambda() {
//   auto L = [&](auto x) {
//     return [=](decltype(x) y) {
//       return [=](auto z) {
//         if constexpr (__is_same(decltype(x), int) &&
//                       __is_same(decltype(z), int)) {
//           return x + y;
//         }
//       };
//     };
//   };
//   L(0)(1);           // ok
//   L(V<0>)(V<0>)(0);           // ok
// }



// void implicit_this_nondependent() {
//   class C {
//     void f(int) {}
//     static void f(double) {}

//     void g() {
//       auto L = [&](auto x) {
//         return [=](auto y) {
//           if constexpr(__is_same(decltype(x), int)) {
//             f(x + y);
//           }
//         };
//       };
//       L(0)(1);
//     }
//   };
// }

// void lambda_in_constexpr_if() {
//   int outer = 1;
//     auto L = [=]<typename T>(T x) {
//       return [=]<typename U>(U y) {
//         if constexpr (__is_same(T, int) && __is_same(U, int)) {
//           return [&](T z, decltype(y), auto w) {
//             return [&](auto a) {
//               if constexpr (__is_same(decltype(a), int)) {
//                 return x + y + z + w + a + outer;
//             }
//           };
//         };
//       };
//     };
//     };
//     L(0)(1)(2, 3, 4)(5);
// }

// void init_capture() {
//   auto L = [](auto... x) {
//     return [x...](auto... y) {
//       return [... w = y, x...]<typename... ExpectedTs>(auto... z) {
//         if constexpr (sizeof...(x) > 2 && sizeof...(y) > 3 &&
//                       sizeof...(z) > 0) {
//           auto x2 = x...[2];
//           using y3 = __type_pack_element<3, decltype(y)...>;
//           auto z1 = z...[0];
//           sink<ExpectedTs...>(x..., w..., z...);
//         } else {
//           sink<ExpectedTs...>(x..., w..., z...);
//         }
//       };
//     };
//   };
//   auto L0 = L(V<0>, V<1>, V<2>)(V<3>, V<4>, V<5>, V<7>);
//   L0.template operator()<V_<0>, V_<1>, V_<2>, V_<3>, V_<4>, V_<5>, V_<7>,
//                          V_<8>>(V<8>);                          // ok
//   L(V<0>)(V<1>).template operator()<V_<0>, V_<1>, V_<2>>(V<2>); // ok
// }
