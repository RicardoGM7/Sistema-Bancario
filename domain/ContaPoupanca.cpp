#include "ContaPoupanca.h"
#include <stdexcept>

ContaPoupanca::ContaPoupanca(int id,
                             const std::string& titular,
                             double saldoInicial,
                             const std::string& senha,
                             double taxa)
    : Conta(id, titular, saldoInicial, senha),
      taxaRendimento(taxa)
{
    if (taxa < 0)
        throw std::invalid_argument("Taxa invalida");
}

void ContaPoupanca::sacar(double valor) {
    if (valor <= 0)
        throw std::invalid_argument("Valor invalido");

    if (valor > getSaldo())
        throw std::runtime_error("Saldo insuficiente");

    alterarSaldo(-valor);
}

void ContaPoupanca::aplicarRendimento() {
    double rendimento = getSaldo() * taxaRendimento;
    alterarSaldo(rendimento);
}

void ContaPoupanca::aplicarAtualizacaoMensal() {
    aplicarRendimento();
}

double ContaPoupanca::getTaxaRendimento() const {
    return taxaRendimento;
}