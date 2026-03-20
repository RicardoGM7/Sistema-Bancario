#pragma once

#include <string>
#include "../domain/Banco.h"

class Menu {
private:
    Banco& banco;

    // Funcionalidades principais
    void criarConta();
    void acessarConta();
    void listarContas();
    void removerConta();
    void aplicarAtualizacaoMensal();

    // Helpers
    int lerInt(const std::string& mensagem);
    double lerDouble(const std::string& mensagem);
    std::string pedirSenha();
    bool autenticarConta(const Conta* conta);

public:
    Menu(Banco& banco);
    void iniciar();
};