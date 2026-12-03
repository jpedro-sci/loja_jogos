#ifndef LOJA_JOGOS_ERROS_HPP
#define LOJA_JOGOS_ERROS_HPP

#include "loja_jogos/jogo.hpp"

#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <variant>

namespace loja_jogos {

enum class MotivoRecusa {
    TituloVazio,
    PrecoNegativo,
    TamanhoInvalido,
    PlataformaInvalida
};

constexpr std::string_view descrever(MotivoRecusa motivo) noexcept {
    switch (motivo) {
        case MotivoRecusa::TituloVazio:
            return "Titulo do jogo nao pode ser vazio";
        case MotivoRecusa::PrecoNegativo:
            return "Preco do jogo nao pode ser negativo";
        case MotivoRecusa::TamanhoInvalido:
            return "Tamanho do download deve ser maior que zero";
        case MotivoRecusa::PlataformaInvalida:
            return "Plataforma informada nao e suportada";
    }
    return "Motivo desconhecido";
}

class ErroLoja : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ErroCatalogoInvalido : public ErroLoja {
public:
    explicit ErroCatalogoInvalido(MotivoRecusa motivo);

    MotivoRecusa motivo() const noexcept { return motivo_; }

private:
    MotivoRecusa motivo_;
};

class ErroProdutoIndisponivel : public ErroLoja {
public:
    explicit ErroProdutoIndisponivel(int codigo_produto);

    int codigo_produto() const noexcept { return codigo_produto_; }

private:
    int codigo_produto_;
};

std::variant<std::unique_ptr<Jogo>, MotivoRecusa>
criar_jogo(std::string titulo, double preco_base, double tamanho_gb, std::string plataforma);

std::unique_ptr<Jogo>
exigir_jogo(std::string titulo, double preco_base, double tamanho_gb, std::string plataforma);

std::string obter_chave_ativacao(int codigo_produto, bool servidor_disponivel);

}

#endif