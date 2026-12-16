#include "loja_jogos/assinatura.hpp"
#include "loja_jogos/biblioteca.hpp"
#include "loja_jogos/contrato.hpp"
#include "loja_jogos/dlc.hpp"
#include "loja_jogos/erros.hpp"
#include "loja_jogos/jogo.hpp"
#include "loja_jogos/produto.hpp"
#include "loja_jogos/relator_status.hpp"

#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>

class TerminalLoja : public loja_jogos::RelatorStatus {
public:
    explicit TerminalLoja(const loja_jogos::Colecao<loja_jogos::Jogo>& catalogo)
        : catalogo_(catalogo) {}

    ~TerminalLoja() override = default;

    void exibir_status(const std::string& mensagem) override {
        std::cout << "  [status terminal] " << mensagem << "\n";
    }

    void atualizar_catalogo() override {
        for (const auto& item : catalogo_) {
            if (item) {
                std::cout << "  " << *item << "\n";
            }
        }
    }

private:
    const loja_jogos::Colecao<loja_jogos::Jogo>& catalogo_;
};

int main() {
    using namespace loja_jogos;

    std::cout << "1. o acervo polimorfico \n";
    {
        std::vector<std::unique_ptr<Produto>> acervo;
        acervo.push_back(std::make_unique<Jogo>("Kingdom Come: Deliverance II", 249.90, 95.5, "PC"));
        acervo.push_back(std::make_unique<DLC>("Phantom Liberty", 99.90, "Cyberpunk 2077"));
        acervo.push_back(std::make_unique<Assinatura>("Passe Mensal Indie", 29.90, 3));

        for (const auto& item : acervo) {
            std::cout << "  " << item->resumo() << "\n";
        }
    }

    std::cout << "\n2. os operadores \n";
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

    std::cout << "\n3. os contadores \n";
    {
        Biblioteca temp;
        temp += std::make_unique<Jogo>("Stardew Valley", 24.99, 0.5, "PC");
        temp += std::make_unique<Jogo>("Celeste", 36.99, 1.2, "PC");

        std::cout << "  dentro do escopo: Jogo vivos=" << Jogo::vivos()
                  << " criados=" << Jogo::criados() << "\n";
    }
    std::cout << "  depois do escopo: Jogo vivos=" << Jogo::vivos()
              << " criados=" << Jogo::criados() << "\n";

    std::cout << "\n4. os templates \n";
    {
        Colecao<Jogo> jogos_pc;
        jogos_pc += std::make_unique<Jogo>("Terraria", 19.99, 0.4, "PC");
        jogos_pc += std::make_unique<Jogo>("Subnautica", 57.99, 20.0, "PC");

        Colecao<Produto> mix_loja;
        mix_loja += std::make_unique<DLC>("Echoes of the Eye", 28.99, "Outer Wilds");
        mix_loja += std::make_unique<Assinatura>("Passe Semestral", 24.90, 6);

        std::cout << std::fixed << std::setprecision(2);
        std::cout << "  Colecao<Jogo>: " << jogos_pc.size() << " itens, espaco="
                  << jogos_pc.espaco_necessario_gb() << " GB\n";
        std::cout << "  Colecao<Produto>: " << mix_loja.size() << " itens, espaco="
                  << mix_loja.espaco_necessario_gb() << " GB\n";
        std::cout << "  CRTP dentro do escopo -> Jogo vivos=" << Jogo::vivos()
                  << " criados=" << Jogo::criados()
                  << " | DLC vivos=" << DLC::vivos()
                  << " criados=" << DLC::criados() << "\n";
    }
    std::cout << "  CRTP depois do escopo -> Jogo vivos=" << Jogo::vivos()
              << " | DLC vivos=" << DLC::vivos() << "\n";

    std::cout << "\n5. os erros \n";
    {
        auto ok = criar_jogo("Outer Wilds", 67.99, 8.0, "PC");
        if (std::holds_alternative<std::unique_ptr<Jogo>>(ok)) {
            std::cout << "  [E3 ok] " << *std::get<std::unique_ptr<Jogo>>(ok) << "\n";
        }

        auto r1 = criar_jogo("", 50.0, 10.0, "PC");
        auto r2 = criar_jogo("Jogo Bugado", -15.0, 10.0, "PC");
        auto r3 = criar_jogo("Jogo Leve Demais", 50.0, 0.0, "PC");
        std::cout << "  [E3 recusa 1] " << descrever(std::get<MotivoRecusa>(r1)) << "\n";
        std::cout << "  [E3 recusa 2] " << descrever(std::get<MotivoRecusa>(r2)) << "\n";
        std::cout << "  [E3 recusa 3] " << descrever(std::get<MotivoRecusa>(r3)) << "\n";

        Colecao<Jogo> catalogo;
        catalogo += std::make_unique<Jogo>("Hades", 73.99, 15.0, "PC");

        TerminalLoja terminal(catalogo);
        terminal.atualizar_catalogo();
        terminal.exibir_status("catalogo do terminal carregado");

        auto preco = catalogo.buscar_preco("Jogo Inexistente");
        std::cout << "  [E2 optional] busca 'Jogo Inexistente': "
                  << (preco.has_value() ? "encontrado" : "nullopt") << "\n";

        auto resp = criar_jogo("Jogo Mobile", 29.90, 2.0, "Android");
        std::cout << "  [E4 criar_jogo] respondeu: "
                  << descrever(std::get<MotivoRecusa>(resp)) << "\n";
        try {
            auto j = exigir_jogo("Jogo Mobile", 29.90, 2.0, "Android");
            (void)j;
        } catch (const ErroCatalogoInvalido& e) {
            std::cout << "  [E4 exigir_jogo] lancou: " << e.what()
                      << " (codigo motivo=" << static_cast<int>(e.motivo()) << ")\n";
        }

        try {
            auto chave = obter_chave_ativacao(404, false);
            (void)chave;
        } catch (const ErroProdutoIndisponivel& e) {
            std::cout << "  [E1 indisponivel] " << e.what()
                      << " (id=" << e.codigo_produto() << ")\n";
        }
    }

    std::cout << "vivos=" << (Jogo::vivos() + DLC::vivos()) << "\n";
    return 0;
}
