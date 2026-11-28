#ifndef LOJA_JOGOS_CONTRATO_HPP
#define LOJA_JOGOS_CONTRATO_HPP

#include "loja_jogos/assinatura.hpp"
#include "loja_jogos/baixavel.hpp"
#include "loja_jogos/biblioteca.hpp"
#include "loja_jogos/dlc.hpp"
#include "loja_jogos/jogo.hpp"
#include "loja_jogos/produto.hpp"

#include <memory>
#include <type_traits>
#include <vector>

// (a) A base e abstrata (R5)
static_assert(std::is_abstract_v<loja_jogos::Produto>,
              "R5: Produto deve ser uma classe base abstrata.");

// (b) A base tem destrutor virtual (R5)
static_assert(std::has_virtual_destructor_v<loja_jogos::Produto>,
              "R5: Produto deve possuir destrutor virtual.");

// (c) A base nao e copiavel (R5)
static_assert(!std::is_copy_constructible_v<loja_jogos::Produto>,
              "R5: Produto nao pode ser copiavel (construtor de copia deletado).");
static_assert(!std::is_copy_assignable_v<loja_jogos::Produto>,
              "R5: Produto nao pode ser atribuivel por copia (operator= deletado).");

// (d) A interface pura nao tem dado algum (R6)
static_assert(sizeof(loja_jogos::Baixavel) == sizeof(void*),
              "R6: Baixavel deve ser uma interface pura, sem atributos de dados.");

// (e) As concretas nao sao abstratas e sao final (R7)
static_assert(!std::is_abstract_v<loja_jogos::Jogo> && std::is_final_v<loja_jogos::Jogo>,
              "R7: Jogo deve ser concreta (nao abstrata) e marcada como final.");
static_assert(!std::is_abstract_v<loja_jogos::DLC> && std::is_final_v<loja_jogos::DLC>,
              "R7: DLC deve ser concreta (nao abstrata) e marcada como final.");
static_assert(!std::is_abstract_v<loja_jogos::Assinatura> && std::is_final_v<loja_jogos::Assinatura>,
              "R7: Assinatura deve ser concreta (nao abstrata) e marcada como final.");

// (f) A concreta converte para a base, heranca publica (R7)
static_assert(std::is_convertible_v<loja_jogos::Jogo*, loja_jogos::Produto*>,
              "R7: Jogo* deve converter para Produto* (heranca publica).");

// (g) A classe de heranca multipla deriva das duas bases (R8)
static_assert(std::is_base_of_v<loja_jogos::Produto, loja_jogos::Jogo>,
              "R8: Jogo deve derivar da base abstrata Produto.");
static_assert(std::is_base_of_v<loja_jogos::Baixavel, loja_jogos::Jogo>,
              "R8: Jogo deve derivar da interface pura Baixavel.");

// (h) A classe de R9 deriva do conteiner (heranca privada)
static_assert(
    std::is_base_of_v<std::vector<std::unique_ptr<loja_jogos::Produto>>, loja_jogos::Biblioteca>,
    "R9: Biblioteca deve derivar de std::vector<std::unique_ptr<Produto>>.");
static_assert(
    !std::is_convertible_v<loja_jogos::Biblioteca*, std::vector<std::unique_ptr<loja_jogos::Produto>>*>,
    "R9: Biblioteca* nao pode converter para std::vector* (a heranca deve ser privada).");

#endif