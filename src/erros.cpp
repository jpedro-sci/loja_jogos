#include "loja_jogos/erros.hpp"

#include <utility>

namespace loja_jogos {

ErroCatalogoInvalido::ErroCatalogoInvalido(MotivoRecusa motivo)
    : ErroLoja(std::string("Catalogo invalido: ") + std::string(descrever(motivo))),
      motivo_(motivo) {}

ErroProdutoIndisponivel::ErroProdutoIndisponivel(int codigo_produto)
    : ErroLoja("Produto indisponivel para ativacao (codigo " + std::to_string(codigo_produto) + ")"),
      codigo_produto_(codigo_produto) {}

std::variant<std::unique_ptr<Jogo>, MotivoRecusa>
criar_jogo(std::string titulo, double preco_base, double tamanho_gb, std::string plataforma) {
    if (titulo.empty()) {
        return MotivoRecusa::TituloVazio;
    }
    if (preco_base < 0.0) {
        return MotivoRecusa::PrecoNegativo;
    }
    if (tamanho_gb <= 0.0) {
        return MotivoRecusa::TamanhoInvalido;
    }
    if (plataforma != "PC" && plataforma != "Console") {
        return MotivoRecusa::PlataformaInvalida;
    }
    return std::make_unique<Jogo>(std::move(titulo), preco_base, tamanho_gb, std::move(plataforma));
}

std::unique_ptr<Jogo>
exigir_jogo(std::string titulo, double preco_base, double tamanho_gb, std::string plataforma) {
    auto resultado = criar_jogo(std::move(titulo), preco_base, tamanho_gb, std::move(plataforma));
    if (std::holds_alternative<MotivoRecusa>(resultado)) {
        throw ErroCatalogoInvalido(std::get<MotivoRecusa>(resultado));
    }
    return std::move(std::get<std::unique_ptr<Jogo>>(resultado));
}

std::string obter_chave_ativacao(int codigo_produto, bool servidor_disponivel) {
    if (!servidor_disponivel || codigo_produto <= 0) {
        throw ErroProdutoIndisponivel(codigo_produto);
    }
    return "KEY-" + std::to_string(codigo_produto) + "-OK";
}

}