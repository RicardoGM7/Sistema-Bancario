#include "Conta.h"
#include <stdexcept>

Conta::Conta(int id,
             const std::string& titular,
             double saldoInicial,
             const std::string& senha)
    : id(id), titular(titular), saldo(saldoInicial), senha(senha)
{
    if (saldoInicial < 0)
        throw std::invalid_argument("Saldo inicial invalido");

    if (senha.length() < 4)
        throw std::invalid_argument("Senha invalida");
}

void Conta::alterarSaldo(double valor) {
    saldo += valor;
}

int Conta::getId() const {
    return id;
}

double Conta::getSaldo() const {
    return saldo;
}

const std::string& Conta::getTitular() const {
    return titular;
}

bool Conta::validarSenha(const std::string& tentativa) const {
    return tentativa == senha;
}

void Conta::depositar(double valor) {
    if (valor <= 0)
        throw std::invalid_argument("Valor invalido para deposito");

    alterarSaldo(valor);
}

void Conta::pix(Conta& destino, double valor) {
    if (&destino == this)
        throw std::invalid_argument("Nao e possivel transferir para a mesma conta");

    this->sacar(valor);
    destino.depositar(valor);
}