//type:fn
//require:FULLY_RESOLVED_MACRO_POSITIONS 1
//options:--macro_positions_in_diagnostics

// Each error should point at the undeclared identifier in the macro
// invocation.  In ADJ's replacement list only a space separates "op" and "y",
// which adds an empty entry to the expansion's text map; this used to give
// undeclared_1 a position in the #define line.

#define ADJ(x, op, y) (x op y)
#define SEP(x, op, y) (x op (y))

int f1(void) { return ADJ(1, +, undeclared_1); }
int f2(void) { return SEP(1, +, undeclared_2); }
