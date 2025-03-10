# Disconnected sections

## List of ways to compute at compile time

- constexpr variables
- constexpr functions
- NTTPs, recursive templates, and std::conditional_t
- template specialization
- SFINAE
- Concepts and requires
    - Wordle using concepts
- Packs and expansion
- Fold expressions
    - Sequenced vs unsequenced folding
- Deduction magic
    - Necessary parts: template<auto> as_type {};
    - Merge sort with only CTAD guides themselves

## ANSI escape sequences in static assertion failure messages

- Using escape sequences in static assertion failure messages works only on GCC, not clang:

```cpp
static_assert(false, "\x1b[31mThis is red\x1b[0m");
```

- This gave me an idea: can we make constexpr wordle look just like the original?
- (Show off fancy wordle)
- I wanted to be able to use this in clang as well, so I asked:
- https://github.com/llvm/llvm-project/issues/124985
- The response: oops, looks like a gcc bug... let's fix it there!
- Dang

## Constexpr is *not* the same language as C++

- C++ is memory-unsafe. What does this mean?
- A few things. For example, if you have a pointer in C++, you can inspect and manipulate the *value* of the address itself. So you can read memory relative to that pointer. If you read out of bounds, whoops!
- But in constexpr-land, you can't do that. If you have a pointer in part of an array, for instance, and you attempt to read out of bounds, you'll get a compile error.
- Wait. How is this possible? How does the compiler know that you're not reading out of bounds?
- (small dive into how constexpr parsing works in Clang)
- Now... what if we could *detect* when this happens?
- Well, both GCC and Clang have a "is this a constant expression" check called __builtin_constant_p
- It turns out we can use this _to iterate over the elements of an array without knowing the size or end of the array_
- We can also use this instead of < to check if one number is less than another
- Putting it together, we can write a constexpr "is_sorted" function that checks if an array is sorted with no comparisons and no bounds checks
- In other words, constexpr is a different language than C++

## Compile-time IO

- What do we have so far: we can perform arbitrary computation at compile time
- What makes a program interesting? IO.
- We'll come back to this later, but for now, let's just talk about how we can do the most basic form of IO at compile time: printing to the terminal.
- As far as I can tell, C89 added #error directives, but they're not very useful because they're not dynamic.
- 


- So let's talk about compile-time IO.
- The C Preprocessor, #ifdef on architecture flags, etc.
    - This gives us CLI args through PP defines
- error directives
    - Not very useful because they're not dynamic
- include directives give file input at compile time, but raw pasting of them - what we really need is to get files in *as strings*
- C23 gives us a lovely new feature: embed directives
- Now we can *read files at compile time*
- What does this give us?
- Basic example: static_cat


# Outline

## Intro

- I am a performance engineer at Zoox 
- Going to talk today about "unconventional computation in C++ without ever reaching runtime"
- Not a talk about "metaprogramming" - I am interested in *regular* programming
- I hope to show you:
    - de-mystify things like class-template-argument-deduction, SFINAE
    - show some neat new features in C++23 and C23
- Test setup: clangd-trunk in editor, that's it

- In a sense, it's not even a talk about C++. It's a talk about the dozen-or-so mini-languages hidden within C++.

## Mental model

- Typical model of how C++ works: compiler turns source code into executable

╭────── Source code ───────╮                ╭────────────╮
│ int main() { /* ... */ } │ ─► Compiler ─► │ ELF Binary │
╰──────────────────────────╯                ╰────────────╯

- Why do people use C++ in 2025? Because of optimizing compilers.
- So when you write this code:

╭─── Source code ───╮    ╭─────── AST ────────╮
│                   │    │ Return             │
│ int main() {      │    │   BinaryOperator + │
│   return 2 + 2;   │ ─► │     Literal 2      │
│ }                 │    │     Literal 2      │
╰───────────────────╯    ╰────────────────────╯

- The compiler can perform something called "constant folding" to simplify the AST.

╭─────── AST ────────╮                          
│ Return             │    ╭─────── AST ────────╮
│   BinaryOperator + │ ─► │ Return             │
│     Literal 2      │    │   Literal 4        │
│     Literal 2      │    ╰────────────────────╯
╰────────────────────╯                          


