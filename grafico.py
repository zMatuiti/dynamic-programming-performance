import matplotlib.pyplot as plt
import pandas as pd
import numpy as np

# --- DATOS RECOLECTADOS DE LA EXPERIMENTACIÓN ---

# Datos de Tiempo (en ms) de tu última ejecución
time_data = {
    "Par de Textos": ["T1 vs T2", "T1 vs T3", "T1 vs T4", "T2 vs T3", "T2 vs T4", "T3 vs T4"],
    "Memoizado": [2.4957, 1.4923, 1.1064, 1.7121, 1.2164, 1.2341],
    "DP": [0.7500, 0.6403, 0.4983, 0.7595, 0.5731, 0.6391],
    "DP Opt.": [0.2872, 0.2759, 0.2364, 0.3024, 0.2224, 0.2199]
}

# Datos de Memoria (en KB) que mediste
memory_data = {
    "Algoritmo": ["Memoizado", "DP", "DP Optimizado"],
    "Peak de Memoria (KB)": [6016, 5888, 3924]
}


# --- GRÁFICO 1: COMPARACIÓN DE TIEMPOS DE EJECUCIÓN ---

print("Generando gráfico de tiempos de ejecución...")
# Crear un DataFrame de pandas para facilitar el ploteo
df_time = pd.DataFrame(time_data)

# Configuración de las barras
labels = df_time["Par de Textos"]
memo_times = df_time["Memoizado"]
dp_times = df_time["DP"]
dp_opt_times = df_time["DP Opt."]

x = np.arange(len(labels))  # Posiciones de las etiquetas
width = 0.25  # Ancho de las barras

fig, ax = plt.subplots(figsize=(12, 7))

# Crear las barras para cada algoritmo
rects1 = ax.bar(x - width, memo_times, width, label='Memoizado', color='skyblue')
rects2 = ax.bar(x, dp_times, width, label='DP', color='royalblue')
rects3 = ax.bar(x + width, dp_opt_times, width, label='DP Optimizado', color='navy')

# Añadir etiquetas, título y leyenda
ax.set_ylabel('Tiempo de Ejecución (ms)')
ax.set_title('Comparación de Tiempos de Ejecución por Algoritmo')
ax.set_xticks(x)
ax.set_xticklabels(labels, rotation=15, ha="right")
ax.legend()

# Añadir etiquetas de valor sobre las barras para mayor claridad
ax.bar_label(rects1, padding=3, fmt='%.2f')
ax.bar_label(rects2, padding=3, fmt='%.2f')
ax.bar_label(rects3, padding=3, fmt='%.2f')

fig.tight_layout()

# Guardar el gráfico en un archivo
plt.savefig('grafico_tiempo.png')
print("-> Gráfico 'grafico_tiempo.png' generado exitosamente.")


# --- GRÁFICO 2: COMPARACIÓN DE USO DE MEMORIA ---

print("\nGenerando gráfico de uso de memoria...")
df_mem = pd.DataFrame(memory_data)

plt.figure(figsize=(10, 6))
bars = plt.bar(df_mem["Algoritmo"], df_mem["Peak de Memoria (KB)"], color=['lightcoral', 'indianred', 'darkred'])

# Añadir etiquetas y título
plt.ylabel('Peak de Memoria (KB)')
plt.title('Comparación de Uso de Memoria por Algoritmo')
plt.bar_label(bars) # Muestra el valor sobre cada barra

# Guardar el gráfico en un archivo
plt.tight_layout()
plt.savefig('grafico_memoria.png')
print("-> Gráfico 'grafico_memoria.png' generado exitosamente.")