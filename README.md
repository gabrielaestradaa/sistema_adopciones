# Huellitas a Salvo: Refugio de Mascotas

Este programa simula el sistema de un refugio de mascotas. Al iniciar, lee las mascotas guardadas en el archivo `mascotas.csv`, y desde un menú se pueden registrar mascotas nuevas, buscar una mascota por su id, consultar el catálogo ordenado por nombre, edad, especie, raza o tamaño, filtrar las mascotas por especie y/o tamaño y ver todas en el orden en que llegaron al refugio. Los cambios se guardan sobrescribiendo el mismo archivo `mascotas.csv`.

**Problema que resuelve:** en un refugio llegan animales constantemente y es difícil llevar el control a mano. El sistema permite encontrar rápido a una mascota por su id y mostrar el catálogo ordenado o filtrado, para que sea más fácil encontrar una mascota adecuada para cada familia.

## SICT0302: Toma Decisiones

### Justificación de las Estructuras de Datos y del Algoritmo de Ordenamiento

#### Algoritmo de Ordenamiento: Merge Sort [O(n log(n))]

El algoritmo se usa al mostrar el catálogo ordenado por nombre, edad, especie, raza o tamaño. La cantidad de mascotas de un refugio cambia todo el tiempo y puede crecer mucho, por lo que se necesita un algoritmo que siga siendo eficiente con muchos registros. Elegí Merge Sort porque su complejidad es O(n log n) en todos los casos, incluso en el peor, a diferencia de QuickSort, que puede llegar a O(n²). Además es estable: si dos mascotas empatan (por ejemplo, misma edad), se respeta el orden en que llegaron. Como lo implementé sobre una lista ligada, no necesita un arreglo auxiliar; solo reacomoda los apuntadores de los nodos.

Para ordenar por tamaño no se usa el orden alfabético (saldría Grande, Mediano, Pequeno). A cada tamaño se le asigna un número (Pequeno = 0, Mediano = 1, Grande = 2) para ordenarlos de chico a grande.

#### Lista Ligada [O(1) al insertar]

La lista guarda todas las mascotas del refugio en el orden en que fueron registradas. Se usa cada vez que hay que recorrer las mascotas: mostrar todas, mostrar los ids disponibles, filtrar, guardar en el archivo y ordenar el catálogo. La elegí porque crece sin necesidad de saber de antemano cuántas mascotas habrá, y gracias al apuntador `fin` agregar una mascota al final es O(1), sin recorrer la lista. Para ordenar el catálogo se ordena una copia, así la lista principal mantiene el orden de ingreso.

#### Tabla Hash con Prueba Lineal [O(1) en promedio]

La tabla hash guarda las mascotas usando su id como llave y se usa cada vez que se busca una mascota por id o se revisa si un id ya existe. La mascota con id X se guarda en la posición `X % size`. Si esa posición ya está ocupada (colisión), se prueba la siguiente casilla hasta encontrar una libre (prueba lineal, como se vio en clase). La elegí porque permite encontrar una mascota en O(1) en promedio sin tener que recorrer toda la lista. El tamaño de la tabla es 1009, un número primo, para repartir mejor los ids y reducir colisiones.

### Complejidad de las funciones del programa

| Función | Complejidad Temporal Promedio | Complejidad Temporal Peor Caso | Complejidad Espacial |
|---|---|---|---|
| Cargar mascotas (leer csv) | O(n) | O(n²) | O(n) |
| Registrar mascota | O(n) | O(n) | O(1) |
| Buscar mascota por id | O(1) búsqueda / O(n) al mostrar ids | O(n) | O(1) |
| Ordenar catálogo | O(n log(n)) | O(n log(n)) | O(n) |
| Filtrar mascotas | O(n) | O(n) | O(n) |
| Ver todas las mascotas | O(n) | O(n) | O(1) |
| Guardar cambios en el archivo | O(n) | O(n) | O(1) |
| Validar texto ingresado | O(k) | O(k) | O(1) |

