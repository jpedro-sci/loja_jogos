#ifndef LOJA_JOGOS_CONTRATO_HPP
#define LOJA_JOGOS_CONTRATO_HPP

#include "loja_jogos/assinatura.hpp"
#include "loja_jogos/baixavel.hpp"
#include "loja_jogos/biblioteca.hpp"
#include "loja_jogos/dlc.hpp"
#include "loja_jogos/jogo.hpp"
#include "loja_jogos/produto.hpp"
#include "loja_jogos/erros.hpp"

#include <memory>
#include <type_traits>
#include <vector>

static_assert(std::is_abstract_v<loja_jogos::Produto>,
              "R5: Produto deve ser uma classe base abstrata.");

static_assert(std::has_virtual_destructor_v<loja_jogos::Produto>,
              "R5: Produto deve possuir destrutor virtual.");

static_assert(!std::is_copy_constructible_v<loja_jogos::Produto>,
              "R5: Produto nao pode ser copiavel (construtor de copia deletado).");
static_assert(!std::is_copy_assignable_v<loja_jogos::Produto>,
              "R5: Produto nao pode ser atribuivel por copia (operator= deletado).");

static_assert(sizeof(loja_jogos::Baixavel) == sizeof(void*),
              "R6: Baixavel deve ser uma interface pura, sem atributos de dados.");

static_assert(!std::is_abstract_v<loja_jogos::Jogo> && std::is_final_v<loja_jogos::Jogo>,
              "R7: Jogo deve ser concreta (nao abstrata) e marcada como final.");
static_assert(!std::is_abstract_v<loja_jogos::DLC> && std::is_final_v<loja_jogos::DLC>,
              "R7: DLC deve ser concreta (nao abstrata) e marcada como final.");
static_assert(!std::is_abstract_v<loja_jogos::Assinatura> && std::is_final_v<loja_jogos::Assinatura>,
              "R7: Assinatura deve ser concreta (nao abstrata) e marcada como final.");

static_assert(std::is_convertible_v<loja_jogos::Jogo*, loja_jogos::Produto*>,
              "R7: Jogo* deve converter para Produto* (heranca publica).");

static_assert(std::is_base_of_v<loja_jogos::Produto, loja_jogos::Jogo>,
              "R8: Jogo deve derivar da base abstrata Produto.");
static_assert(std::is_base_of_v<loja_jogos::Baixavel, loja_jogos::Jogo>,
              "R8: Jogo deve derivar da interface pura Baixavel.");

static_assert(
    std::is_base_of_v<std::vector<std::unique_ptr<loja_jogos::Produto>>, loja_jogos::Biblioteca>,
    "R9: Biblioteca deve derivar de std::vector<std::unique_ptr<Produto>>.");
static_assert(
    !std::is_convertible_v<loja_jogos::Biblioteca*, std::vector<std::unique_ptr<loja_jogos::Produto>>*>,
    "R9: Biblioteca* nao pode converter para std::vector* (a heranca deve ser privada).");


// Unidade III
static_assert(std::is_base_of_v<std::runtime_error, loja_jogos::ErroLoja>,
              "E1: ErroLoja deve derivar de std::runtime_error.");
static_assert(std::is_base_of_v<loja_jogos::ErroLoja, loja_jogos::ErroCatalogoInvalido>,
              "E1: ErroCatalogoInvalido deve derivar de ErroLoja.");
static_assert(std::is_base_of_v<loja_jogos::ErroLoja, loja_jogos::ErroProdutoIndisponivel>,
              "E1: ErroProdutoIndisponivel deve derivar de ErroLoja.");
static_assert(std::is_nothrow_copy_constructible_v<loja_jogos::ErroCatalogoInvalido>,
              "E1: ErroCatalogoInvalido nao pode lancar ao ser copiada.");
static_assert(std::is_nothrow_copy_constructible_v<loja_jogos::ErroProdutoIndisponivel>,
              "E1: ErroProdutoIndisponivel nao pode lancar ao ser copiada.");

#endif