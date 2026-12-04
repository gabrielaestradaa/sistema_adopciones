# Huellitas a Salvo: Refugio de Mascotas

Este programa representa el funcionamiento de un refugio de mascotas. Al ejecutarlo, se cargan los registros que están almacenados en el archivo `mascotas.csv`. Por medio de un menú, es posible agregar nuevas mascotas, localizar una utilizando su ID, visualizar el catálogo acomodado por nombre, edad, especie, raza o tamaño, aplicar filtros por especie y/o tamaño, y consultar todos los registros respetando el orden en el que llegaron al refugio. La información modificada se guarda en el mismo archivo `mascotas.csv`, reemplazando los datos anteriores.

**Problema que resuelve:** En un refugio se reciben animales constantemente, por lo que mantener todos sus datos organizados manualmente puede resultar complicado. Este sistema facilita la búsqueda de mascotas por su ID y permite consultar el catálogo mediante diferentes criterios de ordenamiento y filtros, ayudando a encontrar animales adecuados para cada familia.

## SICT0302: Toma Decisiones

### Justificación de las Estructuras de Datos y del Algoritmo de Ordenamiento

#### Algoritmo de Ordenamiento: Merge Sort [O(n log(n))]

Este algoritmo se utiliza para presentar el catálogo de mascotas organizado por nombre, edad, especie, raza o tamaño. Debido a que el número de animales registrados puede aumentar constantemente, es importante contar con un método que funcione eficientemente aunque existan muchos elementos.

Se eligió Merge Sort porque mantiene una complejidad de O(n log n) en todos los casos, incluido el peor. Esto es una ventaja en comparación con QuickSort, que puede alcanzar O(n²) en ciertas situaciones. También es un algoritmo estable, por lo que cuando dos mascotas tienen el mismo valor en el criterio seleccionado, se conserva el orden en el que fueron registradas. Como se implementó utilizando una lista ligada, el ordenamiento se realiza modificando los apuntadores de los nodos, sin requerir un arreglo auxiliar.

Para organizar las mascotas por tamaño, no se utiliza el orden alfabético, ya que los resultados no quedarían de menor a mayor. En su lugar, se asigna un valor numérico a cada categoría: Pequeño = 0, Mediano = 1 y Grande = 2. Esto permite mostrar los tamaños de forma ascendente.

#### Lista Ligada [O(1) al insertar]

La lista ligada contiene todas las mascotas del refugio y mantiene el orden en el que fueron agregadas. Se utiliza para recorrer los registros, mostrar las mascotas, consultar los IDs disponibles, aplicar filtros, almacenar los datos en el archivo y generar el catálogo ordenado.

Se seleccionó esta estructura porque puede aumentar de tamaño sin necesidad de definir desde el principio cuántas mascotas se van a registrar. Además, cuenta con el apuntador `fin`, que permite agregar elementos al final en O(1), evitando recorrer todos los nodos. Cuando se necesita ordenar el catálogo, se utiliza una copia de la lista para conservar intacto el orden de registro de la estructura principal.

#### Tabla Hash con Prueba Lineal [O(1) en promedio]

La tabla hash almacena las mascotas tomando su ID como llave. Se utiliza para realizar búsquedas por identificador y comprobar que no se registren IDs que ya existen.

Para determinar la posición de cada mascota se aplica la operación `X % size`, donde X representa su ID. Cuando la posición calculada ya está ocupada, se revisan las siguientes casillas hasta encontrar un espacio disponible. A este procedimiento se le conoce como prueba lineal, que es el método utilizado para resolver colisiones.

Se eligió esta estructura porque permite localizar mascotas en O(1) en promedio, sin tener que recorrer todos los elementos de la lista ligada. La tabla tiene un tamaño de 1009, que es un número primo y ayuda a distribuir mejor los identificadores para disminuir las colisiones.

### Complejidad de las funciones del programa

| **Función** | **Complejidad Temporal Promedio** | **Complejidad Temporal Peor Caso** | **Complejidad Espacial** |
|---|---|---|---|
| Cargar mascotas (leer CSV) | O(n) | O(n²) | O(n) |
| Registrar mascota | O(n) | O(n) | O(1) |
| Buscar mascota por ID | O(1) búsqueda / O(n) al mostrar IDs | O(n) | O(1) |
| Ordenar catálogo | O(n log(n)) | O(n log(n)) | O(n) |
| Filtrar mascotas | O(n) | O(n) | O(n) |
| Ver todas las mascotas | O(n) | O(n) | O(1) |
| Guardar cambios en el archivo | O(n) | O(n) | O(1) |
| Validar texto ingresado | O(k) | O(k) | O(1) |

