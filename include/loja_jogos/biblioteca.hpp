#ifndef LOJA_JOGOS_BIBLIOTECA_HPP
#define LOJA_JOGOS_BIBLIOTECA_HPP

#include "loja_jogos/produto.hpp"

#include <memory>
#include <vector>

namespace loja_jogos {

class Biblioteca : private std::vector<std::unique_ptr<Produto>> {
    using Base = std::vector<std::unique_ptr<Produto>>;

public:
    using Base::size;
    using Base::empty;
    using Base::begin;
    using Base::end;
    using Base::cbegin;
    using Base::cend;

    Biblioteca& operator+=(std::unique_ptr<Produto> produto);

    double valor_total() const;
};

}

#endif