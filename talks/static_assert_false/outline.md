## Introduction

- I am a performance engineer at Zoox 
- Going to talk today about "unconventional C++"
- Typical model of how C++ works: compiler turns source code into executable
- I am interested instead in doing work at compile time
- Let's talk about various ways to perform computation at compile time
- What I hope you'll get out of this:
  - a better understanding of how individual features in C++ work
  - de-mystify 
  - an appreciation for "recreational C++"
- Test setup: clangd-trunk in editor, that's it

## Part 1: Techniques for computing at compile time

### constant expressions

```cpp
constexpr int n = 2 + 2;
```

#### Lots of std:: functions are constexpr

Example: count the number of r's in "strawberry"

```cpp
constexpr int rs = std::ranges::count("strawberry", 'r');
```

How does this work?

### constexpr functions

Example: __brainf*** interpreter__

But it didn't always used to be this easy or imperative. Let's talk about template metaprogramming...

### NTTPs, recursive templates, and std::conditional_t

lots of things can be templates: variables, functions, structs.

Example: **fibonacci using template struct with static member**

Also, we could use recursive inheritance instead

notice a pattern: recursion + conditions allows you to implement a lot of things  

Wait, but how does conditional_t work?

### Template specialization is _itself_ turing complete

(Show how to implement conditional_t)

Template specialization can effectively be abused as a way to specify the base case of a recursive template. That lets you use "whether the specialization matches or not" as the condition.

Default arguments have a hilarious interaction with this: the generic case can have a default argument which them propagates to the specialization, which looks absolutely insane.

### SFINAE

###

## Part 2: Compile-time IO

- The C Preprocessor, #ifdef on architecture flags, etc.
- CLI args through PP defines
- #error directives
- #embed directives give file input at compile time
- You can embed devices, such as stdin
- user-defined static assert messages
- static_grep, static_cat
- static_wordle (A.K.A. "how I learned when to stop talking")
- Even these slides are a compile error!

## Part 3: It's only going to get crazier
