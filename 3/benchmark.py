import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from matplotlib.ticker import FuncFormatter

df = pd.read_csv('benchmark.csv', skipinitialspace=True, on_bad_lines='skip')

df = df[pd.to_numeric(df['threads'], errors='coerce').notnull()]

df['threads'] = df['threads'].astype(int)
df['N'] = df['N'].astype(int)
df['single_ms'] = pd.to_numeric(df['single_ms'], errors='coerce')
df['parallel_ms'] = pd.to_numeric(df['parallel_ms'], errors='coerce')

df = df.dropna(subset=['single_ms', 'parallel_ms', 'threads', 'N'])

df = df.sort_values(by=['N', 'threads'])

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(14, 12))

colors = {1: 'blue', 2: 'green', 4: 'red', 8: 'purple', 16: 'orange'}

smooth_window = 3

for threads in df['threads'].unique():
    subset = df[df['threads'] == threads].copy()
    
    subset['single_smooth'] = subset['single_ms'].rolling(window=smooth_window, min_periods=1).mean()
    subset['parallel_smooth'] = subset['parallel_ms'].rolling(window=smooth_window, min_periods=1).mean()
    
    ax1.plot(subset['N'], subset['single_smooth'],
             color=colors.get(threads, 'gray'), linestyle='-',
             label=f'Single ({threads} thread)', linewidth=1.5, alpha=0.8)
    
    ax1.plot(subset['N'], subset['parallel_smooth'],
             color=colors.get(threads, 'gray'), linestyle='--',
             label=f'Parallel ({threads} threads)', linewidth=2)

ax1.set_xlabel('Размер задачи (N)', fontsize=12)
ax1.set_ylabel('Время выполнения (мс)', fontsize=12)
ax1.set_title('Сравнение времени выполнения: Single-threaded vs Parallel (сглажено)', fontsize=14, fontweight='bold')
ax1.grid(True, alpha=0.3)
ax1.legend(loc='upper left', fontsize=10, ncol=2)
ax1.xaxis.set_major_formatter(FuncFormatter(lambda x, _: f'{int(x/1000)}K'))

for threads in df['threads'].unique():
    subset = df[df['threads'] == threads].copy()
    
    subset['speedup'] = subset['single_ms'] / subset['parallel_ms']
    subset['speedup_smooth'] = subset['speedup'].rolling(window=smooth_window, min_periods=1).mean()
    
    ax2.plot(subset['N'], subset['speedup_smooth'],
             color=colors.get(threads, 'gray'), linewidth=2,
             label=f'{threads} thread(s)', marker='o', markersize=4)

ax2.axhline(y=1, color='black', linestyle=':', alpha=0.5, linewidth=1)
ax2.set_xlabel('Размер задачи (N)', fontsize=12)
ax2.set_ylabel('Коэффициент ускорения', fontsize=12)
ax2.set_title('Зависимость ускорения от размера задачи (сглажено)', fontsize=14, fontweight='bold')
ax2.grid(True, alpha=0.3)
ax2.legend(loc='best', fontsize=10)
ax2.xaxis.set_major_formatter(FuncFormatter(lambda x, _: f'{int(x/1000)}K'))
ax2.set_ylim(bottom=0, top=ax2.get_ylim()[1] * 1.1)

plt.tight_layout()
plt.savefig('performance_comparison.png', dpi=300, bbox_inches='tight')
plt.show()