## Constant expressions

- In C++11, we added a new keyword that gives stronger guarantees to make this happen:

```cpp
constexpr int n = 2 + 2;
```

Since then, lots of things have been made able to produce these "constant expressions". This means that we can implement simple programs like this:

```cpp
constexpr int rs = std::ranges::count("strawberry", 'r');
```

At this point, I want to show my test setup. I'm not actually using a compiler! If we open this file in a text editor with "clangd" installed, we can hover over this to see the constant expression's value:

(open vscode)

This works because clangd
- calls clang's AST-parser
- evalutes the AST, including constant expressions
- sends results back to vscode

Ok, so how come we can use std::ranges::count to produce a constant expression?

## Constexpr functions

Constexpr keyword has another use: if you put it in front of a function, the function "can be used in a constexpr context".

Constexpr functions are extremely powerful, because it feels just like regular C++:

(constexpr calculator from string)

But this isn't why constant expressions were added. They were added to support a much hairier part of C++: Template metaprogramming.

## NTTPs, recursive templates, and std::conditional_t

Like before, we're working backwards historically. Let's start with NTTPs (non-type template parameters) and try to write a template that counts the number of "r"s in "strawberry".

```cpp
constexpr auto word = "strawberry";

template <char letter, int i = 0, int count = 0>
struct count_letter {
    static constexpr int value = // ...
};

constexpr int count_strawberry = count_letter<'r'>::value;
```

We need a way to loop over the letters in the word. We can do this using recursion:

```cpp
constexpr auto word = "strawberry";

template <char letter, int i = 0, int count = 0>
struct count_letter {
    static constexpr int value = word[i] == '\0'
        ? count
        : word[i] == letter
            ? count_letter<letter, i + 1, count + 1>::value
            : count_letter<letter, i + 1, count>::value;
};

constexpr int count_strawberry = count_letter<'r'>::value;
```

(open vscode)

This doesn't work! If we scroll through the error, we see that it's infinitely recursively instantiating the template. This is because template instantiation is performed regardless of the value of the condition. Instead, we need to prevent instantiation from going further in the base case of the recursion. To do this, we first have to "lift" the value to type-land:

```cpp
template <auto v>
struct constant {
    static constexpr auto value = v;
};
```

This is available usually as `std::integral_constant`, but it's too wordy for me, so I like this better

```cpp
constexpr auto word = "strawberry";

template <char letter, int i = 0, int count = 0>
struct count_letter {
  static constexpr int value = std::conditional_t<
      (word[i] == '\0'),
      // if true:
      constant<count>,
      // else:
      count_letter<letter, i + 1, count + (word[i] == letter ? 1 : 0)>>::value;
};

constexpr int count_strawberry = count_letter<'r'>::value;
```

By the way, we can actually do this with recursive inheritance:

```cpp
constexpr auto word = "strawberry";

template <char letter, int i = 0, int count = 0>
struct count_letter
    : std::conditional_t<
          (word[i] == '\0'),
          // if true:
          constant<count>,
          // else:
          count_letter<letter, i + 1, count + (word[i] == letter ? 1 : 0)>> {};

constexpr int count_strawberry = count_letter<'r'>::value;
```

But we've just kicked the can down the road. How does conditional_t work?

## Template specialization is _itself_ a language

Here's how conditional_t works:

```cpp
template <bool B, typename IfTrue, typename Else>
struct conditional {
    using type = IfTrue;
};

template <typename IfTrue, typename Else>
struct conditional<false, IfTrue, Else> {
    using type = Else;
};

template <bool B, typename IfTrue, typename Else>
using conditional_t = typename conditional<B, IfTrue, Else>::type;
```

This is called "template specialization". It's a mechanism the compiler uses to look up different versions of a template based on the template arguments. It's kind of like overloading, but for templates.

This turns out to provide us with a way to implement conditional logic. Let's rewrite counting the number of "r"s in "strawberry" using template specialization:

We begin with the general case (any letter):

```cpp
constexpr auto word = "strawberry";

template <int i = 0, int count = 0, char current_letter = word[i]>
constexpr int count_rs = count_rs<i + 1, count>;
```

Now we handle the null terminator:

