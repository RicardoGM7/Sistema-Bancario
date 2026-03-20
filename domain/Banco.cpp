#include "Banco.h"

Banco::Banco()
    : proximoId(1)
{
}

int Banco::gerarId() {
    return proximoId++;
}

void Banco::adicionarConta(std::unique_ptr<Conta> conta) {
    contas.push_back(std::move(conta));
}

Conta* Banco::buscarConta(int id) {
    for (auto& c : contas) {
        if (c->getId() == id)
            return c.get();
    }
    return nullptr;
}

const Conta* Banco::buscarConta(int id) const {
    for (const auto& c : contas) {
        if (c->getId() == id)
            return c.get();
    }
    return nullptr;
}

bool Banco::removerConta(int id) {
    for (auto it = contas.begin(); it != contas.end(); ++it) {
        if ((*it)->getId() == id) {
            contas.erase(it);
            return true;
        }
    }
    return false;
}

void Banco::aplicarAtualizacaoMensalTodas() {
    for (auto& c : contas) {
        c->aplicarAtualizacaoMensal();
    }
}

const std::vector<std::unique_ptr<Conta>>& Banco::getContas() const {
    return contas;
}