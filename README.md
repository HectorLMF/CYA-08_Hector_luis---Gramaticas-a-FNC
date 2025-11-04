# Grammar to CNF Converter

Un convertidor de gramáticas libres de contexto a Forma Normal de Chomsky (CNF) implementado en C++17 con una arquitectura modular y bien estructurada.

## 📋 Modo de Uso

### Compilación

```bash
# Compilación principal
make all

# Versión con símbolos de debug
make debug
```

### Ejecución

```bash
# Sintaxis básica
./Grammar2CNF input.gra output.gra

# Con salida detallada
./Grammar2CNF input.gra output.gra --verbose

# Mostrar ayuda
./Grammar2CNF --help
```

### Ejemplo

```bash
# Convertir gramática de prueba
./Grammar2CNF GramaticaTest.txt OutputCNF.gra --verbose
```

## 🏗️ Arquitectura del Proyecto

El proyecto está organizado en paquetes siguiendo principios de diseño orientado a objetos:

### 📦 Paquete Model (`include/model/` y `src/model/`)

Contiene las clases fundamentales que representan los elementos de una gramática:

#### `Symbol`
- **Propósito**: Representa un símbolo (terminal o no terminal) con type safety
- **Funciones principales**:
  - `Symbol(value, type)`: Constructor con tipo específico
  - `isTerminal()`, `isNonTerminal()`: Verificación de tipo
  - `getValue()`: Obtener representación string
  - Operadores de comparación para uso en contenedores STL

#### `Production`
- **Propósito**: Representa una regla de producción A → α
- **Funciones principales**:
  - `Production(left, right)`: Constructor con lado izquierdo y derecho
  - `isEpsilonProduction()`: Detecta producciones ε
  - `isUnitProduction()`: Detecta producciones unitarias
  - `isInCNF()`: Verifica si está en forma CNF
  - `toString()`: Representación legible

#### `Grammar`
- **Propósito**: Representa una gramática libre de contexto completa
- **Funciones principales**:
  - Gestión de símbolos terminales y no terminales
  - Gestión de producciones
  - `getReachableSymbols()`: Análisis de alcanzabilidad
  - `isInCNF()`: Verificación de forma CNF
  - `isValid()`: Validación de consistencia
  - `toString()`: Representación completa

### 📦 Paquete I/O (`include/io/` y `src/io/`)

Maneja la entrada y salida de gramáticas usando el patrón Strategy:

#### `GrammarFileHandler` (Interface)
- **Propósito**: Define el contrato para manejo de archivos
- **Funciones principales**:
  - `loadFromFile()`: Carga gramática desde archivo
  - `saveToFile()`: Guarda gramática a archivo
  - `getFormatDescription()`: Descripción del formato

#### `GraFileHandler`
- **Propósito**: Implementación específica para formato .gra
- **Funciones principales**:
  - Parseo robusto del formato .gra
  - Validación de formato durante carga
  - Manejo de errores detallado
  - **Formato .gra**:
    ```
    <num_terminales>
    <terminal_1>
    ...
    <num_no_terminales>
    <no_terminal_1>
    ...
    <num_producciones>
    <lado_izq> <lado_der_1> <lado_der_2> ...
    ...
    ```

### 📦 Paquete Converter (`include/converter/` y `src/converter/`)

Implementa las transformaciones necesarias para conversión CNF usando el patrón Template Method:

#### `GrammarTransformer` (Base abstracta)
- **Propósito**: Define la estructura común de todas las transformaciones
- **Funciones principales**:
  - `transform()`: Método abstracto para aplicar transformación
  - `validateGrammar()`: Validación previa
  - `logProgress()`: Logging consistente

#### `UnreachableSymbolRemover`
- **Propósito**: Elimina símbolos no alcanzables desde el símbolo inicial
- **Algoritmo**: DFS desde símbolo inicial para encontrar símbolos accesibles
- **Funciones principales**:
  - `findReachableSymbols()`: Encuentra símbolos alcanzables
  - `removeUnreachableProductions()`: Elimina producciones inaccesibles
  - `updateSymbolSets()`: Actualiza conjuntos de símbolos

#### `EpsilonProductionRemover`
- **Propósito**: Elimina producciones épsilon (A → ε)
- **Algoritmo**: 
  1. Encuentra símbolos anulables
  2. Genera nuevas producciones sin épsilon
  3. Elimina producciones épsilon originales
- **Funciones principales**:
  - `findNullableSymbols()`: Encuentra símbolos que pueden derivar ε
  - `generateNewProductions()`: Crea producciones equivalentes sin ε
  - `generateProductionCombinations()`: Genera todas las combinaciones

