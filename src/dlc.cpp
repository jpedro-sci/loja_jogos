#include "loja_jogos/dlc.hpp"

#include <utility>

namespace loja_jogos {

DLC::DLC(std::string titulo, double preco_base, std::string jogo_base)
    : Produto(std::move(titulo), preco_base), jogo_base_(std::move(jogo_base)) {}

const std::string& DLC::jogo_base() const {
    return jogo_base_;
}

std::string DLC::tipo() const {
    return "DLC";
}

double DLC::preco_final() const {
    // Desconto porque precisa do jogo base
    return preco_base() * 0.90;
}

}