#include "ContaInvestimento.h"
#include <stdexcept>

ContaInvestimento::ContaInvestimento(int id,
                                     const std::string& titular,
                                     double saldoInicial,
                                     const std::string& senha,
                                     double taxaRetorno)
    : Conta(id, titular, saldoInicial, senha),
      taxaRetorno(taxaRetorno),
      imposto(0.15)
{
    if (taxaRetorno < 0)
        throw std::invalid_argument("Taxa invalida");
}

void ContaInvestimento::sacar(double valor) {
    if (valor <= 0)
        throw std::invalid_argument("Valor invalido");

    if (valor > getSaldo())
        throw std::runtime_error("Saldo insuficiente");

    alterarSaldo(-valor);
}

void ContaInvestimento::aplicarAtualizacaoMensal() {
    double lucroBruto = getSaldo() * taxaRetorno;
    double valorImposto = lucroBruto * imposto;
    double lucroLiquido = lucroBruto - valorImposto;

    alterarSaldo(lucroLiquido);
}

double ContaInvestimento::getTaxaRetorno() const {
    return taxaRetorno;
}