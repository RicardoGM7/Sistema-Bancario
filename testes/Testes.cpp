#include "../domain/ContaPoupanca.h"
#include "../domain/ContaCorrente.h"
#include "../domain/ContaInvestimento.h"
#include "../domain/Banco.h"
#include <cassert>
#include <iostream>

void testeDeposito() {
    ContaPoupanca conta(1, "Teste", 1000, "1234", 0.01);
    conta.depositar(500);
    assert(conta.getSaldo() == 1500);
}

void testeSaqueLimite() {
    ContaCorrente conta(1, "Teste", 1000, "1234", 500, 10);
    conta.sacar(1200);
    assert(conta.getSaldo() == -200);
}

void testePix() {
    ContaPoupanca c1(1, "A", 1000, "1234", 0.01);
    ContaPoupanca c2(2, "B", 500, "1234", 0.01);

    c1.pix(c2, 300);

    assert(c1.getSaldo() == 700);
    assert(c2.getSaldo() == 800);
}

void rodarTodosTestes() {
    testeDeposito();
    testeSaqueLimite();
    testePix();

    std::cout << "Todos os testes passaram.\n";
}