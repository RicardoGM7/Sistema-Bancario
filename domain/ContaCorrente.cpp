#include "ContaCorrente.h"
#include <stdexcept>

ContaCorrente::ContaCorrente(int id,
                             const std::string& titular,
                             double saldoInicial,
                             const std::string& senha,
                             double limite,
                             double taxaMensal)
    : Conta(id, titular, saldoInicial, senha),
      limite(limite),
      taxaMensal(taxaMensal)
{
    if (limite < 0)
        throw std::invalid_argument("Limite invalido");

    if (taxaMensal < 0)
        throw std::invalid_argument("Taxa mensal invalida");
}

void ContaCorrente::sacar(double valor) {
    if (valor <= 0)
        throw std::invalid_argument("Valor invalido");

    if (valor > getSaldo() + limite)
        throw std::runtime_error("Limite excedido");

    alterarSaldo(-valor);
}

void ContaCorrente::aplicarTaxaMensal() {
    alterarSaldo(-taxaMensal);
}

void ContaCorrente::aplicarAtualizacaoMensal() {
    aplicarTaxaMensal();
}

double ContaCorrente::getLimite() const {
    return limite;
}

double ContaCorrente::getTaxaMensal() const {
    return taxaMensal;
}