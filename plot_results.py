import pandas as pd
import matplotlib.pyplot as plt

file_path = "results/results_80.csv"
nr_users = 3
network_load = 80
simulation_time = 1000
t0 = 20
t1 = 25

df = pd.read_csv(file_path)
df = df[df["type"] == "vector"]


def plot_results(vector_name, ylabel):
    plt.figure()

    for i in range(nr_users):
        row = df[df["name"] == f"{vector_name}_{i}"].iloc[0]

        time = [float(t) * 1000 for t in row["vectime"].split()]
        values = [float(v) for v in row["vecvalue"].split()]

        plt.plot(time, values, label=f"User {i}")

    plt.axvspan(t0, t1, color="red", alpha=0.1)
    plt.xlabel("Time (ms)")
    plt.ylabel(ylabel)
    plt.title(f"{vector_name} vs Time - Network Load {network_load}%")
    plt.xlim(0, simulation_time)
    plt.legend()
    plt.grid()


plot_results("LAG", "LAG (blocks)")
plot_results("Weight", "Weight")

plt.show()