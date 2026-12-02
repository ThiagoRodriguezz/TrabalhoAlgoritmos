#ifndef AGENDA_H_
#define AGENDA_H_
#define MAX_P_PESSOAS 100 /* Tamanho fisico do vetor de Ponteiros de Pessoas */

#include "Pessoa.h"


class Agenda
{
    private:
        Pessoa* pessoas[MAX_P_PESSOAS]; /*Limite maximo de 100 pessoas por agenda*/
        inline static int TAM_PESSOAS = 0;  /* Controla o tamanho logico do vetor de ponteiro de pessoas */
                                            /* Escolhi usar inline static pois dessa forma ela é criada  */
                                            /* somente durante uma vez durante a execução do programa    */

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