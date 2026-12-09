import matplotlib.pyplot as plt

loads = [30, 50, 70, 90, 95]

delay = [[], [], []]

for load in loads:
    filename = f"results/Load{load}-#0.sca"

    with open(filename, "r") as file:
        for line in file:
            if line.startswith("scalar"):
                parts = line.split()

                for i in range(3):
                    if parts[2] == f"AverageDelay_User{i}":
                        delay[i].append(float(parts[3]))

for i in range(3):
    print(f"User {i}: {delay[i]}")

for i in range(3):
    plt.plot(loads, delay[i], marker="o", label=f"User {i}")

plt.xlabel("Network Load (%)")
plt.ylabel("Average Delay (ms)")
plt.title("Average Delay vs Network Load")

plt.xticks(loads)
plt.legend()
plt.grid(True)
plt.tight_layout()

plt.savefig("average_delay.png")
plt.show()