#pragma once

#include "Conta.h"

class ContaPoupanca : public Conta {
private:
    double taxaRendimento;

    void aplicarRendimento();

public:
    ContaPoupanca(int id,
                  const std::string& titular,
                  double saldoInicial,
                  const std::string& senha,
                  double taxa);

    void sacar(double valor) override;
    void aplicarAtualizacaoMensal() override;

    double getTaxaRendimento() const;
};