# Expression Transformer Compiler in C++

## Made by Mouanes Bouali
Formal languages and compilers Project of master in IT.
The project is compiler that reads a source code in form of function and outputs an arethmetic expression. 
The online book was used as a guide and helper https://craftinginterpreters.com/.
The testing was done with unit tests, with Catch Catch v2.13.10.
It includes examples to test as in input (examples.txt).
LLMs where used to ask in generating the unit tests, and consulting about the syntax.


## The finite Automata
![Finite automaton used for lexical analysis](FiniteAutomata.png)

## Build and run
The Makefile builds the compiler with `g++` using the C++17 standard. On
Merlin (or another GNU/Linux system), upload/extract the project, open a
terminal in the project directory, and run:

```sh
make          # Build expression_compiler
make run      # Build if needed, then process examples.txt through standard input
make test     # Build and run the scanner and parser tests
```

`make run` uses `examples.txt`, which contains multiple function calls inside
the `begin ... end` input format expected by the current parser. To run your
own input file instead, build once and redirect it to the executable:

```sh
./expression_compiler < my_input.txt
```

For example, `my_input.txt` should contain:

```text
begin
add(5, mul(3, 4))
end
```

On Windows with MinGW, use `mingw32-make` in place of `make`. To build and run
the compiler with source text directly:

```powershell
mingw32-make
.\expression_compiler.exe "begin add(5, mul(3, 4)) end"
```

For Windows, `mingw32-make run` runs the same `examples.txt` batch, and
`mingw32-make test` runs the tests.