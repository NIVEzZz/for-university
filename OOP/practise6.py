import functools
import json
import time
from abc import ABC, abstractmethod
from typing import Any, Protocol, TypeVar


T = TypeVar("T")

# 7 Реализовать декоратор

def log_calls(method):
    @functools.wraps(method)
    def wrapper(self: Any, *args: Any, **kwargs: Any) -> T:
        print(f"[LOG] {type(self).__name__}.{method.__name__} начинается")
        start_time: float = time.perf_counter()
        result: T = method(self, *args, **kwargs)
        run_time: float = time.perf_counter() - start_time
        print(f"[LOG] {type(self).__name__}.{method.__name__} завершён за {run_time:.6f} сек.")
        return result

    return wrapper


# 1	Реализовать класс Report
class Report:
    __slots__ = ("title", "columns", "_rows")

    def __init__(self, title: str, columns: list[str]) -> None:
        self.title: str = title
        self.columns: list[str] = list(columns)
        self._rows: list[dict[str, str]] = []

    def add_row(self, row: dict[str, str]) -> None:
        if set(row.keys()) != set(self.columns):
            raise ValueError(
                f"Ключи строки {list(row.keys())} не совпадают с колонками отчёта {self.columns}"
            )
        str_row: dict[str, str] = {col: str(row[col]) for col in self.columns}
        self._rows.append(str_row)

    def rows(self) -> list[dict[str, str]]:
        return list(self._rows)

    @property
    def rows_count(self) -> int:
        return len(self._rows)

    def _declension_rows(self) -> str:
        n: int = self.rows_count
        if 11 <= n % 100 <= 19:
            return "строк"
        last_digit: int = n % 10
        if last_digit == 1:
            return "строка"
        if 2 <= last_digit <= 4:
            return "строки"
        return "строк"

    def __str__(self) -> str:
        cols_str: str = ", ".join(self.columns)
        return f"Отчёт '{self.title}' ({self.rows_count} {self._declension_rows()}, колонки: {cols_str})"

    def __repr__(self) -> str:
        return f"Report(title={self.title}, columns={self.columns})"


# 2 Создать абстрактный базовый класс
class IReportExporter(ABC):
    __slots__ = ()

    @abstractmethod
    def export(self, report: Report) -> str:
        ...


# 3 Создать три реализации
class JsonExporter(IReportExporter):
    __slots__ = ()

    @log_calls
    def export(self, report: Report) -> str:
        data: dict[str, Any] = {
            "title": report.title,
            "columns": report.columns,
            "rows": report.rows(),
        }
        return json.dumps(data, ensure_ascii=False, indent=2)


class CsvExporter(IReportExporter):
    __slots__ = ()

    @log_calls
    def export(self, report: Report) -> str:
        lines: list[str] = [";".join(report.columns)]
        for row in report.rows():
            lines.append(";".join(row[col] for col in report.columns))
        return "\n".join(lines)


class MarkdownExporter(IReportExporter):
    __slots__ = ()

    @log_calls
    def export(self, report: Report) -> str:
        header: str = "| " + " | ".join(report.columns) + " |"
        sep: str = "| " + " | ".join("---" for _ in report.columns) + " |"
        lines: list[str] = [header, sep]
        for row in report.rows():
            lines.append("| " + " | ".join(row[col] for col in report.columns) + " |")
        return "\n".join(lines)


# 4 Создать протокол Saver
class Saver(Protocol):
    def save(self, path: str, content: str) -> None:
        ...


# 5 Создать реализации сохранялки
class FileSaver:
    __slots__ = ()

    def save(self, path: str, content: str) -> None:
        with open(path, "w", encoding="utf-8") as f:
            f.write(content)

class ConsoleSaver:
    __slots__ = ()

    def save(self, path: str, content: str) -> None:
        print(content)

class MemorySaver:
    __slots__ = ("storage",)

    def __init__(self) -> None:
        self.storage: dict[str, str] = {}

    def save(self, path: str, content: str) -> None:
        self.storage[path] = content


# 6 Создать класс ReportPipeline
class ReportPipeline:
    __slots__ = ("_exporter", "_saver")

    def __init__(self, exporter: IReportExporter, saver: Saver) -> None:
        self._exporter: IReportExporter = exporter
        self._saver: Saver = saver

    def run(self, report: Report, path: str) -> None:
        content: str = self._exporter.export(report)
        self._saver.save(path, content)


# 8 Демо

if __name__ == "__main__":
    sales_report = Report("Продажи", ["date", "product", "amount"])
    sales_report.add_row({"date": "2026-12-01", "product": "Ноутбук", "amount": 125000})
    sales_report.add_row({"date": "2026-12-02", "product": "Мышь", "amount": 2500})
    sales_report.add_row({"date": "2026-12-03", "product": "Монитор", "amount": 34990})
    sales_report.add_row({"date": "2026-12-04", "product": "Клавиатура", "amount": 7800})

    print("Информация об отчёте:", sales_report)
    print("Repr отчёта:", repr(sales_report))
    print("-" * 50)

    # 1. Экспорт в JSON
    memory_saver = MemorySaver()
    json_pipeline = ReportPipeline(JsonExporter(), memory_saver)
    json_pipeline.run(sales_report, "report.json")

    print("\nСодержимое из MemorySaver['report.json']:")
    print(memory_saver.storage["report.json"])    # содержимое JSON
    print("-" * 50)

    # 2. Экспорт в CSV
    console_saver = ConsoleSaver()
    csv_pipeline = ReportPipeline(CsvExporter(), console_saver)
    print("\nВывод CSV через ConsoleSaver:")
    csv_pipeline.run(sales_report, "ignored_path.csv")
    print("-" * 50)

    # 3. Экспорт в Markdown и запись в файл
    file_saver = FileSaver()
    md_pipeline = ReportPipeline(MarkdownExporter(), file_saver)
    print("\nСохранение Markdown в файл 'sales_report.md':")
    md_pipeline.run(sales_report, "sales_report.md")

    with open("sales_report.md", "r", encoding="utf-8") as file:
        print("\nПроверка содержимого файла 'sales_report.md':")
        print(file.read())
