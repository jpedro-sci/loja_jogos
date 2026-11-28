#ifndef LOJA_JOGOS_ASSINATURA_HPP
#define LOJA_JOGOS_ASSINATURA_HPP

#include "loja_jogos/produto.hpp"

#include <string>

namespace loja_jogos {

class Assinatura final : public Produto {
public:
    Assinatura(std::string titulo, double preco_mensal, int meses);

    int meses() const;

    std::string tipo() const override;
    double preco_final() const override;

private:
    int meses_;
};

}

#endif