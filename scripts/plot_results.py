
import csv
import os
import matplotlib.pyplot as plt

# 프로젝트 루트 경로
BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

DATA_DIR = os.path.join(BASE_DIR, "data")
GRAPH_DIR = os.path.join(DATA_DIR, "graphs")

os.makedirs(GRAPH_DIR, exist_ok=True)


def load_csv(filename):
    """CSV 파일 읽기"""
    path = os.path.join(DATA_DIR, filename)

    with open(path, "r", encoding="utf-8") as file:
        return list(csv.DictReader(file))


def save_graph(filename):
    """그래프 저장 및 닫기"""
    path = os.path.join(GRAPH_DIR, filename)
    plt.tight_layout()
    plt.savefig(path, dpi=300)
    plt.close()
    print(f"Saved: {path}")


# CSV 파일 읽기
search_data = load_csv("search.csv")
insert_delete_data = load_csv("insert_delete.csv")
range_memory_data = load_csv("range_memory.csv")

# 데이터 크기
sizes = [int(row["dataset_size"]) for row in search_data]


# 1. 성공 검색 시간
plt.figure(figsize=(9, 6))

for key, label in [
    ("linear_success", "Linear Search"),
    ("hash_success", "Hash Table"),
    ("bplus_success", "B+ Tree")
]:
    values = [float(row[key]) for row in search_data]
    plt.plot(sizes, values, marker="o", label=label)

plt.title("Successful Search Time")
plt.xlabel("Dataset Size")
plt.ylabel("Time (seconds)")
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.grid(True)

save_graph("search_success.png")


# 2. 실패 검색 시간
plt.figure(figsize=(9, 6))

for key, label in [
    ("linear_failure", "Linear Search"),
    ("hash_failure", "Hash Table"),
    ("bplus_failure", "B+ Tree")
]:
    values = [float(row[key]) for row in search_data]
    plt.plot(sizes, values, marker="o", label=label)

plt.title("Unsuccessful Search Time")
plt.xlabel("Dataset Size")
plt.ylabel("Time (seconds)")
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.grid(True)

save_graph("search_failure.png")


# 3. 삽입 시간
plt.figure(figsize=(9, 6))

for key, label in [
    ("linear_insert", "Linear Search"),
    ("hash_insert", "Hash Table"),
    ("bplus_insert", "B+ Tree")
]:
    values = [float(row[key]) for row in insert_delete_data]
    plt.plot(sizes, values, marker="o", label=label)

plt.title("Insertion Time")
plt.xlabel("Dataset Size")
plt.ylabel("Time (seconds)")
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.grid(True)

save_graph("insert_time.png")


# 4. 삭제 시간
plt.figure(figsize=(9, 6))

for key, label in [
    ("linear_delete", "Linear Search"),
    ("hash_delete", "Hash Table"),
    ("bplus_delete", "B+ Tree")
]:
    values = [float(row[key]) for row in insert_delete_data]
    plt.plot(sizes, values, marker="o", label=label)

plt.title("Deletion Time")
plt.xlabel("Dataset Size")
plt.ylabel("Time (seconds)")
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.grid(True)

save_graph("delete_time.png")


# 5. 범위 검색 시간
plt.figure(figsize=(9, 6))

for key, label in [
    ("linear_range", "Linear Search"),
    ("hash_range", "Hash Table"),
    ("bplus_range", "B+ Tree")
]:
    values = [float(row[key]) for row in range_memory_data]
    plt.plot(sizes, values, marker="o", label=label)

plt.title("Range Search Time")
plt.xlabel("Dataset Size")
plt.ylabel("Time (seconds)")
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.grid(True)

save_graph("range_search.png")


# 6. 메모리 사용량
plt.figure(figsize=(9, 6))

for key, label in [
    ("linear_memory", "Linear Search"),
    ("hash_memory", "Hash Table"),
    ("bplus_memory", "B+ Tree")
]:
    values = [
        int(row[key]) / 1024
        for row in range_memory_data
    ]
    plt.plot(sizes, values, marker="o", label=label)

plt.title("Memory Usage")
plt.xlabel("Dataset Size")
plt.ylabel("Memory (KB)")
plt.xscale("log")
plt.yscale("log")
plt.legend()
plt.grid(True)

save_graph("memory_usage.png")


print("\nAll graphs generated successfully!")
