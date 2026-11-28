#ifndef LOJA_JOGOS_BAIXAVEL_HPP
#define LOJA_JOGOS_BAIXAVEL_HPP

#include <string>

namespace loja_jogos {

class Baixavel {
public:
    virtual ~Baixavel() = default;

    virtual double tamanho_gb() const = 0;
    virtual std::string plataforma() const = 0;
};

}

#endif