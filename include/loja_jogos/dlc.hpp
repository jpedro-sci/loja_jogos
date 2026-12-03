#ifndef LOJA_JOGOS_DLC_HPP
#define LOJA_JOGOS_DLC_HPP

#include "loja_jogos/contador_de_instancias.hpp"
#include "loja_jogos/produto.hpp"

#include <string>

namespace loja_jogos {

class DLC final : public Produto, public ContadorDeInstancias<DLC> {
public:
    DLC(std::string titulo, double preco_base, std::string jogo_base);

    const std::string& jogo_base() const;

    std::string tipo() const override;
    double preco_final() const override;

private:
    std::string jogo_base_;
};

}

#endif