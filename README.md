# Sistema de Oclusão de Objetos 2D

Implementação de um sistema para calcular a visibilidade de objetos 2D considerando oclusão por profundidade.

## Estrutura do Projeto

```
TP/
├── src/           # Código fonte
│   ├── main.cpp   # Programa principal
│   ├── Objeto.cpp # Implementação da classe Objeto
│   └── Cena.cpp   # Implementação da classe Cena
├── include/       # Headers
│   ├── Objeto.h   # Interface da classe Objeto
│   └── Cena.h     # Interface da classe Cena
├── Makefile       # Build para Linux
├── build.bat      # Build para Windows
└── README.md      # Este arquivo
```

## Compilação

### Linux/macOS
```bash
make all
```

### Windows
```cmd
build.bat
```

## Uso

```bash
./bin/tp1.out < entrada.txt
```

## Formato de Entrada

- `O id x y largura` - Cria objeto
- `M tempo id x y` - Move objeto
- `C tempo` - Gera saída da cena

## Formato de Saída

- `S tempo id inicio fim` - Segmento visível do objeto

## Características Técnicas

- **Linguagem**: C++11
- **Estruturas**: Arrays dinâmicos manuais (sem STL)
- **Algoritmo**: Ordenação por profundidade (Y) e cálculo de oclusão
- **Precisão**: 2 casas decimais na saída