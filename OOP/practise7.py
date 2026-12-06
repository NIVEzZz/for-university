from collections import deque
from typing import Protocol


# 1	Создание конвейера передачи данных
class DataReceiver(Protocol):
    def consume(self, metric_name: str, current_value: float, trend: str) -> None:
        ...


class DataStream:
    __slots__ = ("_history", "_receivers")

    def __init__(self, history_size = 3) -> None:
        if history_size < 1:
            raise ValueError("Размер истории меньше 1")
        self._history = deque(maxlen=history_size)
        self._receivers = []

#   >>
    def __rshift__(self, receiver: DataReceiver) -> "DataStream":
        if receiver not in self._receivers:
            self._receivers.append(receiver)
        return self

#   <<
    def __lshift__(self, receiver: DataReceiver) -> "DataStream":
        if receiver in self._receivers:
            self._receivers.remove(receiver)
        return self

    def broadcast(self, metric_name: str, new_value: float) -> None:
        trend = "STABLE"
        if self._history:
            previous_value = self._history[-1]
            if new_value > previous_value:
                trend = "UP"
            elif new_value < previous_value:
                trend = "DOWN"

        self._history.append(new_value)

        for receiver in list(self._receivers):
            receiver.consume(metric_name, new_value, trend)


# 2 Создание компонентов-приемников
class ConsoleDashboard:
    __slots__ = ()
    def consume(self, metric_name: str, current_value: float, trend: str) -> None:
        print(f"[Панель] Метрика: {metric_name} | Значение: {current_value} | Направление: {trend}")


class ThresholdGuard:
    __slots__ = ("_limit",)

    def __init__(self, limit: float) -> None:
        self._limit = limit

    def consume(self, metric_name: str, new_value: float, trend: str) -> None:
        if new_value > self._limit and trend == "UP":
            print(
                f"[Критическое предупреждение] Метрика '{metric_name}' превысила лимит ({self._limit}): "
                f"новое значение {new_value} (тренд: {trend})"
            )


# 3 Создание источника данных с авто-апдейтом
class MetricTracker:
    __slots__ = ("metric_name", "_value", "stream")

    def __init__(self, metric_name: str, initial_value: float = 0.0, history_size: int = 3) -> None:
        self.metric_name = metric_name
        self._value = initial_value
        self.stream = DataStream(history_size=history_size)

    @property
    def value(self) -> float:
        return self._value

    @value.setter
    def value(self, new_value: float) -> None:
        self._value = new_value
        self.stream.broadcast(self.metric_name, new_value)


# 4 Тестирование системы

if __name__ == "__main__":
    cpu_tracker = MetricTracker("CPU_Load")

    dashboard = ConsoleDashboard()
    guard = ThresholdGuard(limit=80.0)

    cpu_tracker.stream >> dashboard >> guard


    test_values: list[float] = [50, 75, 85, 82, 88]

    print("=== Запуск мониторинга ===")
    for load in test_values:
        print(f"\n-> Устанавливаем нагрузку: {load}%")
        cpu_tracker.value = load


    print("\n=== Отключаем ThresholdGuard (stream << guard) ===")
    cpu_tracker.stream << guard

    print("\n-> Устанавливаем критическую нагрузку: 95% (гвард молчит)")
    cpu_tracker.value = 95