```cpp
constexpr auto word = "strawberry";

template <int i = 0, int count = 0, char current_letter = word[i]>
constexpr int count_rs = count_rs<i + 1, count>;

template <int i, int count>
constexpr int count_rs<i, count, '\0'> = count;
```
Now we handle the "r" case:

```cpp

constexpr auto word = "strawberry";

template <int i = 0, int count = 0, char current_letter = word[i]>
constexpr int count_rs = count_rs<i + 1, count>;

template <int i, int count>
constexpr int count_rs<i, count, '\0'> = count;

template <int i, int count>
constexpr int count_rs<i, count, 'r'> = count_rs<i + 1, count + 1>;

constexpr int count_strawberry = count_rs<>;
```

This looks so silly. Notice especially the fact that the default template argument of current_letter is set by the main template and then magically propagates to the specializations. I'll be honest, I don't know why this works. I think it's because the compiler is smart enough to figure out that the default argument is the same for all specializations, and so it can just use the same value for all of them.

## SFINAE

The main limiting factor with template specialization is that it specifically pattern-matches on exact values of template arguments. This means that we can't use it to implement things like "if this is a pointer, then do this, otherwise do that". We can do this with SFINAE.

SFINAE is the second-worst-named feature in C++, after RAII. But it is pretty simple: for a very specific set of errors that are *dependent on a template parameter*, C++ compilers will happily be like "anyway," and pretend the template simply doesn't exist. For example:

```cpp
template <typename T, typename Unused = decltype(T{}.size())>
constexpr bool has_size_method(int) {
  return true;
}

template <typename> constexpr bool has_size_method(float) { return false; }

static_assert(has_size_method<std::string>(0));
static_assert(!has_size_method<int>(0));
```

You can also do SFINAE in the return type of a function, which looks really funny with implicit templates:

```cpp
template <auto v>
struct constant {
  static constexpr auto value = v;
};

constexpr auto fibonacci(auto n, int (*)[2 - n.value] = nullptr) {
  return n;
}
```

Reminder that constant is just a way to make a value into a unique type. What does this do? It forces a substitution failure if 2 - n.value is less than 1, because then we're 'forming a pointer to an array of size zero or less'! In other words, this is the base case of the fibonacci sequence - if we pass constant<1> or constant<0>, we'll get back itself. If we pass constant<2>, we get a substitution failure.

Then we can just say "if the value is greater than 1, let's form a pointer to an array of positive size in a different function":

```cpp
template <auto v> struct constant {
  static constexpr auto value = v;
};

constexpr auto fibonacci(auto n, int (*)[2 - n.value] = nullptr) {
  return n;
}

constexpr auto fibonacci(auto n, int (*)[n.value - 1] = nullptr) {
  return constant<fibonacci(constant<n.value - 1>()).value +
                  fibonacci(constant<n.value - 2>()).value>();
}

static_assert(fibonacci(constant<15>{}).value == 610);
```

By C++20 we had tired of how insane this feels, so we added Concepts and requires to the language.

Requires and concepts make this look so much more reasonable: 

```cpp
constexpr auto fibonacci(auto n)
  requires(n.value > 1)
{
  return constant<fibonacci(constant<n.value - 1>()).value +
                  fibonacci(constant<n.value - 2>()).value>();
}

constexpr auto fibonacci(auto n)
  requires(n.value < 2)
{
  return n;
}

static_assert(fibonacci(constant<15>{}).value == 610);
```

It basically does the same thing, but with a nice syntax. Unfortunately it's not super useful on its own because concepts are strictly boolean values, so they don't add anything that we don't already have.

One thing that would be really useful is if we could have the equivalent of std::vector at compile time.

<!-- By the way, all of these techniques are effectively Functional Programming techniques, since there's no statefulness at compile time. -->

## Packs

This is basically what packs let us do: "I have a bunch of values or types, and the exact list is known at instantiation time".

Going back to counting r's, we can do this with a pack:

```cpp
template <char... letters>
constexpr int count_rs() {
    // ?
}
```

This is a pack of characters. We want to recursively call count_rs. To do this, we need two overloads: one for just one parameter, and one for 2+ parameters.

