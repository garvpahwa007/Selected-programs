"""Run with: python3 C/tests/test_mini_projects.py (C11 compiler required)."""
import os
from pathlib import Path
import re
import shlex
import subprocess
import tempfile
import unittest


class MiniProjectsTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.temp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(cls.temp.cleanup)
        cls.programs = {}
        for name in ("ExpenseSplitter", "QuizGame", "PasswordGenerator"):
            binary = str(Path(cls.temp.name) / name)
            subprocess.run(
                shlex.split(os.environ.get("CC", "cc")) +
                ["-std=c11", "-Wall", "-Wextra", "-Wpedantic", "-Werror",
                 str(Path(__file__).resolve().parents[1] / (name + ".c")),
                 "-o", binary], check=True,
            )
            cls.programs[name] = binary

    def run_app(self, name, text, code=0):
        result = subprocess.run([self.programs[name]], input=text,
                                text=True, capture_output=True, timeout=3)
        self.assertEqual(result.returncode, code, result.stdout + result.stderr)
        return result.stdout

    def test_even_split(self):
        output = self.run_app("ExpenseSplitter", "10000\n4\n10\n")
        self.assertIn("Total: Rs 110.00", output)
        self.assertIn("Each person pays: Rs 27.50", output)
        self.assertIn("splits evenly", output)

    def test_remainder(self):
        output = self.run_app("ExpenseSplitter", "10000\n3\n0\n")
        self.assertIn("Each person pays: Rs 33.33", output)
        self.assertIn("Give 1 person(s)", output)

    def test_tip_rounding(self):
        self.assertIn("Tip: Rs 0.01", self.run_app("ExpenseSplitter", "1\n1\n50\n"))

    def test_zero_bill(self):
        self.assertIn("Total: Rs 0.00", self.run_app("ExpenseSplitter", "0\n1000\n0\n"))

    def test_maximum_bill(self):
        self.assertIn("Total: Rs 2000000.00",
                      self.run_app("ExpenseSplitter", "100000000\n1\n100\n"))

    def test_invalid_expense_inputs(self):
        output = self.run_app("ExpenseSplitter", "abc\n-1\n1.5\n100\n0\n2\n101\n0\n")
        self.assertIn("Total: Rs 1.00", output)

    def test_quiz_perfect(self):
        self.assertIn("Final score: 5/5", self.run_app("QuizGame", "b\na\nc\nd\nb\n"))

    def test_quiz_incorrect(self):
        self.assertIn("Final score: 0/5", self.run_app("QuizGame", "A\nB\nA\nA\nA\n"))

    def test_quiz_quit(self):
        self.assertIn("Questions attempted: 0/5", self.run_app("QuizGame", "q\n"))

    def test_quiz_validation(self):
        output = self.run_app("QuizGame", "\nAB\nZ\n B \nQ\n")
        self.assertIn("Final score: 1/5", output)
        self.assertIn("Please choose", output)

    def test_password_lengths_and_alphabet(self):
        for length in (12, 32, 128):
            output = self.run_app("PasswordGenerator", f"{length}\n")
            match = re.search(r"Generated password: ([A-Za-z0-9_-]+)", output)
            self.assertIsNotNone(match)
            self.assertEqual(len(match.group(1)), length)

    def test_password_validation(self):
        output = self.run_app("PasswordGenerator", "11\n129\nabc\n12.5\n12\n")
        self.assertIn("Generated password:", output)

    def test_eof(self):
        for name in self.programs:
            self.run_app(name, "", code=0 if name == "QuizGame" else 1)

    def test_long_input_and_overflow(self):
        for name in ("ExpenseSplitter", "PasswordGenerator"):
            self.run_app(name, "9" * 200 + "\n" + "9" * 40 + "\n", code=1)
        self.assertIn("Questions attempted: 0/5",
                      self.run_app("QuizGame", "a" * 200 + "\nq\n"))


if __name__ == "__main__":
    unittest.main(verbosity=2)
