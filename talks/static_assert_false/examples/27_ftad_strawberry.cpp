
template <auto... pack>
struct list {};

// Base case, no more letters to split
template <char... rs, char... others>
constexpr auto split_by_letter(list<> /* none remaining */, list<rs...>,
                               list<others...>) {
  return list<list<rs...>{}, list<others...>{}>{};
}
