# Huellitas a Salvo: Refugio de Mascotas

Este programa representa el funcionamiento de un refugio de mascotas. Al iniciarlo, se cargan los registros guardados en `mascotas.csv`. Por medio de un menú se pueden registrar nuevas mascotas, buscarlas por su ID, consultar el catálogo ordenado por diferentes características, aplicar filtros por especie y tamaño, y ver todos los registros en el orden en que llegaron al refugio. Los cambios se pueden guardar en el mismo archivo, reemplazando la información anterior.

**Problema que resuelve:** En un refugio se reciben mascotas constantemente y mantener todos sus datos organizados puede ser complicado. Este programa facilita la consulta de sus registros, permite encontrar mascotas por su ID y ayuda a organizar el catálogo según sus características.

## SICT0302: Toma Decisiones

### Justificación de las estructuras de datos y del algoritmo de ordenamiento

#### Merge Sort [O(n log n)]

Se eligió Merge Sort para ordenar el catálogo por nombre, edad, especie, raza o tamaño. La idea es poder organizar los registros sin importar si hay pocas o muchas mascotas.

Una de las razones para elegirlo es que mantiene una complejidad de O(n log n) en el mejor, promedio y peor caso. Además, es estable, por lo que conserva el orden relativo de las mascotas cuando tienen el mismo valor en el criterio seleccionado.

También se tomó en cuenta que el proyecto utiliza una lista ligada. Por eso, el algoritmo se implementó modificando los apuntadores de los nodos, sin tener que pasar los datos a otro arreglo para ordenarlos.

Para ordenar por tamaño se asignó un valor a cada categoría: Pequeño = 0, Mediano = 1 y Grande = 2. Esto permite acomodar las mascotas de menor a mayor, en lugar de hacerlo alfabéticamente.

#### Lista Ligada [O(1) al insertar]

La lista ligada es la estructura principal del refugio. En ella se guardan todas las mascotas y se conserva el orden en que fueron registradas. Se utiliza para recorrer los datos, mostrar el catálogo, aplicar filtros y guardar la información en el archivo.

Se eligió porque no es necesario conocer desde el principio cuántas mascotas tendrá el refugio. La lista puede crecer conforme se agregan nuevos registros. Además, se utiliza un apuntador llamado `fin`, que permite insertar una mascota al final en O(1), sin recorrer todos los nodos.

Otra decisión fue conservar el orden original de las mascotas. Por eso, cuando se solicita ordenar el catálogo, primero se crea una copia de la lista y se aplica Merge Sort sobre ella. Así, el orden de llegada no cambia en la lista principal.

#### Tabla Hash con Prueba Lineal [O(1) en promedio]

La tabla hash se utiliza para buscar mascotas mediante su ID y evitar que se registren identificadores repetidos.

Para calcular la posición de cada mascota se utiliza la operación `ID % size`. Si esa casilla ya está ocupada, se revisan las siguientes hasta encontrar una disponible. Este método se conoce como prueba lineal y permite resolver las colisiones.

Se eligió porque buscar una mascota recorriendo toda la lista tomaría O(n). En cambio, con la tabla hash la búsqueda puede realizarse en O(1) en promedio.

La tabla tiene 1009 casillas, un número primo que ayuda a distribuir los identificadores. Se decidió utilizar un tamaño fijo porque el proyecto tiene una cantidad limitada de espacios para registrar mascotas. Cuando la tabla se llena, el programa ya no permite agregar más registros.

### Complejidad de las funciones del programa

En esta sección se muestra cuánto tiempo y memoria necesita cada operación, considerando que `n` representa la cantidad de mascotas y `k` la cantidad de caracteres de un texto ingresado.

| **Función** | **Tiempo promedio** | **Peor caso** | **Espacio adicional** |
|---|---|---|---|
| Cargar mascotas | O(n) | O(n²) | O(n) |
| Registrar mascota | O(n) | O(n) | O(1) |
| Buscar mascota por ID y mostrar IDs | O(n) | O(n) | O(1) |
| Ordenar catálogo | O(n log n) | O(n log n) | O(n) |
| Filtrar mascotas | O(n) | O(n) | O(n) |
| Ver todas las mascotas | O(n) | O(n) | O(1) |
| Guardar cambios | O(n) | O(n) | O(1) |
| Validar texto | O(k) | O(k) | O(1) |

**Explicación de las complejidades:**

