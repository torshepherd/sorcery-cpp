<!-- center_horizontal -->
<!-- center_vertical -->

{{ ascii_art("Static     Antics", font="big") }}



main.cpp:1:1: error: static assertion failed: by Tor Shepherd
  1 | static_assert(false, "by Tor Shepherd");               
    |               ^~~~~                                    

<!-- NOTE the space at the end of the previous lines are important -->

---
<!-- center_horizontal -->
<!-- center_vertical -->

What this talk is about

* C++, entirely at compile-time



---
<!-- center_horizontal -->
<!-- center_vertical -->

What this talk is about

* C++, entirely at compile-time
* Regular programming          
  (not metaprogramming)        

---
<!-- center_horizontal -->
<!-- center_vertical -->

Goals

* De-mystify CTAD, SFINAE, packs, etc.
* Show some new C++23 features        

---
<!-- center_horizontal -->
<!-- center_vertical -->

                  ======                                          
               ============                                       
            ==================                                    
        ==========================                                
     ================================                             
  ==============.        .==============                          
=============                ============#                        
===========                    ======#####                        
=========                        =########          /$$$$         
========         ========      ###########         /$$  $$        
========       ============.##############        |__/\ $$        
=======       ==========######## ##### ###            /$$/        
=======       =======#########     #     #           /$$/         
=======       ====############## ##### ###          |__/          
========       ############ ##############                        
========         ########      ###########           /$$          
========#                        #########          |__/          
=====######                    ###########                        
=############                #############                        
  ##############-        -##############                          
     ################################                             
        ##########################                                
            ##################                                    
               ############                                       
                  ######                                          

---
<!-- center_horizontal -->
<!-- center_vertical -->

Mental model of C++


+------ Source code -------+                        +------------+
| int main() { /* ... */ } |   ->   Compiler   ->   | ELF Binary |
+--------------------------+                        +------------+


---
<!-- center_horizontal -->
<!-- center_vertical -->

Why do we like C++?



---
<!-- center_horizontal -->
<!-- center_vertical -->

Why do we like C++?

Optimizing compilers.

---
<!-- center_horizontal -->
<!-- center_vertical -->

Parsing C++


+--- Source code ---+                      +------- AST --------+
|                   |                      | Return             |
| int main() {      |   ->   Parser   ->   |   BinaryOperator + |
|   return 2 + 2;   |                      |     Literal 2      |
| }                 |                      |     Literal 2      |
+-------------------+                      +--------------------+


---
<!-- center_horizontal -->
<!-- center_vertical -->

"Constant folding"
 A.K.A "constant propagation"
 A.K.A "constant evaluation" 


+------- AST --------+                              
| Return             |        +------- AST --------+
|   BinaryOperator + |   ->   | Return             |
|     Literal 2      |        |   Literal 4        |
|     Literal 2      |        +--------------------+
+--------------------+                              


---
<!-- center_horizontal -->
<!-- center_vertical -->

Let's get into some code!

---
<!-- center_horizontal -->
<!-- center_vertical -->

{{ ascii_art("T e m p l a t e s", font="epic") }}

---
<!-- center_horizontal -->
<!-- center_vertical -->

std::conditional_t...

How does THAT work?

---
<!-- center_horizontal -->
<!-- center_vertical -->

{{ ascii_art("S F I N A E", font="Poison") }}

---
<!-- center_horizontal -->
<!-- center_vertical -->

{{ ascii_art("Packs", font="shadow") }}
{{ ascii_art("&", font="shadow") }}
{{ ascii_art("Folding", font="shadow") }}

---
<!-- center_horizontal -->
<!-- center_vertical -->

{{ ascii_art("Deduction", font="santaclara") }}

---
<!-- center_horizontal -->
<!-- center_vertical -->

Finally. CTAD.

---
<!-- center_horizontal -->
<!-- center_vertical -->

Please... no more templates...

---
<!-- center_horizontal -->
<!-- center_vertical -->

constexpr != C++!

---
<!-- center_horizontal -->
<!-- center_vertical -->

C++

* memory-unsafe       
* can do UB at runtime
* most vulnerabilities
  in the world lol    

What about constexpr?

---
<!-- center_horizontal -->
<!-- center_vertical -->

But Tor...

---
<!-- center_horizontal -->
<!-- center_vertical -->

But Tor...

these programs are not useful!

---
<!-- center_horizontal -->
<!-- center_vertical -->

      |\      _,,,---,,_    
ZZZzz /,`.-'`'    -.  ;-;;,_  
     |,4-  ) )-,_. ,\ (  `'-'
    '---''(_/--'  `-'\_)     

cat, GNU coreutils

---
<!-- center_horizontal -->
<!-- center_vertical -->

      |\      _,,,---,,_    
ZZZzz /,`.-'`'    -.  ;-;;,_  
     |,4-  ) )-,_. ,\ (  `'-'
    '---''(_/--'  `-'\_)     

cat, GNU coreutils

* command-line argument filename           
* reads the file from disk                 
* prints the contents of the file to stdout
* I use it every day                       

---
<!-- center_horizontal -->
<!-- center_vertical -->

{{ ascii_art("IO", font="big") }}

---
<!-- center_horizontal -->
<!-- center_vertical -->

