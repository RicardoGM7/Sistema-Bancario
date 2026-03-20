Este é um sistema bancário interativo desenvolvido em C++ para a disciplina Programação Orientada a Objetos (POO), feito para rodar no terminal. O grande destaque deste projeto é a sua arquitetura modular, que aplica princípios de separação de responsabilidades para manter o código limpo, organizado e escalável.
A aplicação divide claramente as regras de negócio (domínio) da interface do usuário (menu), facilitando a manutenção e a criação de testes automatizados.

Estrutura do Projeto: 

* /domain: Contém a lógica central da aplicação e as regras de negócio (ex: a classe Banco que gerencia as operações).
* /ui: Responsável pela Interface do Usuário. Contém a classe Menu, que exibe as opções no terminal e captura as interações do usuário.
* /testes: Diretório reservado para os testes da aplicação, garantindo que as operações bancárias funcionem como esperado.
* main.cpp: O ponto de entrada (entry point) do programa, que inicializa o banco e o menu.

Funcionalidades: 

* Menu Interativo: Navegação via console para acessar as operações bancárias.
* Arquitetura Desacoplada: A interface (ui) não se mistura com a lógica (domain), seguindo boas práticas de Engenharia de Software.
* Ambiente de Testes: Estrutura preparada para validação das regras de negócio.

