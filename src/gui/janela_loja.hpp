#ifndef LOJA_JOGOS_GUI_JANELA_LOJA_HPP
#define LOJA_JOGOS_GUI_JANELA_LOJA_HPP

#include "loja_jogos/biblioteca.hpp"
#include "loja_jogos/jogo.hpp"
#include "loja_jogos/relator_status.hpp"

#include <QWidget>

class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;

class JanelaLoja : public QWidget, public loja_jogos::RelatorStatus {
    Q_OBJECT

public:
    explicit JanelaLoja(QWidget* parent = nullptr);
    ~JanelaLoja() override = default;

    void exibir_status(const std::string& mensagem) override;
    void atualizar_catalogo() override;

private slots:
    void ao_adicionar_jogo();
    void ao_exigir_jogo();

private:
    loja_jogos::Colecao<loja_jogos::Jogo> catalogo_;

    QLineEdit* campo_titulo_;
    QLineEdit* campo_preco_;
    QLineEdit* campo_tamanho_;
    QLineEdit* campo_plataforma_;
    QPushButton* botao_adicionar_;
    QPushButton* botao_exigir_;
    QListWidget* lista_jogos_;
    QLabel* label_status_;
};

#endif