```cpp
template <char first> constexpr int count_rs() {
  return (first == 'r' ? 1 : 0);
}

template <char first, char second, char... letters> constexpr int count_rs() {
  return count_rs<first>() + count_rs<second, letters...>();
}

constexpr int number_of_rs =
    count_rs<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>();
```

But the more interesting thing about packs is that they bring a concept from the functional programming world: "folding". Now we can finally move on from recursion to iteration in template-land:

```cpp

template <char... letters>
constexpr int count_rs = ((letters == 'r' ? 1 : 0) + ...);

constexpr int number_of_rs =
    count_rs<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>;
```

(TODO: sequenced vs unsequenced folding)

## Deduction magic

Ok, but there's a problem - we can only have one pack at a time per template. So how do we get multiple packs?

The answer is "deduction". Deduction is perhaps the strangest way of programming in C++. Here's how you might have encountered it before:

```cpp
template <typename T>
void f(std::vector<T> v) {
    // ...
}

f(std::vector<int>{1, 2, 3}); // the same as f<int>(std::vector<int>{1, 2, 3});
```

However, we're not interested in normal usage. We can use deduction to deduce packs. First let's make a "pack list" type

```cpp
template <auto... pack>
struct list {};
```

This is a list of constant expression values. Note that I didn't add any ways to get the constants back out of the list! The struct is empty and has no members.

```cpp
template <auto... pack>
constexpr auto sum(list<pack...>) {
  return (pack + ...);
}

static_assert(sum(list<1, 2, 3>{}) == 6);
```

Note that there's no variable names lol. We don't even use the parameter, it's just used for deduction.

This lets us keep track of multiple packs at once, for one, so we can split 'strawberry' by letters:

First, lets define the base case:

```cpp
// No more letters to split
template <char... rs, char... others>
constexpr auto split_by_letter(list<> none_remaining, list<rs...>, list<others...>) {
  return list<list<rs...>{}, list<others...>{}>{};
}
```

Then we can define the recursive case:

```cpp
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
```

Ok. We just need two more pieces of the puzzle:

```cpp
template <auto... pack>
struct list {
    // Pack sizeof:
    sizeof...(pack);

    // Get the nth element of the pack:
    pack...[n];
};
```

Now we can talk about perhaps the most cursed programming technique in C++: CTAD.

### CTAD

In C++17, we realized that it would be super convenient if we had the same deduction feature but for classes. This is called "class template argument deduction". For example,

```cpp

std::vector v{1, 2, 3}; // v is a std::vector<int>

```

This simplifies code and is generally a nice feature. But unfortunately, it doesn't *always* work automatically, because under the hood there is a two-step dance happening:

```cpp
template <typename T>
struct my_vector {
  // We can easily deduce Iter, but how do we deduce T?
  template <typename Iter>
  my_vector(Iter begin, Iter end);
};

void foo() {
  std::vector<int> v{1, 2, 3};
  my_vector v2{v.begin(), v.end()}; // Error
}
```

For this, we had to invent a fantastically confusing syntax:

```cpp
template <typename T> struct my_vector {
  template <typename Iter> my_vector(Iter begin, Iter end);
};

template <typename Iter>
my_vector(Iter begin, Iter end) -> my_vector<decltype(*(Iter{}))>;

void foo() {
  std::vector<int> v{1, 2, 3};
  my_vector v2{v.begin(), v.end()};
}
```

Deduction guides are

- templates
- all template parameters must be deduced
- must be of a constructor that is declared/defined in the class
- the right side is the class itself, and must be fully-specialized, dependent on the deduced template parameters
- can also, like, not be a template at all...

The template parameters on the right side of a deduction guide are just constant expressions. This means that you can request other CTAD to occur, including recursively. Also, it participates in overload resolution.

Between those two things, CTAD guides are turing-complete. Let's implement "count r's" using CTAD guides:

We begin with this goofy thing, which I call a "stub" struct:

```cpp
template <int result>
struct CountRs {
  CountRs(auto);
  static constexpr int value = result;
};
```

A few interesting things about this:
- it has a constructor that takes any argument. We will deduce this later
- it has a static member called `value` that is initialized to whatever the constructor returns

Next we define the base case: empty list:

