#ifndef AGENDA_H_
#define AGENDA_H_
#define MAX_P_PESSOAS 30

#include "Pessoa.h"
#include <fstream>


class Agenda
{
    private:
        Pessoa* pessoas[MAX_P_PESSOAS];
        inline static int quantidadeDePessoas = 0;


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
};


#endif