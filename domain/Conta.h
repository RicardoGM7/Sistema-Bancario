#pragma once

#include <string>

class Conta {
private:
    int id;
    std::string titular;
    double saldo;
    std::string senha;

protected:
    void alterarSaldo(double valor);

public:
    Conta(int id,
          const std::string& titular,
          double saldoInicial,
          const std::string& senha);

    virtual ~Conta() = default;

    int getId() const;
    double getSaldo() const;
    const std::string& getTitular() const;

    bool validarSenha(const std::string& tentativa) const;

    virtual void sacar(double valor) = 0;
    virtual void depositar(double valor);

    virtual void pix(Conta& destino, double valor);

    virtual void aplicarAtualizacaoMensal() = 0;
};