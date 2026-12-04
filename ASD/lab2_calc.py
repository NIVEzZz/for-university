def check_brackets(s):
    stack = []
    for char in s:
        if char == "(":
            stack.append(char)
        elif char == ")":
            if not stack:
                return False
            stack.pop()
        elif char in "[]{}":  # Запрет на скобки
            return False
    return len(stack) == 0


class Parser:

    def __init__(self, expr):
        self.expr = expr.replace(" ", "")  # - пробелы
        self.pos = 0

    def parse(self):
        if not self.expr:
            raise ValueError("Пустое выражение")
        result = self.expression()
        if self.pos != len(self.expr):
            raise ValueError(
                f"Неожиданный символ '{self.expr[self.pos]}' на позиции {self.pos + 1}"
            )
        return result

    def expression(self):
        result = self.term()
        while self.pos < len(self.expr) and self.expr[self.pos] in "+-":
            op = self.expr[self.pos]
            self.pos += 1
            right = self.term()
            if op == "+":
                result += right
            else:
                result -= right
        return result

    def term(self):
        result = self.factor()
        while self.pos < len(self.expr) and self.expr[self.pos] in "*/":
            op = self.expr[self.pos]
            self.pos += 1
            right = self.factor()
            if op == "*":
                result *= right
            else:
                if abs(right) < 1e-12:
                    raise ZeroDivisionError("Деление на ноль!")
                result /= right
        return result

    def factor(self):
        # Поддержка унарного минуса и плюса -(2+3)
        if self.pos < len(self.expr) and self.expr[self.pos] in "+-":
            sign = -1 if self.expr[self.pos] == "-" else 1
            self.pos += 1
            return sign * self.factor()

        # Обработка скобок
        if self.pos < len(self.expr) and self.expr[self.pos] == "(":
            self.pos += 1
            result = self.expression()
            if self.pos >= len(self.expr) or self.expr[self.pos] != ")":
                raise ValueError("Ожидалась закрывающая скобка ')'")
            self.pos += 1
            return result

        # Чтение числа
        start = self.pos
        dot_count = 0
        while self.pos < len(self.expr) and (
            self.expr[self.pos].isdigit() or self.expr[self.pos] == "."
        ):
            if self.expr[self.pos] == ".":
                dot_count += 1
            self.pos += 1

        token = self.expr[start : self.pos]
        if not token or token == "." or dot_count > 1:
            raise ValueError("Ожидалось корректное число")

        return float(token)


def main():
    print("Введите выражение:")
    s = input().strip()

    if not s.endswith("="):
        print("Ошибка: выражение должно заканчиваться '='")
        return

    expr = s[:-1]

    if "=" in expr:
        print("Ошибка: лишний знак '=' внутри выражения")
        return

    if not check_brackets(expr):
        print("Ошибка: скобки расставлены неверно")
        return

    try:
        parser = Parser(expr)
        result = parser.parse()
        print(f"Результат: {result}")
    except ZeroDivisionError as e:
        print(f"Ошибка: {e}")
    except ValueError as e:
        print(f"Ошибка синтаксиса: {e}")


if __name__ == "__main__":
    main()