- **Cargar mascotas:** cada línea se inserta en la lista (O(1)) y en la tabla hash (O(1) en promedio). En el peor caso, si muchos ids chocan, cada inserción en la tabla es O(n), por lo que la carga completa sería O(n²).
- **Registrar mascota:** es O(n) porque recorre la lista para obtener el siguiente id (el id mayor + 1).
- **Ordenar catálogo:** copiar la lista es O(n) y Merge Sort es O(n log n). La copia ocupa O(n) de memoria y la recursión O(log n).
- **Validar texto:** k es la cantidad de caracteres que escribe el usuario.

### Complejidad Total del Programa

**Complejidad temporal total:** considerando la carga del archivo `mascotas.csv` y las funciones del menú, la operación más costosa es ordenar el catálogo, por lo que la complejidad temporal total del programa es de O(n log(n)) en el caso promedio. En el peor caso es de O(n²), por las colisiones al cargar el archivo en la tabla hash.

**Complejidad espacial total:** el programa guarda las n mascotas en los nodos de la lista ligada y en el arreglo de la tabla hash, y al ordenar o filtrar crea una copia temporal de la lista. Por lo tanto, la complejidad espacial total es de O(n).

## SICT0301: Evalúa los componentes

### Complejidad de mis estructuras de datos

#### Lista Ligada

Insertar al final - O(1) (utiliza el apuntador `fin`)
Recorrer - O(n) (pasa por cada mascota)
Obtener el siguiente id - O(n) (busca el id mayor)

#### Tabla Hash con Prueba Lineal

Insertar (`put`), Buscar (`contains` y `get`) - O(1) en promedio (en el peor de los casos es O(n), cuando muchos ids chocan y hay que avanzar por muchas casillas)

#### Algoritmo de Ordenamiento

Merge Sort - O(n log n) en el mejor, promedio y peor caso. La función se puede describir como T(n) = 2T(n/2) + O(n): la lista se divide a la mitad log n veces y en cada nivel mezclar cuesta O(n).

## SICT0303: Implementa acciones científicas

El proyecto está organizado en cuatro archivos:

- **mascota.h:** define los atributos (id, nombre, especie, raza, edad y tamaño) y los métodos de cada mascota.
- **lista.h:** implementa la Lista Ligada que guarda las mascotas en orden de ingreso. También implementa Merge Sort para ordenar el catálogo.
- **hash.h:** implementa la Tabla Hash con prueba lineal que se usa para buscar mascotas por su id.
- **main.cpp:** integra la lista, la tabla hash y el menú. También valida los datos que escribe el usuario (el nombre, la especie y la raza solo aceptan letras y espacios, y el tamaño se elige de un menú) y muestra las mascotas en forma de tabla.

También se utilizan mecanismos de lectura y escritura de archivos. Al iniciar, el programa lee `mascotas.csv` para construir cada mascota; si una línea tiene un formato incorrecto o un id repetido, se ignora. Al guardar, se sobrescribe el mismo archivo con todas las mascotas de la lista, para mantener los datos actualizados.

## SEG0701: Cultura digital

Utilizo un programa computacional para simular el manejo de un refugio de mascotas, ayudando a organizar la información de los animales y a encontrarlos de forma rápida, lo que facilita el proceso de adopción.

## Cómo compilar y ejecutar

El archivo `mascotas.csv` debe estar en la misma carpeta que el programa. Cada línea tiene el formato:

```
id,nombre,especie,raza,edad,tamano
1,Luna,Perro,Labrador,3,Grande
```

Compilar:

```
g++ -std=c++11 main.cpp -o refugio
```

Ejecutar:

```
./refugio
```

## Autor

[Tu nombre]

## Cómo compilarlo 

```
g++ main.cpp -o adopciones
./adopciones
```
## Autora

Gabriela Estrada Guerrero :)