#### `UnitProductionRemover`
- **Propósito**: Elimina producciones unitarias (A → B donde B es no terminal)
- **Algoritmo**:
  1. Encuentra pares unitarios transitivos
  2. Genera producciones equivalentes no unitarias
  3. Elimina producciones unitarias originales
- **Funciones principales**:
  - `findUnitPairs()`: Encuentra pares unitarios (A, B) donde A →* B
  - `generateNonUnitProductions()`: Crea producciones no unitarias equivalentes

#### `CNFConverter`
- **Propósito**: Convierte a formato CNF final (A → BC o A → a)
- **Algoritmo**:
  1. Reemplaza terminales en producciones mixtas
  2. Divide producciones largas en binarias
- **Funciones principales**:
  - `replaceTerminalsWithNonTerminals()`: Crea no terminales para terminales
  - `splitLongProductions()`: Divide producciones > 2 símbolos
  - `createTerminalNonTerminal()`: Genera no terminales T1, T2, ...
  - `createIntermediateNonTerminal()`: Genera no terminales N1, N2, ...

#### `GrammarCNFPipeline`
- **Propósito**: Orquesta el proceso completo de conversión CNF
- **Pipeline**:
  1. Eliminar símbolos no alcanzables
  2. Eliminar producciones épsilon
  3. Eliminar producciones unitarias
  4. Convertir a formato CNF
- **Funciones principales**:
  - `convertToCNF()`: Ejecuta pipeline completo
  - `validateInputGrammar()`: Validación entrada
  - `validateOutputGrammar()`: Validación salida

## 🛠️ Características Técnicas

### Características Técnicas

1. **Strategy Pattern**: Para manejo de diferentes formatos de archivo
2. **Template Method Pattern**: Para estructura común de transformaciones
3. **Pipeline Pattern**: Para secuencia de transformaciones CNF
4. **RAII**: Para gestión automática de recursos

### Características del Proyecto

- ✅ **Arquitectura modular**: Separación clara de responsabilidades
- ✅ **Type safety**: Clases específicas para conceptos del dominio
- ✅ **Manejo de errores robusto**: Validación en cada etapa
- ✅ **Logging detallado**: Seguimiento del proceso de conversión
- ✅ **Documentación completa**: Comentarios Doxygen en toda la API
- ✅ **Testing**: Validación automática de funcionalidad
- ✅ **Flexibilidad**: Fácil extensión para nuevos formatos o transformaciones

### Estándares de Código

- **C++17**: Uso de características modernas del lenguaje
- **Const correctness**: Métodos const donde corresponde
- **RAII**: Gestión automática de memoria
- **Namespaces**: Organización lógica del código
- **Exception safety**: Manejo robusto de excepciones

## 🧪 Testing y Validación

### Comandos de Testing

```bash
# Test programa
make test

# Formatear código
make format

# Generar documentación
make docs
```

### Validaciones Implementadas

1. **Validación de entrada**: Gramática bien formada
2. **Validación de etapas**: Consistencia en cada transformación
3. **Validación de salida**: Verificación CNF correcta
4. **Testing funcional**: Verificación completa de equivalencia

## 📚 Documentación

### Generar Documentación

```bash
make docs
```

La documentación se genera en `docs/html/index.html` usando Doxygen.

### Estructura de Documentación

- **API Reference**: Documentación completa de clases y métodos
- **Architecture Overview**: Diagramas de clases y dependencias
- **Usage Examples**: Ejemplos de uso de cada componente

## 🚀 Extensibilidad

### Añadir Nuevas Transformaciones

1. Heredar de `GrammarTransformer`
2. Implementar `transform()`, `getName()`, `getDescription()`
3. Añadir al pipeline en `GrammarCNFPipeline`

### Añadir Nuevos Formatos

1. Heredar de `GrammarFileHandler`
2. Implementar `loadFromFile()` y `saveToFile()`
3. Usar en `main()` según necesidad

## 📄 Licencia y Créditos

Proyecto desarrollado para la asignatura de Computabilidad y Algoritmia (CyA) 2025-2026, Práctica 8.

### Estructura de Archivos

```
├── include/                 # Headers organizados por paquete
│   ├── model/              # Clases del modelo de datos
│   ├── io/                 # Interfaces y clases de I/O
│   └── converter/          # Transformaciones CNF
├── src/                    # Implementaciones
│   ├── model/
│   ├── io/
│   └── converter/
├── docs/                   # Documentación generada
├── Makefile               # Build system
├── main.cpp              # Punto de entrada del programa
└── README.md              # Esta documentación
```
