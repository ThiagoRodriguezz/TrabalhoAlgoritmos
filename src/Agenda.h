#ifndef AGENDA_H_
#define AGENDA_H_
#define MAX_P_PESSOAS 30

#include "Pessoa.h"


class Agenda
{
    private:
        Pessoa* pessoas[MAX_P_PESSOAS]; /*Limite maximo de 30 pessoas por agenda*/
        inline static int quantidadeDePessoas = 0; /*Criado uma unica vez durante a execução do programa*/


    public:
         
        // Construtor

        Agenda();

        // Destrutor

        ~Agenda();

        // Funções da classe

        void menu ();
        bool cadastraPessoa();
        void pessoasCadastradas();
        void listarPessoas();
        bool listarAniversariantes();
        bool pesquisaNome();
        bool pesquisaCPF();
        bool excluirPessoa();
        
        bool apagarTodasPessoas();


        // Função complementar

        int lerTipo();
        int lerInteiro(const std::string &msg);
        void pausa();
};


#endif