```cpp
template <int result>
struct CountRs {
  CountRs(auto);
  static constexpr int value = result;
};

CountRs(list<>) -> CountRs<0>;

```


```cpp
template <int result>
struct CountRs {
  CountRs(auto);
  static constexpr int value = result;
};

CountRs(list<>) -> CountRs<0>;

template <char first, char... rest>
  requires(first == 'r')
CountRs(list<first, rest...>) -> CountRs<CountRs(list<rest...>{}).value + 1>;

template <char first, char... rest>
  requires(first != 'r')
CountRs(list<first, rest...>) -> CountRs<CountRs(list<rest...>{}).value>;

auto count_rs =
    CountRs(list<'s', 't', 'r', 'a', 'w', 'b', 'e', 'r', 'r', 'y'>{}).value;

```

I think my favorite part of this is that when you hover over the "count_rs" variable, you get a tooltip that lists the entire "call stack" of the deduction guides. Super weird! I have no clue why clangd does this.

## Constexpr is *not* the same language as C++

Phew. I think we need to leave template-land. Let's get back to constexpr.

Constexpr is very convenient because it reads like C++.

But don't be fooled! It is not the same language as C++!

Here's my proof:

- In regular C++, you can inspect the address of a variable, as well as slide that address around.
- We inherited this from C; it's the source of most security vulnerabilities in the world lol. Why?
- Because when you dereferece a pointer at runtime in C++, the compiler compiles that textual source code into a memory read.
- Unlike a language like Python, there are no checks within the language. The only check is from the operating system to make sure you don't read memory that isn't mapped into your process. But you could very well read other variables in your process.
- What if we try to do this in constexpr?

```cpp
constexpr const char array[] = "hello";
constexpr char off_the_end = array[100]; // error
```

We get a compile error... "must be initialized by a constant expression". This makes sense, because the C++ standard says "no UB in constexpr". Now, there's no way in standard C++ to *condition* based on "would it be a constant expression to do this?", but there's a compiler extension that does just that:

```cpp
constexpr int nonnegative[INT_MAX] = {};

static_assert(__builtin_constant_p(nonnegative[0]));
static_assert(!__builtin_constant_p(nonnegative[-1]));
```

For example, we can use this to implement less than:

```cpp

constexpr bool less_than(int a, int b) {
  return __builtin_constant_p(nonnegative[b - a]);
}

static_assert(less_than(3, 5));
```

And the craziest thing is that we can use this to check the end condition of a loop:

```cpp
consteval auto count_rs(auto *begin) -> bool {
  int count = 0;
  for (; __builtin_constant_p(*begin); ++begin)
    if (*begin == 'r')
      ++count;

  return count;
}
```
This is a function that loops over an array *without* knowing the end condition... it just leaves it up to the compiler

Putting it together, we can implement is_sorted with no comparisons and no bounds checks:

```cpp
consteval auto is_sorted(auto *begin) -> bool {
  for (auto *left = begin++; __builtin_constant_p(*begin); ++begin, ++left)
    if (__builtin_constant_p(nonnegative[*left - *begin]))
      return false;

  return true;
}
```

## Compile-time IO

What do we have so far: we can perform arbitrary computation at compile time
What makes a program interesting? IO.

Take 'cat' as an example:

- Reads a command line argument of which file to read
- Reads the file from disk
- Prints the contents of the file to stdout

It does almost no actual computation, yet it's something I use almost every day.

First: command-line arguments. C has always had "preprocessor defines".

```cpp
// clang -DFILENAME="hello.txt"

#ifndef FILENAME
// Error handling
#else
// Read the file
// Print the contents of the file to stdout
#endif
```
# clang-custom -Wno-c23-extensions -std=c++2c examples/42_pp_defines.cpp -DFILENAME="\"examples/42_pp_defines.cpp\""

Next, we need to read the file. Unfortunately, there was no way to do this at compile time until C23. Now we can do this:

```cpp
// clang -DFILENAME="hello.txt"

#ifndef FILENAME
// Error handling
#else
constexpr const char contents[] = {
#embed FILENAME // Expands to 0xFF, 0xEE, 0xAD, 0xBE, 0xEF, 0x00 etc
};
// Print the contents of the file to stdout
#endif
```

