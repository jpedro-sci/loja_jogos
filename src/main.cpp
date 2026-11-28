#include "loja_jogos/assinatura.hpp"
#include "loja_jogos/biblioteca.hpp"
#include "loja_jogos/contrato.hpp"
#include "loja_jogos/dlc.hpp"
#include "loja_jogos/jogo.hpp"
#include "loja_jogos/produto.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>

int main() {
    using namespace loja_jogos;

    std::cout << "=== 1. o acervo polimorfico ===\n";
    {
        std::vector<std::unique_ptr<Produto>> acervo;
        acervo.push_back(std::make_unique<Jogo>("Kingdom Come: Deliverance II", 249.90, 95.5, "PC"));
        acervo.push_back(std::make_unique<DLC>("Phantom Liberty", 99.90, "Cyberpunk 2077"));
        acervo.push_back(std::make_unique<Assinatura>("Passe Mensal Indie", 29.90, 3));

        for (const auto& item : acervo) {
            std::cout << "  " << item->resumo() << "\n";
        }
    }

    std::cout << "\n=== 2. os operadores ===\n";
    {
        Biblioteca bib;
        bib += std::make_unique<Jogo>("Hollow Knight", 46.99, 9.0, "PC");
        bib += std::make_unique<DLC>("The Following", 59.90, "Dying Light");

        for (const auto& item : bib) {
            std::cout << "  " << *item << "\n";
        }
        std::cout << "  total na biblioteca (" << bib.size() << " itens): R$ "
                  << std::fixed << std::setprecision(2) << bib.valor_total() << "\n";
    }

    std::cout << "\n=== 3. os contadores ===\n";
    {
        Biblioteca temp;
        temp += std::make_unique<Jogo>("Stardew Valley", 24.99, 0.5, "PC");
        temp += std::make_unique<Jogo>("Celeste", 36.99, 1.2, "PC");

        std::cout << "  dentro do escopo: Jogo vivos=" << Jogo::vivos()
                  << " criados=" << Jogo::criados() << "\n";
    }
    std::cout << "  depois do escopo: Jogo vivos=" << Jogo::vivos()
              << " criados=" << Jogo::criados() << "\n";

    std::cout << "vivos=" << Jogo::vivos() << "\n";
    return 0;
}