# TinyTensor Grammar (Phase 1)

This document outlines the syntax for Phase 1 of the TinyTensor DSL.

## Tokens

- **Keywords**: `tensor`, `matrix`, `scalar`, `transpose`, `matmul`
- **Identifiers**: `[a-zA-Z_][a-zA-Z0-9_]*`
- **Numbers**: `[0-9]+(\.[0-9]+)?` (Integers and Floating point numbers)
- **Operators**: `=`, `+`, `-`, `*`, `/`
- **Punctuation**: `(`, `)`, `[`, `]`, `{`, `}`, `,`, `;`

## Syntax (Conceptual)

```
Program -> Statement*
Statement -> Declaration | ExpressionStatement
Declaration -> Type Identifier "=" Expression ";"
Type -> "tensor" | "matrix" | "scalar"
Expression -> Term (("+"|"-") Term)*
Term -> Factor (("*"|"/"|"matmul") Factor)*
Factor -> Identifier 
        | Number 
        | "transpose" "(" Expression ")" 
        | "(" Expression ")"
```
