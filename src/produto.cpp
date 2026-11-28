#include "loja_jogos/produto.hpp"
#include <ostream>
#include <iomanip>
#include <sstream>
#include <utility>

namespace loja_jogos {

std::ostream& operator<<(std::ostream& os, const Produto& produto) {
    return os << produto.resumo();
}

Produto::Produto(std::string titulo, double preco_base)
    : titulo_(std::move(titulo)), preco_base_(preco_base) {}

const std::string& Produto::titulo() const {
    return titulo_;
}

double Produto::preco_base() const {
    return preco_base_;
}

std::string Produto::resumo() const {
    std::ostringstream oss;
    oss << "[" << tipo() << "] " << titulo_
        << " - R$ " << std::fixed << std::setprecision(2) << preco_final();
    return oss.str();
}

}