# Наложение (Открытая адресация)
import re


def hash_function(word, size):
    return sum(ord(c) for c in word) % size # остаток от деления суммы кодов всех символов


class HashTableOverlay:
    def init(self, size=100):
        self.size = size
        self.keys = [None] * size # слова
        self.values = [None] * size # значения

    def insert(self, key, value):
        idx = hash_function(key, self.size)
        while self.keys[idx] is not None: # если ячейка занята
            if self.keys[idx] == key: # если ключ совпал
                self.values[idx] = value
                return
            idx = (idx + 1) % self.size # переход к следующей ячейке
        self.keys[idx] = key
        self.values[idx] = value

    # Поиск элемента в таблице
    def get(self, key):
        idx = hash_function(key, self.size)
        while self.keys[idx] is not None: # пока не встретим пустую ячейку
            if self.keys[idx] == key:
                return self.values[idx]
            idx = (idx + 1) % self.size
        return None

    def display(self):
        lines = []
        for i in range(self.size):
            if self.keys[i] is not None:
                lines.append(f"[{i}]: {self.keys[i]} -> {self.values[i]}")
        return "\n".join(lines)


def main():
    print("Введите путь к файлу:")
    filename = input().strip()

    try:
        with open(filename, 'r', encoding='utf-8') as f:
            text = f.read()
    except FileNotFoundError:
        print("Файл не найден")
        return

    words = re.findall(r'\b\w+\b', text.lower())

    freq = {}
    for word in words:
        freq[word] = freq.get(word, 0) + 1

    ht = HashTableOverlay(size=len(freq) * 2 + 1)
    for word, count in freq.items():
        ht.insert(word, count)

    output = ht.display()

    with open("hash_result.txt", 'w', encoding='utf-8') as f:
        f.write(output)

    print("Результат записан в hash_result.txt")
    print(output)


if __name__ == "main":
    main()
