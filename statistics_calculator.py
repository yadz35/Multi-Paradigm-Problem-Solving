class StatisticsCalculator:
    def __init__(self, numbers):
        if not numbers:
            raise ValueError("List must not be empty")
        self._numbers = list(numbers)

    def mean(self):
        return sum(self._numbers) / len(self._numbers)

    def median(self):
        values = sorted(self._numbers)
        n = len(values)
        if n % 2:
            return values[n // 2]
        return (values[n // 2 - 1] + values[n // 2]) / 2

    def mode(self):
        counts = {}
        for value in self._numbers:
            counts[value] = counts.get(value, 0) + 1
        best = max(counts.values())
        return sorted(k for k, v in counts.items() if v == best) if best > 1 else []

if __name__ == "__main__":
    try:
        n = int(input("Enter count: "))
        values = list(map(int, input("Enter integers: ").split()))
        if n != len(values) or n <= 0:
            raise ValueError("Invalid count")
        calc = StatisticsCalculator(values)
        print(f"Mean: {calc.mean():.2f}")
        print(f"Median: {calc.median():.2f}")
        print("Mode:", " ".join(map(str, calc.mode())) or "none")
    except ValueError as error:
        print(error)
        raise SystemExit(1)
