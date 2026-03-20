#pragma once

#include "Conta.h"

class ContaInvestimento : public Conta {
private:
    double taxaRetorno;
    double imposto; // fixo em 15%

public:
    ContaInvestimento(int id,
                      const std::string& titular,
                      double saldoInicial,
                      const std::string& senha,
                      double taxaRetorno);

    void sacar(double valor) override;
    void aplicarAtualizacaoMensal() override;

    double getTaxaRetorno() const;
};