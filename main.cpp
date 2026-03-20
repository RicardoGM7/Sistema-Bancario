#include "domain/Banco.h"
#include "ui/Menu.h"

int main() {
    Banco banco;
    Menu menu(banco);
    menu.iniciar();
    return 0;
}