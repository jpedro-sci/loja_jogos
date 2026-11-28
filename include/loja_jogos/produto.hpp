#ifndef LOJA_JOGOS_PRODUTO_HPP
#define LOJA_JOGOS_PRODUTO_HPP

#include <iosfwd>
#include <string>

namespace loja_jogos {

class Produto {
public:
    Produto(std::string titulo, double preco_base);
    virtual ~Produto() = default;

    Produto(const Produto&) = delete;
    Produto& operator=(const Produto&) = delete;

    const std::string& titulo() const;
    double preco_base() const;

    //R11
    std::string resumo() const;

    //R5
    virtual std::string tipo() const = 0;
    virtual double preco_final() const = 0;

private:
    std::string titulo_;
    double preco_base_;
};

std::ostream& operator<<(std::ostream& os, const Produto& produto);

} 

#endif