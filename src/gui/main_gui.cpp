#include "janela_loja.hpp"

#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    JanelaLoja janela;
    janela.show();

    return app.exec();
}
