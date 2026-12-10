"""Runs the interpreter and compares its output: python test.py <path to the interpreter>."""

import subprocess
import sys

sys.stdout.reconfigure(encoding="utf-8")


def run_interpreter(path, input_data):
    return subprocess.run(
        [path], input=input_data, capture_output=True, encoding="utf-8", timeout=30
    )


tests = [
    {
        "name": "Арифметика",
        "input": "5 + 3 * 2\nexit\n",
        "expected_output": "11",
    },
    {
        "name": "Вбудовані функції",
        "input": "pow(2, 4)\nabs(3 - 8)\nmax(5, 2)\nmin(3, 4)\nexit\n",
        "expected_output": "16\n5\n5\n3",
    },
    {
        "name": "Вкладені вирази",
        "input": "max(min(3 * 2, 2), 2)\nexit\n",
        "expected_output": "2",
    },
    {
        "name": "Змінні (var)",
        "input": "var a = pow(2, 4)\na + 3\nexit\n",
        "expected_output": "19",
    },
    {
        "name": "Незмінність змінних (immutability)",
        "input": "var b = 5\nvar b = 10\nb\nexit\n",
        "expected_output": "Error: variable 'b' already defined\n5",
    },
    {
        "name": "Від'ємні числа",
        "input": "2 * -3\n-5 + 2\n--4\n-(2 + 3)\nabs(-7)\n2 - -2\n",
        "expected_output": "-6\n-3\n4\n-5\n7\n4",
    },
    {
        "name": "Порядок однакових операцій",
        "input": "10 - 2 - 3\n100 / 10 / 2\n",
        "expected_output": "5\n5",
    },
    {
        "name": "Великі й дробові числа",
        "input": "1000000 * 3\n0.1 + 0.2\n1234567.5\n",
        "expected_output": "3000000\n0.3\n1234567.5",
    },
    {
        "name": "Порожні рядки",
        "input": "\n   \n1\n",
        "expected_output": "1",
    },
    {
        "name": "Невідомі символи",
        "input": "5 $ 3\n{1}\n2 + ї\n",
        "expected_output": "Error: unexpected character at position 3\n"
        "Error: unexpected character at position 1\n"
        "Error: unexpected character at position 5",
    },
    {
        "name": "Неправильні числа",
        "input": "1.2.3\n" + "9" * 400 + "\n",
        "expected_output": "Error: invalid number '1.2.3'\nError: number is out of range",
    },
    {
        "name": "Незавершені вирази",
        "input": "2 +\n(2 + 3\nmax(1, 2\n* 2\n",
        "expected_output": "Error: expected a number, a name or '(', got end of line\n"
        "Error: expected ')', got end of line\n"
        "Error: expected ')', got end of line\n"
        "Error: expected a number, a name or '(', got '*'",
    },
    {
        "name": "Зайве після виразу",
        "input": "5 5\n2 + 3)\n2x\n",
        "expected_output": "Error: expected end of line, got '5'\n"
        "Error: expected end of line, got ')'\n"
        "Error: expected end of line, got 'x'",
    },
    {
        "name": "Невідомі змінні та функції",
        "input": "x + 1\nfoo(1)\n",
        "expected_output": "Error: variable 'x' is not defined\nError: unknown function 'foo'",
    },
    {
        "name": "Кількість аргументів",
        "input": "pow(2)\nmax(1, 2, 3)\nabs()\n",
        "expected_output": "Error: function 'pow' expects 2 argument(s), got 1\n"
        "Error: function 'max' expects 2 argument(s), got 3\n"
        "Error: function 'abs' expects 1 argument(s), got 0",
    },
    {
        "name": "Результат, якого не існує",
        "input": "1 / 0\npow(-1, 0.5)\npow(10, 400)\n",
        "expected_output": "Error: division by zero\n"
        "Error: the result is not a finite number\n"
        "Error: the result is not a finite number",
    },
    {
        "name": "Неправильне оголошення var",
        "input": "var\nvar x\nvar x 5\nvar 5 = 3\nvar var = 1\nvar x =\nx\n",
        "expected_output": "Error: expected: var <name> = <expression>\n" * 5
        + "Error: expected a number, a name or '(', got end of line\n"
        "Error: variable 'x' is not defined",
    },
    {
        "name": "Після помилки можна продовжити",
        "input": "var a = 1 / 0\nvar a = 2\na * 2\n",
        "expected_output": "Error: division by zero\n4",
    },
    {
        "name": "Глибока вкладеність і задовгий рядок",
        "input": "(" * 499 + "1" + ")" * 499 + "\n" + "-" * 999 + "1\n" + "(" * 1001 + "\n",
        "expected_output": "1\n-1\nError: the line is longer than 1000 characters",
    },
]


def run_tests(path):
    failed = 0
    for test in tests:
        result = run_interpreter(path, test["input"])
        output = result.stdout.strip()
        expected = test["expected_output"]

        if result.returncode == 0 and output == expected and not result.stderr:
            print(f"[OK]   {test['name']}")
            continue
        failed += 1
        print(f"[FAIL] {test['name']} (код завершення {result.returncode})")
        print(f"  Очікували:\n{expected}")
        print(f"  Отримали:\n{output}\n{result.stderr}")
    print(f"Пройшло {len(tests) - failed} з {len(tests)}")
    return failed


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    sys.exit(1 if run_tests(sys.argv[1]) else 0)
