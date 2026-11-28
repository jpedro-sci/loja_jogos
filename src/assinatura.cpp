#include "loja_jogos/assinatura.hpp"

#include <utility>

namespace loja_jogos {

Assinatura::Assinatura(std::string titulo, double preco_mensal, int meses)
    : Produto(std::move(titulo), preco_mensal), meses_(meses) {}

int Assinatura::meses() const {
    return meses_;
}

std::string Assinatura::tipo() const {
    return "Assinatura";
}

double Assinatura::preco_final() const {
    return preco_base() * static_cast<double>(meses_);
}

}