Preprocessor embed is technically not in C++ yet, so you have to compile with -Wno-c23-extensions to silence the warning.

Now, how do we print to stdout? One way is with preprocessor error directives:

```cpp
// clang -DFILENAME="hello.txt"

#ifndef FILENAME
// Error handling
#error No FILENAME provided!
#else
// Read the file
constexpr const char contents[] = {
#embed FILENAME // Expands to 0xFF, 0xEE, 0xAD, 0xBE, 0xEF, 0x00 etc
};
// Print the contents of the file to stdout
#endif
```

But this isn't dynamic, so we can't use this to print contents :/

However, there's more ways to generate errors in C++:

```cpp
// clang -DFILENAME="hello.txt"

#ifndef FILENAME
// Error handling
static_assert(false, "No FILENAME provided!");
#else
// Read the file
constexpr const char contents[] = {
#embed FILENAME // Expands to 0xFF, 0xEE, 0xAD, 0xBE, 0xEF, 0x00 etc
};
// Print the contents of the file to stdout
#endif
```

Until C++23, this had a similar problem - the string literal in the static assert had to be "an unevaluated string literal". This meant that we couldn't use a constant expression. But C++23 added "P2741R3: user-generated static_assert messages".

```cpp
// clang -DFILENAME="hello.txt"

#ifndef FILENAME
// Error handling
static_assert(false, "No FILENAME provided!");
#else
// Read the file
constexpr const char contents[] = {
#embed FILENAME // Expands to raw characters
                // 0xFF, 0xEE, 0xAD, 0xBE, 0xEF, 0x00 etc
};
constexpr std::string_view contents_view{contents, sizeof(contents)};
// Print the contents of the file to stdout
static_assert(false, contents_view);
#endif
```

Then if we run: clang-custom -Wno-c23-extensions -std=c++2c talks/constant-expressionism/examples/builtin_constant_p/1.cpp -DFILENAME="\"talks/constant-expressionism/examples/builtin_constant_p/1.cpp\"" we get it to print itself

strace ps

(talk about procfiles)

Now that the genie is out of the bottle, we can do even sillier things. If we bring in Hana Dusikova's "compile-time-regular-expressions" library as well as the "fmt" library, we can implement grep as a compile error

This works on both clang and gcc, but gcc has two additional features that make this even more hilarious

For one, GCC allows ANSI escape sequences in static assertion failure messages. This means that we can implement wordle as a compile error, but with fancy formatting:

gcc-14.2 antics/static_wordle.cpp -std=c++2c -fno-diagnostics-show-caret -fno-diagnostics-show-line-numbers -DGUESS="\"CRANE HOUSE THERE CHECK ROOTS ROBOT\""

I actually brought this up in llvm issues hoping that this was a bug in clang... and they tagged a GCC dev, who confirmed it's actually a bug in gcc. So if this fun feature goes away, it's my fault unfortunately.

GCC also allows you to embed devices, such as /dev/random, or even stdin... but it's a little weird. You can only interleave embed with other preprocessor directives, so you can't really go back and forth with the user very easily.

```cpp
#error Hi
#embed "/dev/stdin" limit(1)
#error Bye
```

gcc-14.2 talks/constant-expressionism/examples/embed_stdin.cpp  -fno-diagnostics-show-caret -fno-diagnostics-show-line-numbers

Personally I think we should probably remove this... it just seems too bizarre that we can pause the preprocessor until users flush stdin.

Other things you can't do. You can't embed procfiles unfortunately in either clang or gcc. But you _can_ detect whether they exist! So we can't implement task manager or ps, but we can list the running PIDs:

detect_procfiles.cpp

## Conclusion

Where does this leave us? Things are only going to get crazier with reflection, constexpr exceptions, constexpr print, all sorts of stuff coming in C++26 and beyond.

Hopefully you've learned something about some of these weird features in C++, but I want you to come out of this with more questions than answers. C++ is a fun, strange language with lots of weird corners. The best way to learn them is to mess with them and try to break things. Next time you use one of these C++ features, or aren't quite sure what something does, consider writing wordle using it.

Btw, these slides are themselves a compile error.