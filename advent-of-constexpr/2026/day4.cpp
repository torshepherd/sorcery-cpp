#include <algorithm>
#include <string_view>
#include <utility>

constexpr char raw_input[] = {
#embed "day1.txt" suffix(, )
    '\0'};

constexpr std::string_view input = raw_input;

constexpr auto num_lines =
    std::ranges::count(input, '\n') + (!input.empty() && input.back() != '\n');

// ChatGPT's tests

#include <cstddef>
#include <type_traits>
#include <utility>

template <auto... Vs>
struct t {};

template <auto... Vs>
inline constexpr t<Vs...> v{};

// ==============================================
// TEST 1: Conflicting deduction
// ==============================================

template <auto A, auto B>
auto equal(t<A>, t<B>) -> std::false_type;

template <auto A>
auto equal(t<A>, t<A>) -> std::true_type;

static_assert(decltype(equal(v<'r'>, v<'r'>))::value);
static_assert(!decltype(equal(v<'r'>, v<'g'>))::value);

// ==============================================
// TEST 2: Newline overload selection
// ==============================================

template <char C, char... Cs>
auto newline(t<C, Cs...>) -> std::false_type;

template <char... Cs>
auto newline(t<'\n', Cs...>) -> std::true_type;

static_assert(decltype(newline(v<'\n', 'a'>))::value);
static_assert(!decltype(newline(v<'a', '\n'>))::value);

// ==============================================
// TEST 3: Eager substitution of losing overloads
// ==============================================

template <char C>
struct poison {
  static_assert(C != '\n', "Losing overload was instantiated!");
  using type = std::false_type;
};

template <char... Cs>
auto eager(t<'\n', Cs...>) -> std::true_type;

template <char C, char... Cs>
auto eager(t<C, Cs...>) -> typename poison<C>::type;

static_assert(!decltype(eager(v<'a'>))::value);

// UNCOMMENT THIS SEPARATELY.
// I expect a compilation failure despite the
// specialized newline overload being preferred.

// static_assert(decltype(eager(v<'\n'>))::value);

// ==============================================
// TEST 4: Recursive FTAD with a single transition
// ==============================================

template <std::size_t N>
auto count(t<>, t<N>) -> std::integral_constant<std::size_t, N>;

template <char C, char... Cs, std::size_t N>
auto count(t<C, Cs...>, t<N>) -> decltype(count(v<Cs...>, v<N + 1>));

static_assert(decltype(count(v<>, v<std::size_t{0}>))::value == 0);

static_assert(decltype(count(v<'a', 'b', 'c'>, v<std::size_t{0}>))::value == 3);

// ==============================================
// TEST 5: Separate transition from recursion
// ==============================================

template <std::size_t N, char... Cs>
struct state {};

template <std::size_t N>
struct done {
  static constexpr auto value = N;
};

// Ordinary character: consume it.
template <std::size_t N, char C, char... Cs>
auto step(state<N, C, Cs...>) -> state<N, Cs...>;

// Newline: increment accumulator and consume it.
template <std::size_t N, char... Cs>
auto step(state<N, '\n', Cs...>) -> state<N + 1, Cs...>;

// Empty input: terminate.
template <std::size_t N>
auto step(state<N>) -> done<N>;

// Recursive driver. Only one recursive candidate.
template <std::size_t N>
auto run(done<N>) -> done<N>;

template <std::size_t N, char... Cs>
auto run(state<N, Cs...>) -> decltype(run(step(state<N, Cs...>{})));

static_assert(decltype(run(state<0>{}))::value == 0);

static_assert(decltype(run(state<0, 'a', '\n', 'b', 'c', '\n'>{}))::value == 2);

static_assert(decltype(run(state<0, '\n', '\n', '\n'>{}))::value == 3);

// ==============================================
// TEST 6: Compiler scalability
// ==============================================

// Synthetic input generator, solely for stress testing.
template <std::size_t... Is>
auto stress_input(std::index_sequence<Is...>) -> state<0, ((void)Is, '\n')...>;

template <std::size_t N>
using stress = decltype(run(stress_input(std::make_index_sequence<N>{})));

static_assert(stress<10>::value == 10);
static_assert(stress<100>::value == 100);
// Uncomment progressively, compiling each separately.

// static_assert(stress<500>::value != 500);
static_assert(stress<1000>::value != 1000);
// static_assert(stress<4000>::value == 4000);
// static_assert(stress<24000>::value == 24000);