- **Cargar mascotas:** se lee cada registro y se agrega a la lista en O(1). También se inserta en la tabla hash, que funciona en O(1) en promedio. Si se producen muchas colisiones, la carga puede llegar a O(n²).
- **Registrar mascota:** primero se recorre la lista para encontrar el ID más grande y calcular el siguiente. Por eso requiere O(n). Después, agregarla a la lista toma O(1) y guardarla en la tabla hash toma O(1) en promedio.
- **Buscar mascota por ID:** la búsqueda en la tabla hash es O(1) en promedio y O(n) en el peor caso. Sin embargo, el programa muestra primero los IDs disponibles recorriendo la lista, por lo que la operación completa requiere O(n).
- **Ordenar catálogo:** primero se copia la lista en O(n) y después se utiliza Merge Sort en O(n log n). El espacio adicional es O(n) por la copia y O(log n) por las llamadas recursivas.
- **Filtrar mascotas:** se revisa cada registro y las mascotas que cumplen las condiciones se agregan a una lista temporal. El recorrido requiere O(n) y la lista adicional puede ocupar O(n).
- **Ver todas las mascotas:** se recorre la lista para calcular el ancho de las columnas y después se vuelve a recorrer para mostrar los registros. Por eso requiere O(n).
- **Guardar cambios:** se recorre la lista y se escribe cada mascota en el archivo, por lo que requiere O(n).
- **Validar texto:** depende de la cantidad de caracteres que se ingresan, representada por `k`.

### Complejidad total del programa

**Complejidad temporal:** depende de las operaciones que realice el usuario. Ordenar el catálogo requiere O(n log n), mientras que buscar, filtrar y guardar requieren O(n) cuando se considera todo el proceso de cada opción. La carga inicial puede alcanzar O(n²) en el peor caso por las colisiones de la tabla hash.

**Complejidad espacial:** las mascotas se almacenan tanto en la lista ligada como en la tabla hash. Además, al ordenar o filtrar se crean listas temporales. Por esta razón, el espacio utilizado crece proporcionalmente a la cantidad de mascotas, es decir, O(n).

## SICT0301: Evalúa los componentes

### Complejidad de mis estructuras de datos

#### Lista Ligada

- Insertar al final: O(1), porque se utiliza el apuntador `fin`.
- Recorrer la lista: O(n), porque se visita cada nodo.
- Obtener el siguiente ID: O(n), porque se busca el identificador más grande.
- Ordenar la lista: O(n log n), utilizando Merge Sort.

#### Tabla Hash con Prueba Lineal

- Insertar (`put`): O(1) en promedio.
- Buscar (`contains` y `get`): O(1) en promedio.
- En el peor caso, estas operaciones pueden llegar a O(n) cuando hay muchas colisiones y es necesario revisar varias casillas.

#### Merge Sort

La complejidad de Merge Sort es O(n log n) en el mejor, promedio y peor caso.

Su funcionamiento consiste en dividir la lista en partes más pequeñas hasta separar los elementos. Después, compara y combina esas partes en orden. En cada nivel se revisan los elementos y el proceso se repite hasta completar el ordenamiento.

## SICT0303: Implementa acciones científicas

El programa está dividido en cuatro archivos principales:

- **mascota.h:** contiene la clase `Mascota`, donde se guardan el ID, nombre, especie, raza, edad y tamaño de cada animal. También incluye los métodos para consultar sus datos.
- **lista.h:** contiene la lista ligada, que mantiene las mascotas en orden de registro. También incluye Merge Sort para ordenar el catálogo.
- **hash.h:** contiene la tabla hash que utiliza prueba lineal para resolver colisiones y buscar mascotas mediante su ID.
- **main.cpp:** contiene el menú y las funciones que conectan las estructuras de datos. También se encarga de registrar, buscar, filtrar, mostrar y guardar las mascotas.

Para evitar datos incorrectos, el programa valida los nombres, especies y razas cuando se registran desde el menú, permitiendo únicamente letras y espacios. El tamaño se selecciona mediante opciones para mantener los mismos nombres en los registros.

Al iniciar, se leen los datos de `mascotas.csv` y se agregan a las estructuras. Si se encuentra una línea incorrecta, un ID inválido o un identificador repetido, el registro se ignora. Al guardar los cambios, se reemplaza el contenido del archivo con todas las mascotas que se encuentran actualmente en la lista.

## SEG0701: Cultura digital

Este proyecto utiliza la programación para facilitar la organización de un refugio de mascotas. Permite mantener actualizada la información, realizar búsquedas y consultar los registros de manera más sencilla, apoyando la administración de los animales.

## Cómo compilar y ejecutar

El archivo `mascotas.csv` debe estar en la misma carpeta que el programa. Cada registro debe tener el siguiente formato, sin encabezados:

```csv
1,Luna,Perro,Labrador,3,Grande
2,Milo,Gato,Siames,2,Pequeno
```

**Compilar:**

```bash
g++ -std=c++11 main.cpp -o adopciones
```

**Ejecutar:**

```bash
./adopciones
```

## Autora

Gabriela Estrada Guerrero
