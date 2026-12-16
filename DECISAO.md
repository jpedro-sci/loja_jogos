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


# Unidade III

## 9. O que mudou de lugar no seu código para que a GUI fosse possível?
A separação entre a biblioteca de domínio (`loja_nucleo`) e o executável do terminal (`loja_jogos`) já existia no `CMakeLists.txt` desde a Unidade II, e a função `descrever(MotivoRecusa)` já morava no núcleo em `include/loja_jogos/erros.hpp`, então nenhuma regra de negócio precisou sair do `src/main.cpp`. Para ligar os dois front-ends ao mesmo contrato, adicionei apenas a interface pura `RelatorStatus` no núcleo (`include/loja_jogos/relator_status.hpp`) — implementada por `TerminalLoja` no terminal e por `JanelaLoja` na GUI — e movi a lista de flags com `-Werror` para a variável `LOJA_AVISOS` no `CMakeLists.txt` para aplicá-la nos três alvos.

## 10. Como se liga e desliga a GUI, e o que acontece com o `find_package` quando ela está desligada?
O controle é feito pela opção `COM_GUI` no `CMakeLists.txt` (ligada por padrão). Para compilar com a GUI, usa-se `cmake -S . -B build -G "Unix Makefiles" -DCOM_GUI=ON` (ou `make`); para desligar, usa-se `cmake -S . -B build -G "Unix Makefiles" -DCOM_GUI=OFF` (ou `make sem_gui`). Com `COM_GUI=OFF`, todo o bloco `if(COM_GUI)` é ignorado, portanto o `find_package(Qt6 REQUIRED COMPONENTS Widgets)` não chega a ser chamado, o `CMAKE_AUTOMOC` não é ativado e `loja_nucleo` + `loja_jogos` compilam normalmente mesmo sem o Qt instalado.

## 11. O Qt cria widgets com `new` e você não escreve `delete`. Isso contradiz o que você aprendeu sobre posse?
Não contradiz: a árvore de objetos do Qt é outra disciplina de posse determinística, assim como `std::unique_ptr`. Ao passar `this` como pai no construtor dos `QLineEdit`, `QPushButton`, `QListWidget`, `QLabel` e `QVBoxLayout`, a posse desses widgets passa para `JanelaLoja`, que os destrói automaticamente ao ser destruída. No meu projeto, a fronteira fica dentro de `JanelaLoja`: ela é dona dos widgets pela árvore de objetos do Qt e guarda o membro `catalogo_` (`Colecao<Jogo>`), enquanto `catalogo_` é o único dono dos objetos `Jogo` via `std::unique_ptr<Jogo>`; quando `atualizar_catalogo()` preenche a `QListWidget`, ela apenas lê `item->resumo()` e converte o texto para `QString`, sem transferir posse entre o núcleo e o Qt.

## 12. O Qt proíbe duas bases `QObject` em vez de resolvê-las com herança virtual. Por quê?
A proibição é de domínio, não de linguagem: cada `QObject` representa uma identidade única dentro do framework, carregando nome, ponteiro para o pai na árvore de objetos, lista de filhos e tabela de conexões de signals e slots. Se uma classe derivasse de duas subclasses de `QObject`, ela teria duas identidades e dois ciclos de vida concorrentes para algo que deveria ser uma única entidade na tela — tornando ambíguo quem é o pai real do objeto ou qual tabela recebe os sinais —, então o Qt escolhe proibir o caso no `moc` em vez de tentar mesclá-lo com herança virtual.

## O que o compilador disse

### Quebra 1: desligar o `CMAKE_AUTOMOC` no `CMakeLists.txt`
O erro aconteceu na etapa de **ligação** (`ld`), pois o `moc` não gerou as definições dos membros declarados pela macro `Q_OBJECT`:

```text
[100%] Linking CXX executable loja_jogos_gui
/usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/loja_jogos_gui.dir/src/gui/main_gui.cpp.o: in function `JanelaLoja::~JanelaLoja()':
main_gui.cpp:(.text._ZN10JanelaLojaD2Ev[_ZN10JanelaLojaD5Ev]+0x13): undefined reference to `vtable for JanelaLoja'
/usr/bin/x86_64-linux-gnu-ld.bfd: CMakeFiles/loja_jogos_gui.dir/src/gui/janela_loja.cpp.o: in function `JanelaLoja::JanelaLoja(QWidget*)':
janela_loja.cpp:(.text+0x77): undefined reference to `vtable for JanelaLoja'
collect2: error: ld returned 1 exit status

### Quebra 2: inverter a ordem das bases em `JanelaLoja` (`RelatorStatus` antes de `QWidget`)
O `moc` presumiu que a primeira base era a classe do Qt e gerou código procurando `staticMetaObject` dentro de `loja_jogos::RelatorStatus`:

```text
/mnt/c/Users/joaop/loja_jogos/build/loja_jogos_gui_autogen/MXUWEOXILK/moc_janela_loja.cpp:61:61: error: ‘staticMetaObject’ is not a member of ‘loja_jogos::RelatorStatus’
   61 |     QMetaObject::SuperData::link<loja_jogos::RelatorStatus::staticMetaObject>(),
      |                                                             ^~~~~~~~~~~~~~~~
```

### Quebra 3: derivar `QuebraDiamante` de `QWidget` e `QLabel`
Primeiro o `moc` emitiu um aviso explícito dizendo que herdar de duas subclasses de `QObject` não é suportado; em seguida, o compilador falhou apontando a ambiguidade da base `QObject` (e de `QWidget`):

```text
AutoMoc: /mnt/c/Users/joaop/loja_jogos/src/gui/janela_loja.hpp:45:1: warning: Class QuebraDiamante inherits from two QObject subclasses QWidget and QLabel. This is not supported!
```

```text
/mnt/c/Users/joaop/loja_jogos/build/loja_jogos_gui_autogen/MXUWEOXILK/../../../src/gui/janela_loja.hpp:43:7: error: direct base ‘QWidget’ inaccessible in ‘QuebraDiamante’ due to ambiguity [-Werror=inaccessible-base]
   43 | class QuebraDiamante : public QWidget, public QLabel {
      |       ^~~~~~~~~~~~~~
/mnt/c/Users/joaop/loja_jogos/build/loja_jogos_gui_autogen/MXUWEOXILK/moc_janela_loja.cpp:148:48: error: ‘QObject’ is an ambiguous base of ‘QuebraDiamante’
  148 |     auto *_t = static_cast<QuebraDiamante *>(_o);
      |                                                ^
```

## Uso de Assistente de IA (Unidade III)
Usei o **Gemini** para estruturar a opção `COM_GUI` no `CMakeLists.txt`, montar a janela `JanelaLoja` em Qt 6 Widgets ligada à `Colecao<Jogo>`, `criar_jogo` e `exigir_jogo`, e revisar o roteiro das três quebras e do `DECISAO.md`. Antes de finalizar, conferi localmente no WSL que o código usa apenas `connect` moderno com ponteiro-para-membro, que `CMAKE_AUTOMOC` e `find_package(Qt6 ...)` ficam isolados dentro do `if(COM_GUI)`, e que nenhum arquivo do núcleo referencia tipos do Qt.
