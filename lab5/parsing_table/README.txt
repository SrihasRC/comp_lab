SLR Parsing Table Generator
===========================

COMPILATION:
-----------
gcc slr_parser.c -o slr_parser

USAGE:
------
./slr_parser grammar.txt

GRAMMAR FILE FORMAT:
-------------------
- Each production on a new line
- Format: LHS->RHS
- Use uppercase for non-terminals (A, B, E, T, F, etc.)
- Use lowercase for terminals (a, b, i, +, *, etc.)
- Use 'e' for epsilon productions
- No spaces in RHS (or they will be ignored)

EXAMPLE GRAMMAR (grammar.txt):
------------------------------
E->E+T
E->T
T->T*F
T->F
F->(E)
F->i

OUTPUT:
-------
- List of productions
- LR(0) items for each state
- ACTION and GOTO table
  * sN = shift and go to state N
  * rN = reduce by production N
  * acc = accept
  * blank = error

NOTES:
------
- First production is augmented (start symbol)
- Terminals automatically detected (lowercase + symbols)
- Non-terminals automatically detected (uppercase)
- '$' is automatically added as end marker
