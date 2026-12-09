# Three C Mini-Projects

Each source file is a standalone C11 program. No third-party libraries are needed.
Run the commands below from the repository root with GCC or Clang installed.
The `/tmp` output paths keep compiled binaries outside the repository.

## 1. Expense Splitter

```sh
cc -std=c11 -Wall -Wextra -Wpedantic C/ExpenseSplitter.c -o /tmp/expense-splitter
/tmp/expense-splitter
```

Enter a bill in **paise** (25050 means Rs 250.50), the number of people,
and a whole-number tip percentage. The program rounds the tip to the nearest
paise (half up), then divides the final bill using integer arithmetic.
If it does not split evenly, it tells you how many people must pay one extra
paise, so all shares add up to the exact total.

Example: bill `10000`, people `3`, tip `0` gives Rs 33.33 each, with one
person paying one extra paise. Limits: bill 0–100,000,000 paise, people 1–1000,
and tip 0–100 percent.

**Concepts:** functions, input validation, integer arithmetic, division/remainders.

## 2. C Quiz Game

```sh
cc -std=c11 -Wall -Wextra -Wpedantic C/QuizGame.c -o /tmp/quiz-game
/tmp/quiz-game
```

Answer five C questions using A–D (lowercase works too). Every answer gets
feedback and an explanation. Enter Q to quit early. The final score is out of
all five questions; accuracy is calculated only from attempted questions.
Closing input also ends the quiz and shows your score. Questions are fixed,
not shuffled, making this a small learning exercise rather than an exam system.

**Concepts:** structs, arrays, strings, loops, character handling, score tracking.

## 3. Password Generator

```sh
cc -std=c11 -Wall -Wextra -Wpedantic C/PasswordGenerator.c -o /tmp/password-generator
/tmp/password-generator
```

Choose a length from 12–128. The generator reads operating-system random bytes
from `/dev/urandom`, so it supports **Linux and macOS**, not native Windows
(use WSL there). It fails without printing a password if randomness cannot be
opened or read; it never falls back to `rand()` or a time-based seed.

The alphabet is A–Z, a–z, 0–9, hyphen, and underscore: exactly 64 symbols.
Mapping each random byte modulo 64 is unbiased because 256 is divisible by 64.
Individual character categories are not guaranteed in every password, so a site
with mandatory character-type rules may reject a generated result.

**Privacy:** output is visible in terminal scrollback. The program does not
intentionally save it to a file, but terminal logging or redirection may capture
it. Never upload real generated passwords or screenshots of them. This is an
educational project, not an audited password manager; prefer a trusted password
manager for everyday accounts.

**Concepts:** file I/O, OS randomness, error handling, strings, uniform sampling.

## Automated tests

With Python 3 and a C11 compiler installed:

```sh
python3 C/tests/test_mini_projects.py
```

Tests build all three programs in a temporary directory with compiler warnings
treated as errors, then check valid input, invalid input, rounding, scores,
password lengths/alphabet, oversized input, and EOF. Temporary binaries are
removed automatically. Password tests check output shape, not cryptographic
randomness. Set `CC=clang` to use Clang instead of the default `cc`.
