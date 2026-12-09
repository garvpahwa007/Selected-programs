# Selected Programs

A curated collection of programs I've written and chosen to keep, organized by language. This is not a dump of everything I've practiced, only the ones I want to show.

## Structure

```
Selected-programs/
├── C/          # Selected C programs
└── README.md
```

More language folders will be added over time.

## Contents

### [C](./C)

| File | Description |
|------|-------------|
| `shoppingcartDiscount.c` | Calculates a shopping cart total with discounts applied |
| `NumberGuessingGame.c` | A number guessing game played in the terminal |
| `RockPapaerScissors.c` | A rock, paper, scissors game played against the computer |
| `BankingSystem.c` | A terminal banking simulation with balance checks, deposits, and withdrawals |
| [ExpenseSplitter.c](./C/ExpenseSplitter.c) | Split a bill and tip exactly, including leftover paise |
| [QuizGame.c](./C/QuizGame.c) | Five-question C quiz with explanations and score tracking |
| [PasswordGenerator.c](./C/PasswordGenerator.c) | Generate passwords with OS randomness on Linux/macOS |

See [mini-project instructions](./C/MINI_PROJECTS.md) for examples and tests.

## How to run the C programs

With `clang` or `gcc` installed on macOS or Linux:

```bash
cd C
clang ProgramName.c -o ProgramName
./ProgramName
```

For example:

```bash
clang NumberGuessingGame.c -o NumberGuessingGame
./NumberGuessingGame
```

## Notes

- Compiled binaries and `.dSYM` folders are not committed, only source files.
- Programs are added as I finish and review them.

## Author

Garv Pahwa ([@garvpahwa007](https://github.com/garvpahwa007))
B.Tech CSE, DIT University, Dehradun
