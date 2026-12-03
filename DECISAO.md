# Decisões de Projeto

## 1. Por que a base é abstrata?
Na loja, não existe um produto genérico a venda, todo item precisa ser um jogo, uma DLC ou uma assinatura. Por isso, `tipo()` e `preco_final()` não fazem sentido na base `Produto` se tivessem um corpo padrão como retornar `preco_base` ou uma string vazia, o sistema permitiria instanciar e vender itens incompletos, alrm de esconder bugs caso uma nova classe derivada esquecesse de implementar sua regra de cobrança.

## 2. Por que cada herança é da forma que é?

- **Pública (`Jogo`, `DLC` e `Assinatura` de `Produto`):** todo jogo, DLC ou assinatura *é um* produto da loja, então pode ser guardado no mesmo acervo e tratado polimorficamente por `Produto*`.

- **Múltipla (`Jogo` de `Produto` e `Baixavel`):** um jogo *é um* produto e *cumpre o contrato* de poder ser baixado (`tamanho_gb()` e `plataforma()`), diferente de uma assinatura, que apenas libera acesso; como `Baixavel` não tem atributos, a herança múltipla não gera ambiguidade de estado.

- **Privada (`Biblioteca` de `std::vector<std::unique_ptr<Produto>>`):** uma biblioteca *é feita com* um vetor, mas não *é um* vetor. Deixei de expor operações destrutivas ou arbitrárias como `erase`, `clear`, `pop_back` e `insert` para impedir que código externo apague jogos comprados ou insira itens fora da regra do operador `+=`.

## 3. Quem é dono de quê?
Cada `Produto` tem um único dono, expresso no tipo `std::unique_ptr<Produto>`. Na seção 1, o vetor `acervo` é o dono dos produtos e os destrói automaticamente ao sair do escopo; nas seções 2 e 3, a `Biblioteca` recebe a posse via `std::move` no `operator+=` e destrói todos os seus produtos quando a própria biblioteca é destruída. Como `Produto` tem destrutor virtual, o destrutor correto de `Jogo` roda e decrementa `vivos_` até zero.

## 4. Por que cada operador é membro ou livre?
- `operator<<` é **função livre** porque o operando da esquerda é `std::ostream` (`std::cout << *item`), uma classe da biblioteca padrão que não posso modificar para adicionar métodos membros.
- `operator+=` é **membro de `Biblioteca`** porque o operando da esquerda é a própria biblioteca sendo modificada (`bib += std::make_unique<Jogo>(...)`), precisando acessar o vetor base privado e devolver `Biblioteca&`.

## Uso de Assistente de IA
Utilizei o **Gemini** como apoio passo a passo para revisar a modelagem da hierarquia, configurar o ambiente de compilação (CMake, Makefile e WSL) e conferir se todos os requisitos da rubrica estavam cobertos e os markdowns. Durante o processo, o assistente inicialmente sugeriu comandos de shell Linux (`mkdir -p`) que falharam no PowerShell do Windows e montou o primeiro `Makefile` sem fixar o gerador `-G "Unix Makefiles"`, o que fez o CMake tentar usar `NMake` e falhar; também precisamos migrar a execução para o WSL porque o Controle Inteligente de Aplicativos do Windows bloqueou o `.exe` local.

---

# Unidade III

## 5. Por que a sua classe virou um template?
Na loja digital, o usuário possui uma `Biblioteca` heterogênea (`Colecao<Produto>`), mas o sistema também precisa de coleções homogêneas específicas, como uma lista apenas de jogos instaláveis (`Colecao<Jogo>`) ou um catálogo separado de expansões (`Colecao<DLC>`), compartilhando a mesma posse exclusiva via `std::unique_ptr`, herança privada, cálculo de valor total e busca por título. Sem o template `Colecao<T>`, eu teria copiado a classe `Biblioteca` duas ou três vezes mudando apenas o tipo armazenado.

## 6. Qual a razão de domínio de cada restrição?
- `!std::is_pointer_v<T> && !std::is_reference_v<T>`: impede instanciar a coleção com ponteiros crus ou referências (como `Colecao<Jogo*>` ou `Colecao<Produto&>`), o que violaria a posse exclusiva gerenciada por `std::unique_ptr<T>` e permitiria ponteiros sem dono ou referências inválidas no catálogo.
- `std::is_base_of_v<Produto, T>`: garante que a coleção armazene apenas itens comercializáveis da loja (`Produto` e suas derivadas); instanciar com um tipo alheio ao domínio (como `int`) não tem significado comercial e quebraria operações como `titulo()` e `preco_final()`.

