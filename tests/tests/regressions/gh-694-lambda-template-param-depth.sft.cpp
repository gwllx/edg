//type:fp
//options:--c++20:--c++20 --g++ --gnu_version=150200:--c++20 --clang --clang_version=220100:--ms_c++20 --microsoft_version 1950

// A generic lambda in a concept definition, a requires-clause, a trailing
// return type, or a template parameter default argument is scanned in the
// enclosing template's declaration scope, with no instantiation scope.  Its
// template parameters were given the same nesting depth as those of the
// enclosing template, so substituting the enclosing template's arguments
// into the lambda also replaced the lambda's own parameters.  That made
// valid code fail and, when a lambda parameter's position was past the end
// of the enclosing template's parameter list, crashed.

// The lambda's parameters are at positions 1 and 2; P has one parameter.
template <typename T>
concept P = requires(T t) { []<typename E, typename F>(E, F) {}(t, 1.0); };
static_assert(P<int>);

// The lambda's parameter would be replaced by the concept's A (void).
template <typename A, typename T>
concept C1 = requires(T t) { [](auto x) -> decltype(x) { return x; }(t); };
static_assert(C1<void, int>);

template <typename A, typename T>
concept C2 = requires(T t) { []<typename E>(E x) -> E { return x; }(t); };
static_assert(C2<void, int>);

template <typename A, typename T>
  requires requires(T t) { [](auto x) -> decltype(x) { return x; }(t); }
constexpr int f(A *, T) { return 1; }
static_assert(f((void *)0, 1) == 1);

template <typename A, typename T>
auto g1(A *, T t) -> decltype([](auto x) -> decltype(x) { return x; }(t)) {
  return t;
}
int i1 = g1((void *)0, 1);

template <typename A, typename T>
auto g2(A *, T t) -> decltype([]<typename E>(E x) -> E { return x; }(t)) {
  return t;
}
int i2 = g2((void *)0, 1);

template <typename A, typename T,
          typename R = decltype([](auto x) -> decltype(x) { return x; }(T()))>
R h() { return R(); }
int i3 = h<void, int>();
