#include "janela_loja.hpp"

#include "loja_jogos/erros.hpp"

#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QVBoxLayout>

#include <iomanip>
#include <memory>
#include <sstream>
#include <utility>

JanelaLoja::JanelaLoja(QWidget* parent)
    : QWidget(parent),
      campo_titulo_(new QLineEdit(this)),
      campo_preco_(new QLineEdit(this)),
      campo_tamanho_(new QLineEdit(this)),
      campo_plataforma_(new QLineEdit(this)),
      botao_adicionar_(new QPushButton("Adicionar Jogo", this)),
      botao_exigir_(new QPushButton("Exigir Cadastro", this)),
      lista_jogos_(new QListWidget(this)),
      label_status_(new QLabel(this)) {
    setWindowTitle("Loja Digital de Jogos");
    resize(560, 420);

    campo_titulo_->setPlaceholderText("Titulo (ex: Hades)");
    campo_preco_->setPlaceholderText("Preco (ex: 59.90)");
    campo_tamanho_->setPlaceholderText("Tamanho GB (ex: 15.0)");
    campo_plataforma_->setPlaceholderText("Plataforma (PC ou Console)");
    campo_plataforma_->setText("PC");

    auto* layout_principal = new QVBoxLayout(this);

    auto* linha_campos = new QHBoxLayout();
    linha_campos->addWidget(campo_titulo_);
    linha_campos->addWidget(campo_preco_);
    linha_campos->addWidget(campo_tamanho_);
    linha_campos->addWidget(campo_plataforma_);

    auto* linha_botoes = new QHBoxLayout();
    linha_botoes->addWidget(botao_adicionar_);
    linha_botoes->addWidget(botao_exigir_);

    layout_principal->addLayout(linha_campos);
    layout_principal->addLayout(linha_botoes);
    layout_principal->addWidget(lista_jogos_);
    layout_principal->addWidget(label_status_);

    connect(botao_adicionar_, &QPushButton::clicked, this, &JanelaLoja::ao_adicionar_jogo);
    connect(botao_exigir_, &QPushButton::clicked, this, &JanelaLoja::ao_exigir_jogo);

    catalogo_ += std::make_unique<loja_jogos::Jogo>("Hollow Knight", 46.99, 9.0, "PC");
    catalogo_ += std::make_unique<loja_jogos::Jogo>("Terraria", 19.99, 0.4, "PC");
    atualizar_catalogo();
}

void JanelaLoja::exibir_status(const std::string& mensagem) {
    label_status_->setText(QString::fromStdString(mensagem));
}

void JanelaLoja::atualizar_catalogo() {
    lista_jogos_->clear();
    for (const auto& item : catalogo_) {
        if (item) {
            lista_jogos_->addItem(QString::fromStdString(item->resumo()));
        }
    }

    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << "Catalogo: " << catalogo_.size() << " jogo(s) | Total: R$ "
        << catalogo_.valor_total() << " | Espaco: "
        << catalogo_.espaco_necessario_gb() << " GB";
    exibir_status(oss.str());
}

void JanelaLoja::ao_adicionar_jogo() {
    bool preco_ok = false;
    bool tamanho_ok = false;
    double preco = campo_preco_->text().trimmed().toDouble(&preco_ok);
    double tamanho = campo_tamanho_->text().trimmed().toDouble(&tamanho_ok);

    if (!preco_ok || !tamanho_ok) {
        QMessageBox::warning(
            this,
            "Entrada invalida",
            "Digite numeros validos para preco e tamanho em GB (use ponto para decimais)."
        );
        exibir_status("Entrada invalida: preco ou tamanho nao e numerico.");
        return;
    }

    std::string titulo = campo_titulo_->text().trimmed().toStdString();
    std::string plataforma = campo_plataforma_->text().trimmed().toStdString();

    auto resultado = loja_jogos::criar_jogo(std::move(titulo), preco, tamanho, std::move(plataforma));
    if (std::holds_alternative<loja_jogos::MotivoRecusa>(resultado)) {
        auto motivo = std::get<loja_jogos::MotivoRecusa>(resultado);
        exibir_status("Recusado: " + std::string(loja_jogos::descrever(motivo)));
        return;
    }

    catalogo_ += std::move(std::get<std::unique_ptr<loja_jogos::Jogo>>(resultado));
    atualizar_catalogo();

    campo_titulo_->clear();
    campo_preco_->clear();
    campo_tamanho_->clear();
}

void JanelaLoja::ao_exigir_jogo() {
    bool preco_ok = false;
    bool tamanho_ok = false;
    double preco = campo_preco_->text().trimmed().toDouble(&preco_ok);
    double tamanho = campo_tamanho_->text().trimmed().toDouble(&tamanho_ok);

    if (!preco_ok || !tamanho_ok) {
        QMessageBox::warning(
            this,
            "Entrada invalida",
            "Digite numeros validos para preco e tamanho em GB (use ponto para decimais)."
        );
        exibir_status("Entrada invalida: preco ou tamanho nao e numerico.");
        return;
    }

    std::string titulo = campo_titulo_->text().trimmed().toStdString();
    std::string plataforma = campo_plataforma_->text().trimmed().toStdString();

    try {
        auto jogo = loja_jogos::exigir_jogo(std::move(titulo), preco, tamanho, std::move(plataforma));
        catalogo_ += std::move(jogo);
        atualizar_catalogo();

        campo_titulo_->clear();
        campo_preco_->clear();
        campo_tamanho_->clear();
    } catch (const loja_jogos::ErroCatalogoInvalido& e) {
        std::ostringstream oss;
        oss << e.what() << "\nCodigo do motivo: " << static_cast<int>(e.motivo());
        QMessageBox::critical(this, "Erro no catalogo", QString::fromStdString(oss.str()));
        exibir_status(e.what());
    }
}
