#ifndef LOJA_JOGOS_BIBLIOTECA_HPP
#define LOJA_JOGOS_BIBLIOTECA_HPP

#include "loja_jogos/baixavel.hpp"
#include "loja_jogos/produto.hpp"

#include <memory>
#include <optional>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace loja_jogos {

template <typename T>
class Colecao : private std::vector<std::unique_ptr<T>> {
    static_assert(!std::is_pointer_v<T> && !std::is_reference_v<T>,
                  "T2: Colecao<T> exige o tipo do produto em si, nao ponteiro ou referencia, "
                  "pois a posse exclusiva e gerenciada via std::unique_ptr<T>.");
    static_assert(std::is_base_of_v<Produto, T>,
                  "T2: Colecao<T> so aceita tipos que derivam de Produto (itens vendidos na loja).");

    using Base = std::vector<std::unique_ptr<T>>;

public:
    using Base::size;
    using Base::empty;
    using Base::begin;
    using Base::end;
    using Base::cbegin;
    using Base::cend;

    Colecao& operator+=(std::unique_ptr<T> item) {
        if (item) {
            Base::push_back(std::move(item));
        }
        return *this;
    }

    double valor_total() const {
        double total = 0.0;
        for (const auto& item : *this) {
            if (item) {
                total += item->preco_final();
            }
        }
        return total;
    }

    std::optional<double> buscar_preco(std::string_view titulo) const {
        for (const auto& item : *this) {
            if (item && item->titulo() == titulo) {
                return item->preco_final();
            }
        }
        return std::nullopt;
    }

    double espaco_necessario_gb() const {
        if constexpr (std::is_base_of_v<Baixavel, T>) {
            double total = 0.0;
            for (const auto& item : *this) {
                if (item) {
                    total += item->tamanho_gb();
                }
            }
            return total;
        } else {
            return 0.0;
        }
    }
};

using Biblioteca = Colecao<Produto>;

}

#endif