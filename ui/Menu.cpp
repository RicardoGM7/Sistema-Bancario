#include "Menu.h"
#include "../domain/ContaPoupanca.h"
#include "../domain/ContaCorrente.h"
#include "../domain/ContaInvestimento.h"
#include "../testes/Testes.h"

#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

// ================= CONSTRUTOR =================

Menu::Menu(Banco& banco)
    : banco(banco)
{
}

// ================= LOOP PRINCIPAL =================

void Menu::iniciar() {
    int opcao;

    do {
        std::cout << "\n===== MENU =====\n";
        std::cout << "1 - Criar Conta\n";
        std::cout << "2 - Acessar Conta\n";
        std::cout << "3 - Listar Contas\n";
        std::cout << "4 - Remover Conta\n";
        std::cout << "5 - Aplicar Atualizacao Mensal\n";
        std::cout << "6 - Testar sistema\n";
        std::cout << "0 - Sair\n";

        opcao = lerInt("Escolha: ");

        try {
            switch (opcao) {
                case 1: criarConta(); break;
                case 2: acessarConta(); break;
                case 3: listarContas(); break;
                case 4: removerConta(); break;
                case 5: aplicarAtualizacaoMensal(); break;
                case 6: rodarTodosTestes(); break;
                case 0: std::cout << "Encerrando...\n"; break;
                default: std::cout << "Opcao invalida.\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "Erro: " << e.what() << "\n";
        }

    } while (opcao != 0);
}

// ================= CRIAR CONTA =================

void Menu::criarConta() {
    std::cout << "\n=== CRIAR CONTA ===\n";
    std::cout << "1 - Poupanca\n";
    std::cout << "2 - Corrente\n";
    std::cout << "3 - Investimento\n";
    std::cout << "0 - Voltar\n";

    int tipo = lerInt("Escolha: ");
    if (tipo == 0) return;

    std::string nome;
    std::cout << "Nome do titular: ";
    std::getline(std::cin, nome);

    double saldo = lerDouble("Saldo inicial: ");
    std::string senha = pedirSenha();
    if (senha.empty()) return;

    int id = banco.gerarId();

    if (tipo == 1) {
        double taxa = lerDouble("Taxa (ex: 0.01): ");
        banco.adicionarConta(
            std::make_unique<ContaPoupanca>(id, nome, saldo, senha, taxa)
        );
    }
    else if (tipo == 2) {
        double limite = lerDouble("Limite: ");
        double taxaMensal = lerDouble("Taxa mensal: ");
        banco.adicionarConta(
            std::make_unique<ContaCorrente>(id, nome, saldo, senha, limite, taxaMensal)
        );
    }
    else if (tipo == 3) {
        double taxa = lerDouble("Taxa retorno: ");
        banco.adicionarConta(
            std::make_unique<ContaInvestimento>(id, nome, saldo, senha, taxa)
        );
    }
    else {
        std::cout << "Tipo invalido.\n";
        return;
    }

    std::cout << "Conta criada com sucesso. ID: " << id << "\n";
}

// ================= ACESSAR CONTA =================

void Menu::acessarConta() {
    int id = lerInt("ID da conta: ");

    Conta* conta = banco.buscarConta(id);
    if (!conta) {
        std::cout << "Conta nao encontrada.\n";
        return;
    }

    if (!autenticarConta(conta))
        return;

    int opcao;

    do {
        std::cout << "\nTitular: " << conta->getTitular() << "\n";
        std::cout << "Saldo: R$" << conta->getSaldo() << "\n";
        std::cout << "1 - Sacar\n";
        std::cout << "2 - Depositar\n";
        std::cout << "3 - Pix\n";
        std::cout << "0 - Voltar\n";

        opcao = lerInt("Escolha: ");

        if (opcao == 1) {
            double valor = lerDouble("Valor: ");
            conta->sacar(valor);
            std::cout << "Saque realizado.\n";
        }
        else if (opcao == 2) {
            double valor = lerDouble("Valor: ");
            conta->depositar(valor);
            std::cout << "Deposito realizado.\n";
        }
        else if (opcao == 3) {
            int destinoId = lerInt("ID destino: ");
            Conta* destino = banco.buscarConta(destinoId);

            if (!destino) {
                std::cout << "Conta destino nao encontrada.\n";
            } else {
                double valor = lerDouble("Valor: ");
                conta->pix(*destino, valor);
                std::cout << "Pix realizado.\n";
            }
        }

    } while (opcao != 0);
}

// ================= LISTAR =================

void Menu::listarContas() {
    const auto& contas = banco.getContas();

    if (contas.empty()) {
        std::cout << "Nenhuma conta cadastrada.\n";
        return;
    }

    for (const auto& c : contas) {
        std::cout << "ID: " << c->getId()
                  << " | Titular: " << c->getTitular()
                  << " | Saldo: R$" << c->getSaldo()
                  << "\n";
    }
}

// ================= REMOVER =================

void Menu::removerConta() {
    int id = lerInt("ID da conta a remover: ");

    if (banco.removerConta(id))
        std::cout << "Conta removida.\n";
    else
        std::cout << "Conta nao encontrada.\n";
}

// ================= ATUALIZACAO =================

void Menu::aplicarAtualizacaoMensal() {
    banco.aplicarAtualizacaoMensalTodas();
    std::cout << "Atualizacao aplicada.\n";
}

// ================= HELPERS =================

int Menu::lerInt(const std::string& mensagem) {
    int valor;

    while (true) {
        std::cout << mensagem;
        std::cin >> valor;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return valor;
    }
}

double Menu::lerDouble(const std::string& mensagem) {
    double valor;

    while (true) {
        std::cout << mensagem;
        std::cin >> valor;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Entrada invalida.\n";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return valor;
    }
}

std::string Menu::pedirSenha() {
    std::string senha;

    while (true) {
        std::cout << "Crie uma senha (min 4 caracteres) ou 0 para cancelar: ";
        std::getline(std::cin, senha);

        if (senha == "0")
            return "";

        if (senha.length() < 4) {
            std::cout << "Senha invalida.\n";
            continue;
        }

        return senha;
    }
}

bool Menu::autenticarConta(const Conta* conta) {
    std::string senha;

    while (true) {
        std::cout << "Digite a senha (ou 0 para cancelar): ";
        std::getline(std::cin, senha);

        if (senha == "0")
            return false;

        if (!conta->validarSenha(senha)) {
            std::cout << "Senha incorreta.\n";
            continue;
        }

        return true;
    }
}