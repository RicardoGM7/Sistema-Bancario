#pragma once

#include <vector>
#include <memory>
#include "Conta.h"

class Banco {
private:
    std::vector<std::unique_ptr<Conta>> contas;
    int proximoId;

public:
    Banco();

    int gerarId();

    void adicionarConta(std::unique_ptr<Conta> conta);

    Conta* buscarConta(int id);
    const Conta* buscarConta(int id) const;

    bool removerConta(int id);

    void aplicarAtualizacaoMensalTodas();

    const std::vector<std::unique_ptr<Conta>>& getContas() const;
};