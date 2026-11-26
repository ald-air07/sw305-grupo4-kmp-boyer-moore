# KMP y Boyer-Moore: cómo buscar un patrón sin repetir trabajo

**UNI · FIIS · Escuela de Ingeniería de Software**
Algoritmos Avanzados (SW305) · 3.er semestre · 2026-II
**Grupo 4 · Tema 4.a**: Algoritmos de emparejamiento de cadenas y aplicaciones
Docente: Ing. Jorge Medianero Acosta

Implementación en C++17 de los algoritmos **Knuth-Morris-Pratt** y **Boyer-Moore** (mal carácter + buen sufijo, con la regla de Galil opcional), un algoritmo **ingenuo** como línea base, pruebas de corrección, un benchmark de tiempo y de comparaciones contra la cota teórica, y dos aplicaciones: procesamiento de texto y búsqueda de motivos de ADN.

## Integrantes

| Apellidos y nombres | Código |
|---|---|
| Canchanya Ramos, Jose Luis | _por completar_ |
| Monje Maron, Alan Josue | _por completar_ |
| Piñas Camarena, Aldair Smir | _por completar_ |
| Quispe Ccente, Marko Jaren | _por completar_ |
| Santiago Ayala, Luis Angel | _por completar_ |
| Vela Rosales, Mauricio Gonzalo | _por completar_ |

## Estructura

```
include/strmatch/strmatch.hpp   API pública (pre/postcondiciones y complejidad)
src/naive.cpp                   Algoritmo ingenuo: O((n−m+1)·m)
src/kmp.cpp                     Tabla LPS + búsqueda KMP: Θ(n + m)
src/boyer_moore.cpp             Mal carácter, buen sufijo fuerte, regla de Galil
tests/test_strmatch.cpp         Casos de las diapositivas + validación aleatoria cruzada
bench/bench.cpp                 Benchmark: 4 escenarios × 9 tamaños de patrón
apps/strmatch_cli.cpp           Buscar un patrón en un archivo de texto
apps/dna_motif.cpp              Buscar un motivo en FASTA (hebra + y complementaria inversa)
scripts/plot_results.py         Tablas y gráficos (tiempo y comparaciones vs m)
data/ejemplo.fasta              Secuencias de ejemplo
docs/informe/informe.md         Borrador del informe (formato de la rúbrica / IEEE)
```

## Compilar y ejecutar

Requisitos: `g++` ≥ 9 (C++17) y `make`. CMake también funciona.

```bash
make            # compila todo en build/
make test       # casos fijos + 132 921 casos aleatorios contra el ingenuo
make sanitize   # pruebas con AddressSanitizer + UBSan (sin fugas de memoria)
make bench      # 756 mediciones → results/bench.csv
make plot       # gráficos en results/ (requiere pandas y matplotlib)
```

Con CMake:

```bash
cmake -S . -B build && cmake --build build && ctest --test-dir build
```

Aplicaciones:

```bash
./build/strmatch_cli kmp "patrón" archivo.txt      # kmp | bm | bm_galil | ingenuo
./build/dna_motif ACGT data/ejemplo.fasta bm
```

## Benchmark

Con la configuración por defecto (`n = 1 000 000`): 3 algoritmos (ingenuo, KMP, BM) × 4 escenarios × 9 longitudes de patrón (m = 2…512) × 7 repeticiones = **756 mediciones**. `--galil` agrega Boyer-Moore con la regla de Galil.

| Escenario | Texto / patrón | Qué muestra |
|---|---|---|
| `aleatorio` | Σ = {a..z} uniforme | BM salta ~m posiciones: sublineal en la práctica |
| `repeticion` | T = Aⁿ, P = Aᵐ | BM sin Galil cae en Θ(nm); KMP sigue en Θ(n + m) |
| `casi` | T = Aⁿ, P = Aᵐ⁻¹B | Peor caso del ingenuo |
| `adn` | Σ = {A,C,G,T}, patrón tomado del texto | Alfabeto pequeño: los saltos de BM se acortan |

Cada fila del CSV registra el tiempo en nanosegundos y el número exacto de comparaciones de caracteres. Así se puede contrastar cada medición con O(f(n)).

## Resumen de complejidad

| Algoritmo | Preprocesamiento | Búsqueda (mejor) | Búsqueda (peor) | Memoria |
|---|---|---|---|---|
| Ingenuo | — | Θ(n) | Θ((n−m+1)·m) | O(1) |
| KMP | Θ(m) | Θ(n) | Θ(n) | Θ(m) |
| Boyer-Moore | Θ(m + \|Σ\|) | Θ(n/m) | Θ(n·m) | Θ(m + \|Σ\|) |
| Boyer-Moore + Galil | Θ(m + \|Σ\|) | Θ(n/m) | Θ(n + m) | Θ(m + \|Σ\|) |

## Referencias

- D. E. Knuth, J. H. Morris y V. R. Pratt, "Fast pattern matching in strings," *SIAM J. Comput.*, vol. 6, n.º 2, pp. 323–350, 1977.
- R. S. Boyer y J. S. Moore, "A fast string searching algorithm," *Commun. ACM*, vol. 20, n.º 10, pp. 762–772, 1977.
- Z. Galil, "On improving the worst case running time of the Boyer-Moore string matching algorithm," *Commun. ACM*, vol. 22, n.º 9, pp. 505–508, 1979.
- T. H. Cormen et al., *Introduction to Algorithms*, 4.ª ed., MIT Press, 2022, cap. 32.
- C. Charras y T. Lecroq, *Handbook of Exact String Matching Algorithms*, King's College Publications, 2004.
