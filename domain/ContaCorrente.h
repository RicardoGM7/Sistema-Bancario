#pragma once

#include "Conta.h"

class ContaCorrente : public Conta {
private:
    double limite;
    double taxaMensal;

    void aplicarTaxaMensal();

public:
    ContaCorrente(int id,
                  const std::string& titular,
                  double saldoInicial,
                  const std::string& senha,
                  double limite,
                  double taxaMensal);

    void sacar(double valor) override;
    void aplicarAtualizacaoMensal() override;

    double getLimite() const;
    double getTaxaMensal() const;
};