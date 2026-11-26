# Informe técnico: borrador (formato de la rúbrica SW305)

> Plantilla con las secciones exigidas en la rúbrica (Parte II, punto 3). Lo que está entre _cursivas_ queda por completar.

## Carátula

- **Afiliación:** Universidad Nacional de Ingeniería, Facultad de Ingeniería Industrial y de Sistemas, Escuela de Ingeniería de Software
- **Título del proyecto:** KMP y Boyer-Moore: cómo buscar un patrón sin repetir trabajo
- **Tema:** 4.a: Knuth-Morris-Pratt y Boyer-Moore; aplicaciones en bioinformática y procesamiento de texto
- **Curso y semestre:** Algoritmos Avanzados (SW305), 3.er semestre, 2026-II
- **Integrantes:** Canchanya Ramos, Jose Luis · Monje Maron, Alan Josue · Piñas Camarena, Aldair Smir · Quispe Ccente, Marko Jaren · Santiago Ayala, Luis Angel · Vela Rosales, Mauricio Gonzalo (_códigos de alumno_)
- **Docente responsable:** Ing. Jorge Medianero Acosta
- **Fecha de entrega:** martes 24 de noviembre de 2026

## 1. Resumen ejecutivo (máx. 250 palabras)

_Problema: emparejamiento exacto de un patrón P (|P| = m) en un texto T (|T| = n). Algoritmos: ingenuo, KMP y Boyer-Moore (con y sin Galil). Metodología: validación aleatoria cruzada y 756 mediciones en cuatro escenarios. Resultado principal: BM fue más rápido en datos aleatorios; KMP fue más rápido en textos repetitivos y en casos de casi coincidencia._

## 2. Introducción y motivación

- **Contexto:** el algoritmo ingenuo vuelve a comparar caracteres ya vistos y llega a (n − m + 1)·m comparaciones. KMP reutiliza el prefijo reconocido. Boyer-Moore compara de derecha a izquierda y salta posiciones que no pueden coincidir.
- **Objetivo general:** implementar, analizar y comparar empíricamente KMP y Boyer-Moore frente a la cota teórica.
- **Objetivos específicos:**
  1. Formalizar la tabla LPS y las reglas de mal carácter y buen sufijo.
  2. Implementarlas en C++ con gestión de memoria segura (RAII, sin fugas, verificado con ASan).
  3. Medir el tiempo y el número de comparaciones para distintos m y tipos de texto.
  4. Aplicarlas a la búsqueda de motivos de ADN y al procesamiento de texto.

## 3. Marco teórico y especificación algorítmica

### 3.1 Definiciones
- Σ: alfabeto; T ∈ Σⁿ; P ∈ Σᵐ, con m ≥ 1.
- Hay una ocurrencia en la posición s ⇔ T[s..s+m) = P.
- **Borde** de una cadena x: un prefijo propio de x que también es sufijo de x.

### 3.2 KMP
- `LPS[q]` = longitud del borde más largo de P[0..q]. Ejemplo: `ABABACA → 0 0 1 2 3 0 1`.
- **Especificación:**
  `KMP-SEARCH(T: string, P: string) → S: list<natural>`
  Pre: m ≥ 1. Post: S = { s | 0 ≤ s ≤ n − m ∧ T[s..s+m) = P }, en orden creciente.
- **Invariante:** al procesar T[i], se cumple P[0..j) = T[i−j..i).
- **Complejidad:** preprocesamiento Θ(m). La búsqueda hace a lo más 2n comparaciones (argumento de potencial con j), así que es Θ(n). En total, Θ(n + m) en el mejor, peor y caso promedio.

### 3.3 Boyer-Moore
- **Mal carácter:** `last[c]` = última posición de c en P, o −1 si no aparece. Si hay fallo en i con el carácter c, el desplazamiento es i − last[c].
- **Buen sufijo (forma fuerte):** si el sufijo u = P[i+1..m) coincidió, se alinea con la ocurrencia previa de u (con un carácter anterior distinto) o con el borde más largo de P.
- El desplazamiento aplicado es max(mal carácter, buen sufijo).
- **Regla de Galil:** tras una coincidencia completa se desplaza el período p de P, y P[0..m−p) ya no se vuelve a comparar.
- **Complejidad:** preprocesamiento Θ(m + |Σ|). La búsqueda es Ω(n/m) en el mejor caso y O(nm) en el peor sin Galil (T = Aⁿ, P = Aᵐ); con Galil, O(n + m).

### 3.4 Tabla resumen
_Ver la tabla de complejidad del README; agregar la notación O, Ω y Θ por caso._

## 4. Diseño de la solución e implementación

- **Arquitectura:** una biblioteca `strmatch` (`include/` + `src/`) independiente de las aplicaciones (`apps/`), las pruebas (`tests/`) y el benchmark (`bench/`).
- **Memoria:** todas las tablas (`LPS`, `good_suffix`) son `std::vector` y `last` es un `std::array<ptrdiff_t, 256>`. Se usa RAII, sin `new`/`delete` manuales. El texto se recorre con `std::string_view`, sin copias. `make sanitize` lo verifica con AddressSanitizer y UBSan.
- **Instrumentación:** cada algoritmo es una plantilla `template<bool Count>`. La versión que se cronometra no paga el costo de contar comparaciones.
- **Repositorio:** https://github.com/ald-air07/sw305-grupo4-kmp-boyer-moore

## 5. Resultados experimentales y discusión

- **Hardware y software:** _CPU, RAM, sistema operativo, versión de g++, flags `-O2`_
- **Metodología:** n = 10⁶; m ∈ {2, 4, …, 512}; 7 repeticiones; se reporta la mediana. El número de comparaciones sale de una corrida instrumentada.
- **Tablas y gráficos:** `results/resumen.csv`, `results/tiempo_vs_m.png`, `results/comparaciones_vs_m.png`.
- **Discusión:** _contrastar comparaciones/n contra las curvas teóricas. KMP se mantiene ≤ 2 en todos los escenarios. BM en `repeticion` crece de forma proporcional a m (Θ(nm)), y la regla de Galil lo devuelve a ≈ 1. En `aleatorio`, BM queda en ≈ 1/m._

## 6. Conclusiones y trabajo futuro

- La elección depende de los datos. KMP da tiempo lineal predecible y es útil ante patrones repetidos. Boyer-Moore da saltos eficaces en datos diversos; conviene probarlo con el texto real.
- **Trabajo futuro:** la regla de Galil en todos los escenarios, pruebas con corpus reales (genomas de NCBI), búsqueda aproximada y alineamiento.

## 7. Referencias bibliográficas (IEEE)

Ver el README: Knuth, Morris y Pratt (1977); Boyer y Moore (1977); Galil (1979); Cormen et al. (2022); Charras y Lecroq (2004); NCBI.

## 8. Anexos

- Código fuente: este repositorio (descargar como .zip desde GitHub).
- Presentación del grupo (Canva).