- **Cargar mascotas:** cada registro se agrega a la lista en O(1) y a la tabla hash en O(1) en promedio. Si se producen muchas colisiones, insertar en la tabla puede requerir O(n). Por esta razón, la carga completa podría alcanzar O(n²) en el peor caso.
- **Registrar mascota:** su complejidad es O(n), porque necesita recorrer la lista para identificar el ID más grande y generar el siguiente número.
- **Ordenar catálogo:** primero se crea una copia de la lista, lo que requiere O(n), y después se ejecuta Merge Sort con una complejidad de O(n log n). La copia utiliza O(n) de espacio y las llamadas recursivas O(log n).
- **Validar texto:** su tiempo depende de la cantidad de caracteres que ingresa el usuario, representada por la variable k.

### Complejidad Total del Programa

**Complejidad temporal total:** tomando en cuenta la lectura del archivo `mascotas.csv` y las operaciones que se pueden realizar desde el menú, ordenar el catálogo es una de las operaciones que requiere mayor tiempo. Por lo tanto, la complejidad temporal general es O(n log(n)) en el caso promedio. En el peor caso puede llegar a O(n²), debido a las posibles colisiones que ocurren al insertar los registros en la tabla hash durante la carga del archivo.

**Complejidad espacial total:** el programa almacena las n mascotas en los nodos de la lista ligada y en el arreglo de la tabla hash. Además, cuando se ordena o filtra el catálogo, se genera una copia temporal de la lista. Por este motivo, la complejidad espacial total es O(n).

## SICT0301: Evalúa los componentes

### Complejidad de mis estructuras de datos

#### Lista Ligada

- Insertar al final - O(1) (se utiliza el apuntador `fin`).
- Recorrer - O(n) (se visita cada mascota de la lista).
- Obtener el siguiente ID - O(n) (se recorre la lista para encontrar el identificador mayor).

#### Tabla Hash con Prueba Lineal

- Insertar (`put`), buscar (`contains` y `get`) - O(1) en promedio.
- En el peor escenario, estas operaciones pueden ser O(n), cuando se generan varias colisiones y es necesario avanzar por diferentes posiciones hasta encontrar el elemento.

#### Algoritmo de Ordenamiento

Merge Sort - O(n log n) en el mejor, promedio y peor caso.

Su funcionamiento se representa con la expresión T(n) = 2T(n/2) + O(n). Esto indica que la lista se divide en dos partes de manera recursiva hasta llegar a elementos individuales. Después, se combinan los elementos en orden. El proceso de división tiene aproximadamente log n niveles y en cada nivel la combinación requiere O(n).

## SICT0303: Implementa acciones científicas

El programa se encuentra dividido en cuatro archivos principales:

- **mascota.h:** contiene la definición de los datos de cada mascota (ID, nombre, especie, raza, edad y tamaño), además de sus respectivos métodos.
- **lista.h:** desarrolla la Lista Ligada, donde se almacenan las mascotas siguiendo el orden en que fueron registradas. También incluye la implementación de Merge Sort para ordenar el catálogo.
- **hash.h:** contiene la Tabla Hash que utiliza prueba lineal para resolver colisiones y permite encontrar mascotas mediante su ID.
- **main.cpp:** reúne las estructuras de datos y administra el menú principal. También se encarga de validar la información proporcionada por el usuario. Los campos de nombre, especie y raza únicamente permiten letras y espacios, mientras que el tamaño se selecciona desde un menú. Los registros se presentan en forma de tabla.

El programa también utiliza operaciones para leer y escribir archivos. Al iniciarse, obtiene los registros de `mascotas.csv` y construye las mascotas correspondientes. Si encuentra alguna línea con un formato incorrecto o un ID que ya se encuentra registrado, esa información se omite. Cuando se guardan los cambios, se reemplaza el contenido del archivo con todos los registros actuales de la lista, manteniendo los datos actualizados.

## SEG0701: Cultura digital

Este proyecto utiliza un programa computacional para representar la administración de un refugio de mascotas. Su funcionamiento permite mantener organizada la información de los animales, realizar consultas de manera rápida y facilitar la búsqueda de mascotas, contribuyendo a que el proceso de adopción sea más sencillo.

## Cómo compilar y ejecutar

El archivo `mascotas.csv` debe encontrarse en la misma carpeta que el programa. Cada registro debe respetar el siguiente formato:

```csv
id,nombre,especie,raza,edad,tamano
1,Luna,Perro,Labrador,3,Grande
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

Gabriela Estrada Guerrero :)
