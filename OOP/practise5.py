from abc import ABC, abstractmethod

# Часть 3 (6 классов)

class Engine(ABC):
    __slots__ = ()

    @abstractmethod
    def start(self) -> str:
        pass

    @abstractmethod
    def fuel_type(self) -> str:
        pass

# Электрический
class ElectricEngine(Engine):
    __slots__ = ()

    def start(self) -> str:
        return "Бесшумный запуск"

    def fuel_type(self) -> str:
        return "электричество"


# Дизельный ДВС
class DieselEngine(Engine):
    __slots__ = ()

    def start(self) -> str:
        return "Громкий запуск"

    def fuel_type(self) -> str:
        return "дизельное топливо"


# Гибридный
class HybridEngine(Engine):
    __slots__ = ()

    def start(self) -> str:
        return "Плавный запуск"

    def fuel_type(self) -> str:
        return "бензин + электричество"



# Часть 1
class Vehicle(ABC):
    __slots__ = ("_model", "_engine")

    def __init__(self, model: str, engine: Engine | None = None) -> None:
        self._model: str = model

        self._engine: Engine = engine if engine is not None else self._create_default_engine()

    @abstractmethod
    def _create_default_engine(self) -> Engine:
        pass

    def replace_engine(self, new_engine: Engine) -> None:
        self._engine = new_engine

    @abstractmethod
    def describe(self) -> str:
        pass


# Земля
class GroundVehicle(Vehicle, ABC):
    __slots__ = ()

# Вода
class WaterVehicle(Vehicle, ABC):
    __slots__ = ()

# Воздух
class AirVehicle(Vehicle, ABC):
    __slots__ = ()


class Car(GroundVehicle):
    __slots__ = ()

    def _create_default_engine(self) -> Engine:
        return ElectricEngine()

    def describe(self) -> str:
        return (
            f"Автомобиль '{self._model}' | "
            f"Топливо: {self._engine.fuel_type()} | Запуск: {self._engine.start()}"
        )


class Ship(WaterVehicle):
    __slots__ = ()

    def _create_default_engine(self) -> Engine:
        return DieselEngine()

    def describe(self) -> str:
        return (
            f"Корабль '{self._model}' | "
            f"Топливо: {self._engine.fuel_type()} | Запуск: {self._engine.start()}"
        )


class Plane(AirVehicle):
    __slots__ = ()

    def _create_default_engine(self) -> Engine:
        return HybridEngine()

    def describe(self) -> str:
        return (
            f"Самолет '{self._model}' | "
            f"Топливо: {self._engine.fuel_type()} | Запуск: {self._engine.start()}"
        )

# Часть 4
class Fleet:
    __slots__ = ("_vehicles",)

    def __init__(self) -> None:
        self._vehicles: list[Vehicle] = []

    def add(self, vehicle: Vehicle) -> None:
        self._vehicles.append(vehicle)

    def print_all(self) -> list[str]:
        descriptions: list[str] = [v.describe() for v in self._vehicles]
        for desc in descriptions:
            print(desc)
        return descriptions


# Демо

if __name__ == "__main__":
    # 1. Машина с двигателем по умолчанию
    tesla = Car(model="Tesla Roadster")

    # 2. Транспорт с двигателем
    custom_diesel = DieselEngine()
    patrol_ship = Ship(model="Titanic", engine=custom_diesel)

    hybrid_jet = Plane(model="Boeing", engine=HybridEngine())

    # 3. Создание флота
    my_fleet = Fleet()
    my_fleet.add(tesla)
    my_fleet.add(patrol_ship)
    my_fleet.add(hybrid_jet)

    print("=== Состав флота до модернизации ===")
    my_fleet.print_all()

    # 4. Замена двигателя у машины
    print("\n=== Замена двигателя у Боинга на дизельный ===")
    hybrid_jet.replace_engine(DieselEngine())
    my_fleet.print_all()

    # 5. Проверка независимости жизненного цикла при агрегации
    del my_fleet
    print("\n=== Флот расформирован, но транспорт продолжает существовать ===")
    print(patrol_ship.describe())
