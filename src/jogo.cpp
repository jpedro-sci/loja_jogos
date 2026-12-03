#include "loja_jogos/jogo.hpp"

#include <utility>

namespace loja_jogos {

Jogo::Jogo(std::string titulo, double preco_base, double tamanho_gb, std::string plataforma)
    : Produto(std::move(titulo), preco_base),
      tamanho_gb_(tamanho_gb),
      plataforma_(std::move(plataforma)) {}

std::string Jogo::tipo() const {
    return "Jogo";
}

double Jogo::preco_final() const {
    return preco_base();
}

double Jogo::tamanho_gb() const {
    return tamanho_gb_;
}

std::string Jogo::plataforma() const {
    return plataforma_;
}

}