## 7. Por que cada operação de erro tem a forma que tem?
- `std::optional<double>` (`buscar_preco`): quem busca um título na coleção pode seguir normalmente se o item não estiver presente (por exemplo, exibindo que não foi encontrado), pois a ausência é uma resposta esperada e não um erro.
- `std::variant<std::unique_ptr<Jogo>, MotivoRecusa>` (`criar_jogo`): quem tenta cadastrar um jogo precisa saber exatamente qual regra de negócio falhou (`TituloVazio`, `PrecoNegativo`, `TamanhoInvalido` ou `PlataformaInvalida`) para escolher o caminho de correção ou informar o usuário.
- Exceções (`ErroCatalogoInvalido` em `exigir_jogo` e `ErroProdutoIndisponivel` em `obter_chave_ativacao`): quando a assinatura promete devolver um `Jogo` válido ou uma chave de ativação pronta e a falha impede cumprir o contrato sem alternativa local, a forma do erro segue a promessa da assinatura e desenrola a pilha levando o dado estruturado (`motivo()` ou `codigo_produto()`).

## 8. Por que a base do CRTP não é virtual, e por que o construtor é protegido?
`ContadorDeInstancias<T>` não é uma interface polimórfica do domínio — nenhum trecho do sistema manipula jogos ou DLCs através de um ponteiro `ContadorDeInstancias<Jogo>*`; ela apenas injeta contadores estáticos separados por classe concreta. Por isso, não precisa de destrutor virtual (evitando custo de vtable e despacho dinâmico nessa base) e declara construtores e destrutor como `protected` para impedir que código externo instancie ou destrua um contador isolado fora de `Jogo` ou `DLC`.

## O que o compilador disse

### Quebra 1: instanciar `Colecao<T>` com tipo proibido (`Colecao<int>`)
Disparou o segundo `static_assert` (`std::is_base_of_v<Produto, T>`), barrando `int` direto na definição do template:

```text
In file included from /mnt/c/Users/joaop/loja_jogos/src/main.cpp:2:
/mnt/c/Users/joaop/loja_jogos/include/loja_jogos/biblioteca.hpp: In instantiation of ‘class loja_jogos::Colecao<int>’:
/mnt/c/Users/joaop/loja_jogos/src/main.cpp:56:22:   required from here
   56 |         Colecao<int> invalida;
      |                      ^~~~~~~~
/mnt/c/Users/joaop/loja_jogos/include/loja_jogos/biblioteca.hpp:21:24: error: static assertion failed: T2: Colecao<T> so aceita tipos que derivam de Produto (itens vendidos na loja).
   21 |     static_assert(std::is_base_of_v<Produto, T>,
      |                   ~~~~~^~~~~~~~~~~~~~~~~~~~~~~~
/mnt/c/Users/joaop/loja_jogos/include/loja_jogos/biblioteca.hpp:21:24: note: ‘std::is_base_of_v<loja_jogos::Produto, int>’ evaluates to false
```

### Quebra 2: trocar `if constexpr` por `if` comum em `espaco_necessario_gb()`
Sem o `constexpr`, o compilador tenta validar o ramo verdadeiro mesmo quando `T` não herda de `Baixavel`. Para `T = loja_jogos::Jogo` os dois ramos compilam (pois `Jogo` implementa `tamanho_gb()` e o `else` apenas retorna `0.0`), mas para `T = loja_jogos::Produto` o ramo verdadeiro deixa de valer:

```text
/mnt/c/Users/joaop/loja_jogos/include/loja_jogos/biblioteca.hpp: In instantiation of ‘double loja_jogos::Colecao<T>::espaco_necessario_gb() const [with T = loja_jogos::Produto]’:
/mnt/c/Users/joaop/loja_jogos/src/main.cpp:69:51:   required from here
   69 |                   << mix_loja.espaco_necessario_gb() << " GB\n";
      |                      ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~
/mnt/c/Users/joaop/loja_jogos/include/loja_jogos/biblioteca.hpp:65:36: error: ‘class loja_jogos::Produto’ has no member named ‘tamanho_gb’
   65 |                     total += item->tamanho_gb();
      |                              ~~~~~~^~~~~~~~~~
```

### Quebra 3: acrescentar `RegiaoBloqueada` em `MotivoRecusa` sem tratar no `switch`
O aviso `[-Werror=switch]` (promovido a erro pelo `-Werror`) acusou imediatamente o enumerador esquecido:

```text
In file included from /mnt/c/Users/joaop/loja_jogos/src/erros.cpp:1:
/mnt/c/Users/joaop/loja_jogos/include/loja_jogos/erros.hpp: In function ‘constexpr std::string_view loja_jogos::descrever(MotivoRecusa)’:
/mnt/c/Users/joaop/loja_jogos/include/loja_jogos/erros.hpp:23:12: error: enumeration value ‘RegiaoBloqueada’ not handled in switch [-Werror=switch]
   23 |     switch (motivo) {
      |            ^
cc1plus: all warnings being treated as errors
```

## Uso de Assistente de IA (Unidade III)
Continuei usando o **Gemini** como apoio passo a passo para planejar a generalização de `Biblioteca` em `Colecao<T>`, implementar o CRTP e revisar os requisitos de tratamento de erros. Na primeira versão do `src/main.cpp` da Unidade III, o assistente esqueceu de somar os contadores das duas classes do CRTP (`Jogo::vivos() + DLC::vivos()`) na linha final `vivos=0`, deixando apenas `Jogo::vivos()`, o que foi corrigido antes da entrega final.