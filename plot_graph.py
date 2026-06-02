import csv
import matplotlib.pyplot as plt

sizes = []
bubble = []
insertion = []
merge = []
std_sort = []

with open('benchmark_results.csv', 'r') as f:
    reader = csv.reader(f)
    next(reader)  # пропускаем заголовок
    for row in reader:
        sizes.append(int(row[0]))
        bubble.append(float(row[1]) if row[1] != 'N/A' else None)
        insertion.append(float(row[2]) if row[2] != 'N/A' else None)
        merge.append(float(row[3]))
        std_sort.append(float(row[4]))

plt.figure(figsize=(12, 8))
plt.plot(sizes, bubble, 'o-', label='Bubble Sort', color='red')
plt.plot(sizes, insertion, 's-', label='Insertion Sort', color='blue')
plt.plot(sizes, merge, '^-', label='Merge Sort', color='green')
plt.plot(sizes, std_sort, 'd-', label='std::sort', color='purple')

plt.xscale('log')
plt.yscale('log')
plt.xlabel('Array Size')
plt.ylabel('Time (ms)')
plt.title('Sorting Algorithms Comparison')
plt.legend()
plt.grid(True)
plt.savefig('sorting_graph.png')
plt.show()