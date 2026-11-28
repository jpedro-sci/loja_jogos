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