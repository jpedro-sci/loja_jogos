# Loja Digital de Jogos (`loja_jogos`)

Este projeto modela o catálogo e a biblioteca de uma loja digital de jogos (tipo a Steam), evoluindo da Unidade I para uma arquitetura polimórfica em C++17. A loja comercializa diferentes tipos de produtos digitais — jogos completos, DLCs e assinaturas — que compartilham uma base comum, mas calculam seus preços finais e comportamentos de forma própria.

Os itens adquiridos pelo usuário são mantidos em uma `Biblioteca`, que assume a posse exclusiva de cada produto por meio de ponteiros inteligentes (`std::unique_ptr`) e protege a coleção contra modificações indevidas através de herança privada. Todas as garantias estruturais da hierarquia são verificadas em tempo de compilação pelo cabeçalho `contrato.hpp`.

## Como compilar e rodar

Requisitos: CMake 3.16+, compilador C++17 (GCC/Clang) e GNU Make.

```bash
make           # configura o CMake e compila o projeto
make roda      # compila e executa a demonstracao
make verifica  # compila com -Werror, executa e valida que a ultima linha e vivos=0
make limpa     # remove a pasta build/ 
```

## Classes do sistema

| Classe | Papel no domínio | Herança |
| :--- | :--- | :--- |
| `Produto` | Base abstrata de qualquer item vendido na loja; define a moldura `resumo()` e exige `tipo()` e `preco_final()`. | — (base abstrata) |
| `Baixavel` | Interface pura para produtos que exigem download (`tamanho_gb()` e `plataforma()`). | — (interface pura) |
| `Jogo` | Jogo completo da loja (`final`); controla os contadores estáticos `vivos` e `criados`. | Pública de `Produto` e `Baixavel` (herança múltipla) |
| `DLC` | Conteúdo adicional vinculado a um jogo base (`final`), com 10% de desconto sobre o preço base. | Pública de `Produto` |
| `Assinatura` | Plano recorrente por meses (`final`), sem download direto. | Pública de `Produto` |
| `Biblioteca` | Coleção de produtos do usuário; expõe apenas leitura, iteração e adição controlada via `+=`. | Privada de `std::vector<std::unique_ptr<Produto>>` |


# Saída do 'make roda'

=== 1. o acervo polimorfico ===
  [Jogo] Kingdom Come: Deliverance II - R$ 249.90
  [DLC] Phantom Liberty - R$ 89.91
  [Assinatura] Passe Mensal Indie - R$ 89.70

=== 2. os operadores ===
  [Jogo] Hollow Knight - R$ 46.99
  [DLC] The Following - R$ 53.91
  total na biblioteca (2 itens): R$ 100.90

=== 3. os contadores ===
  dentro do escopo: Jogo vivos=2 criados=4
  depois do escopo: Jogo vivos=0 criados=4
vivos=0