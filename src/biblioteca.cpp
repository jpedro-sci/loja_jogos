#include "loja_jogos/biblioteca.hpp"

#include <utility>

namespace loja_jogos {

Biblioteca& Biblioteca::operator+=(std::unique_ptr<Produto> produto) {
    if (produto) {
        Base::push_back(std::move(produto));
    }
    return *this;
}

double Biblioteca::valor_total() const {
    double total = 0.0;
    for (const auto& item : *this) {
        if (item) {
            total += item->preco_final();
        }
    }
    return total;
}

}