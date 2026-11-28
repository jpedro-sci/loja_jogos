#ifndef LOJA_JOGOS_JOGO_HPP
#define LOJA_JOGOS_JOGO_HPP

#include "loja_jogos/baixavel.hpp"
#include "loja_jogos/produto.hpp"

#include <string>

namespace loja_jogos {

class Jogo final : public Produto, public Baixavel {
public:
    Jogo(std::string titulo, double preco_base, double tamanho_gb, std::string plataforma);
    ~Jogo() override;

    std::string tipo() const override;
    double preco_final() const override;

    double tamanho_gb() const override;
    std::string plataforma() const override;

    static int vivos();
    static int criados();

private:
    double tamanho_gb_;
    std::string plataforma_;

    static int vivos_;
    static int criados_;
};

}

#endif