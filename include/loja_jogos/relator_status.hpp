#ifndef LOJA_JOGOS_RELATOR_STATUS_HPP
#define LOJA_JOGOS_RELATOR_STATUS_HPP

#include <string>

namespace loja_jogos {

class RelatorStatus {
public:
    virtual ~RelatorStatus() = default;

    virtual void exibir_status(const std::string& mensagem) = 0;
    virtual void atualizar_catalogo() = 0;
};

}

#endif
