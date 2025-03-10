
template <auto... pack>
struct list {};

// Base case, no more letters to split
template <char... rs, char... others>
constexpr auto split_by_letter(list<> /* none remaining */, list<rs...>,
                               list<others...>) {
  return list<list<rs...>{}, list<others...>{}>{};
}

template <char first, char... remaining, char... rs, char... others>
constexpr auto split_by_letter(list<first, remaining...>, list<rs...>,
                               list<others...>)
  requires(first == 'r')
{
  return split_by_letter(list<remaining...>{}, list<rs..., first>{},
                         list<others...>{});
}

template <char first, char... remaining, char... rs, char... others>
constexpr auto split_by_letter(list<first, remaining...>, list<rs...>,
                               list<others...>)
  requires(first != 'r')
{
  return split_by_letter(list<remaining...>{}, list<rs...>{},
                         list<others..., first>{});
}

auto result =
    split_by_letter(list<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>{},
                    list<>{}, list<>{});
