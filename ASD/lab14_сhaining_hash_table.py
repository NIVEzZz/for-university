# Со списками (Метод цепочек)
import re


def hash_function(word, size):
    return sum(ord(c) for c in word) % size


class HashTableChaining:
    def init(self, size=100):
        self.size = size
        self.table = [[] for _ in range(size)]

    def insert(self, key, value):
        idx = hash_function(key, self.size)
        for i, (k, v) in enumerate(self.table[idx]): # перебирает все пары в списке этой ячейки
            if k == key:
                self.table[idx][i] = (key, value) # update value
                return
        self.table[idx].append((key, value))

    def get(self, key):
        idx = hash_function(key, self.size)
        for k, v in self.table[idx]: # перебираем пары
            if k == key:
                return v
        return None

    def display(self):
        lines = []
        for i, bucket in enumerate(self.table):
            if bucket:
                lines.append(f"[{i}]: {bucket}")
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

    ht = HashTableChaining(size=len(freq) * 2 + 1)
    for word, count in freq.items():
        ht.insert(word, count)

    output = ht.display()

    with open("hash_result.txt", 'w', encoding='utf-8') as f:
        f.write(output)

    print("Результат записан в hash_result.txt")
    print(output)


if __name__ == "main":
    main()
