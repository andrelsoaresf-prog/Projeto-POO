#include "JanelaArena.hpp"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    JanelaArena janela;
    janela.show();

    return app.exec();
}