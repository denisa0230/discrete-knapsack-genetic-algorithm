import random

def generate_knapsack_input(filename="input.txt",
                            num_items=10000,
                            pop_size=400,
                            generations=300,
                            mutation_rate=0.02,
                            crossover_rate=0.5,
                            reproduction_rate=0.3):
    weights = [random.randint(1, 50) for _ in range(num_items)]
    values = [random.randint(1, 100) for _ in range(num_items)]

    capacity = sum(weights) // 3

    with open(filename, "w") as f:
        f.write(f"{num_items}\n")
        f.write(f"{capacity}\n")
        f.write(" ".join(map(str, weights)) + "\n")
        f.write(" ".join(map(str, values)) + "\n")
        f.write(f"{pop_size}\n")
        f.write(f"{generations}\n")
        f.write(f"{mutation_rate}\n")
        f.write(f"{crossover_rate}\n")
        f.write(f"{reproduction_rate}\n")

    print(f"Generated input file '{filename}' with {num_items} items.")

if __name__ == "__main__":
    generate_knapsack_input()
