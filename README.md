*This activity has been created as part of the 42 curriculum by plenders.*

# Description

This work which consisted in replicating "printf" was an opportunity to discover variadic functions and the manipulation of va_list, va_arg, va_start & va_end. 

ft_printf.h is the header for a library (libftprintf.a) of functions dedicated to printing. It contains the prototypes of a set of functions that allow replicating the printf function of the stdio.h library for the following conversion cases : cspdiuxX%. 

In the rest of this document, I call these 9 specific characters 'symbols'.  


3 sets of functions:  

(a) ft_printf  
This function accepts any type of format containing any of the above symbols, in any number and any order.  
It is the entry point which delegates to other function the handling of each specific case, as well as the incrementation to nbrchar (the number of ).  
It prints using other functions which, ultimately, use the write function (from <unistd.h>), and returns the total number of character printed in total, or -1 if any call to write failed to produce its expected result.  

(b) ft_printf_* where * is any symbol
They are executed if called by ft_triage which happens each time ft_printf reads their corresponding symbol in format. They then execute their specific print functions by calling various basic building block functions.

(c) basic building block functions  
Some are systematically used, such as ft_printf_bb and ft_printsuccess which handle the writing of a single character and the test, triggering the return of -1 all the way to printf if the call to write has failed. Other functions deal with printing % when %% is found in format, with operating base conversion for numbers, with creating a loop allowing to print a string of character as a succession of printing single characters or other ancillary functions 

# Instructions

## Using libftprintf

Provided the library libftprintf.a is kept up to date, any programor file can use it adding "-L. -lftprintf" at the end of the compile command   
Details : "-lftprintf" tells the compiler to look for libftprintf.a, which has been created at the root, so use "-L." if you're in the same directory as the library (or use -I option if in the same directory as the header - but for now i keep them both at the root, so this is a moot point). 

Example : cc -Wall -Wextra -Werror toto.c -L. -lftprintf

## libftprintf.a compilation using Makefile

The way information is entered into Makefile allows for dependencies to be clearly stated and visible (A : B means that if B has not changed, no need to recompute A). This ensures that recompilation of the .o files from the .c files, and the subsequent recompilation and archiving of libftprintf.a (designated as NAME in Makefile) is limited only to the segments that require it. The efficiency in the selection of the segments to recompile sits on having properly declared the dependencies in Makefile.

4 commands allow managing the library

make -> uses the dependency tree to determine which .o file needs to be recompiled   
make clean -> erases all the .o files    
make fclean -> proceed to a clean if need be, then also removes libftprintf.a    
make re -> erases every .o and erases libftprintf.a and recreates the entire set

NB Run "make" will produce libftprintf.a at the root. It may not be originally there from the clone.

As a consequence of how recompilation only happens when needed, a normal behavior, is that, when running make twice, the second run returns "make: Nothing to be done for 'all'."

## error checks
All compilations are done using cc -Wall -Wextra -Werror so as to force writing codes that pass these tests.


# Resources

## References

I used man for both va_arg and printf. 

