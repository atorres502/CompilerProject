# Toy Compiler

A three-phase compiler and virtual machine for a small imperative language,
built from scratch in C++: hand-written lexer, recursive-descent parser, and
a tree-walking bytecode interpreter.

Built for CSC 4450 (Compilers) by Aron Bartoszek, Jesse Morales, Adam Stahly,
and Alejandro Torres.

## Pipeline

```
source.txt --[Lexer]--> sourcelexemes.txt --[Parser]--> AST-ish instruction list --[VM]--> program output
```

1. **Lexical analysis** (`CompilerPt1/LexAnalyzer`) — scans `source.txt`
   character by character, matches each word/symbol against the token table
   in `lexemes.txt`, and writes the resulting `token lexeme` pairs to
   `sourcelexemes.txt`.
2. **Syntax analysis** (`CompilerPt2/SyntaxAnalyzer`) — a recursive-descent
   parser that reads the token stream and validates it against the language
   grammar below, building a symbol table of declared variables as it goes.
3. **Backend / execution** (`CompilerPt3/BackendCompiler`) — walks the parsed
   tokens a second time to build a linear list of VM instructions (with
   `if`/`while` compiled down to conditional jumps), then runs that
   instruction list on a small stack-based expression evaluator.

`main.cpp` at the project root wires all three phases together into one
executable that compiles and runs a program end to end.

## Project layout

```
Compiler/
├── main.cpp                 combined driver: lex -> parse -> compile -> run
├── lexemes.txt               token table used by the lexer
├── source.txt                the program that gets compiled and run
├── sourcelexemes.txt          generated: token/lexeme output of phase 1
├── CompilerPt1/               phase 1 (lexer) source + standalone demo
├── CompilerPt2/               phase 2 (parser) source + standalone demo
└── CompilerPt3/               phase 3 (VM/backend), header-only
```

`CompilerPt1/` and `CompilerPt2/` also contain their own `main.cpp` /
`CMakeLists.txt`, left over from when each phase was a separate assignment.
The root `CMakeLists.txt` builds the combined pipeline described here.

## Language

A minimal Pascal/Ada-flavored language: one `var` block, one `main` block,
`if`/`while` control flow, and `input`/`output` statements. Integers and
strings are the only two types.

### Grammar (informal EBNF)

```
program     ::= [ "var" { vars } ] "main" stmtlist "end"
vars        ::= type id { "," id } ";"
type        ::= "integer" | "string"

stmtlist    ::= { stmt }
stmt        ::= ifstmt | whilestmt | assignstmt | inputstmt | outputstmt

ifstmt      ::= "if" "(" logexpr ")" "then" stmtlist [ "else" stmtlist ] "end" "if"
whilestmt   ::= "while" "(" logexpr ")" "loop" stmtlist "end" "loop"
assignstmt  ::= id "=" ( arithmexpr | strterm ) ";"
inputstmt   ::= "input" "(" id ")"
outputstmt  ::= "output" "(" ( numterm | strterm ) ")" ";"

logexpr     ::= relexpr { ( "and" | "or" ) relexpr }
relexpr     ::= arithmexpr relop arithmexpr
arithmexpr  ::= numterm { arithop numterm }
numterm     ::= number | integer-id
strterm     ::= text | string-id

relop       ::= "==" | "!=" | ">" | "<" | ">=" | "<="
arithop     ::= "+" | "-" | "*" | "/" | "%"
```

### Tokens

The lexer is table-driven — every keyword and symbol it recognizes is
defined in [`lexemes.txt`](lexemes.txt) as `token lexeme` pairs (e.g.
`t_while while`, `s_assign =`). Add a new keyword or operator by adding a
line there; no code changes needed for the lexer itself.

## Build

Requires CMake 3.16+ and a C++20 compiler (uses `std::map::contains`).

```sh
cd Compiler
cmake -B build
cmake --build build
```

## Run

The executable reads `lexemes.txt` and `source.txt` from the current
working directory and writes `sourcelexemes.txt` there, so run it from
`Compiler/`:

```sh
cd Compiler
./build/compiler
```

Edit `source.txt` to compile a different program.

## Example

`source.txt`:

```
var
    string t;
    integer x;
    integer y;
    integer z;
    integer a;
main
    y = 5;
    x = y + 5;
    z = x - y;
    a = x * y;
    if (x > y) then
        output(x);
    end if
    while (x > y) loop
        x = x - 1;
    end loop
end
```

Running it prints the parse result, a dump of the compiled VM
instructions, and then the program's actual output:

```
Scanning completed successfully.

>>> Parsing successful!

--- Virtual Machine Instruction Dump ---
0: y = IntConstExpr value: 5
1: x = IntPostFix: y 5 +
2: z = IntPostFix: x y -
3: a = StringPostFix: x * y
4: ifStmt(IntPostFix: x y > ) elseTarget = 6
5: idOutput(x)
6: whileStmt(IntPostFix: x y > ) elseTarget = 9
7: x = IntPostFix: x 1 -
8: goToTarget = 6

--- Execution Output ---
10

------------------------
```

## Known limitations

This started as a semester-long class assignment (one phase at a time)
before being combined into a single pipeline, so a few rough edges remain:

- `CompilerPt3/BackendCompiler.h` keeps VM state (`pc`, `symbolvalues`,
  the instruction table, ...) as header-scoped globals rather than members
  of `BackendCompiler`, so only one program can be compiled/run per process.
- Error recovery is minimal: a lexical or syntax error aborts compilation
  with a message rather than pointing at a precise location.
- Input/output file names (`lexemes.txt`, `source.txt`) are hard-coded
  rather than taken as command-line arguments.