I also used the section in [Beej's guide to C Programming](https://beej.us/guide/bgc/pdf/bgc_a4_bw_2.pdf) dedicated to variadic functions (page 201 to 205). I also went to [Framasoft](https://docs.framasoft.org/fr/grav/markdown.html?q=) to know how to build a README.md using the markdown syntax.

## Use of AI

I used the internet and google searches to try to get inspiration from examples, but I mostly used Claude to grow and consolidate my knowledge of variadic functions, to remind me of how to build a Makefile and to structure the library header. At the outset I specified I didn't want it to provide explicit answers, rather I asked it to provide questions that may help me identify flaws in my reasoning, making it a trial and error and iterative process. I also find quite useful its capacity to quizz me based on what it understands I need to think more deeply about.


# Library functions details
## Quick descriptions including implementation hurdles if any
| Function  | Description          | File `*.c` | Note|
| :--------------- |:----------------|:---------------:|-----:|
| ft_printf  | generic print function for %c %s %d %i %p %u %x & %X       |  ft_printf.c | entry point returns -1 if fails|
| is_symbol | check if the character after % should trigger a specific print       |  ft_printf.c | static in this file |
| ft_triage | sends to a specific print function based on symbol       |  ft_printf.c | static in this file|
| ft_printf_bb  | writes just one character, sends -1 if fails       |  ft_printf_utilities.c | basic building block |
| ft_printsuccess | increments nbrchar if success, returns -1 otherwise |  ft_printf_utilities.c | basic building block - returns -1 if fails|
| ft_printf_nada  | %% : prints '%' (needed if '%%' appears in format)       |  ft_printf_utilities.c | basic building block - returns -1 if fails|
| ft_printf_c | %c : prints a character       |  ft_printf_c.c | returns -1 if fails |
| ft_printf_s  | %s : prints a string handling NULL case      |  ft_printf_s.c | returns -1 if fails and (null) fo s == NULL|
| ft_printf_sub_s  | prints a non-NULL string       |  ft_printf_s.c | basic building block - returns -1 if fails|
| ft_printf_d  | %d : prints a signed decimal integer       |  ft_printf_d_i_p.c | returns -1 if fails |
| ft_printf_i  | %i : similar to %d for output (differ only for scanf)        |  ft_printf_d_i_p.c | exists as separate function for clarity|
| ft_printf_p  | %p : prints a pointer's address in hexadecimal type '0x1111FFFF'       |  ft_printf_d_i_p.c | returns -1 if fails and (nil) for p == NULL |
| ft_printf_hexa  | %x & %X : prints unsigned int in hexadecimal x or X       |  ft_printf_u_h.c | returns -1 if fails |
| ft_printf_u  | %u : prints unsigned int        |  ft_printf_u_h.c | returns -1 if fails |
| ft_printf_nbr  | prints a number using any base        |  ft_printf_u_h.c | basic building block - returns -1 if fails  |
| ft_transform_aux  | sets chaacter to use in base conversion       |  ft_printf_u_h.c | basic building block |

# Detailed explanation and justification of the chosen algorithm and data structure

## a tree structure

The main file should behave like printf, so the program it contains should be able to handle all cases, with both the number and the type of conversions required not defined at the outset. This imposed tue use of the <stdarg.h> library, and using a loop after va_start and va_end where all occurences of % is met and followed by a character which happens to be symbol. Just below ft_printf which reads the format and checks for such occurences sits a ft_triage function which, based on the value of the symbol, redirects any call for a print to the specific printf_* which handles that specific format. I had to separate these 2 tasks in 2 files to comply with the rule limiting to 25 the number of lines accepted in each function.     

## handling *nbrchar (& the case of error)

ft_printf should print according to the format but also return the total number of characters is has printed to the file descriptor. Typically, in the absence of any error, this number is simply obtained by incrementing a variable 'nbrchar'. One feature of the printf function however is that, whenever any call made to the write function fails (typically not within ft_printf itself but at the level of the function called by ft_triage), the number returned by the ft_printf function itself also has to be -1. In order to obtain this behavior, we used a pointer to nbrchar and made it an argument for all the functions potentially mobilized so that the function ultimately in charge of the printing would set the value of nbrchar to -1 in that case, without having to return it ist caller function. Similarly, we used a pointer to the va_list ap to propagate the adress of the particular envelop to be handled all the way down to the function handling the print. And at the level of ft_printf, we ensure that all stops as soon as a nbrchar is turned into -1 by adding that condition in the loop controling how we go from va_start to va_end (while (format[i] && nbrchar != -1)).

## minimizing the number of functions deployed

in order to convert unsigned numbers into either their decimal (%u) or hexadecimal (%x, %X)formats, and also for pointers (%p), we converted systematically the object pointed to by *ap, via arg_va, into an unsigned long, observing that this format is large enough to be systematically able to handle any of such types. For %i and %d, we do the same but only after handling the potential '-' to be printed first. 
This allows using a unique ft_printf_nbr functions to handle all these cases, including a conversion to the x or X hexadecimal which is leveraged for %x, %X and %p.
We also had to carefully handle the case of a NULL string ('null' should then be printed) and of the NULL pointer ('nil' should then be printed).
At the mostbasic level, the ft_printf_bb ("bb" for building bloc) function was always used to write each and every character, and it comes wrapped into ft_printsuccess so as to immediately increment nbrchar or, in case of a fail, immediately set nbrchar to -1 which, thanks to the test at level of ft_printf described above, triggers the ft_printf function to stop and return -1.
