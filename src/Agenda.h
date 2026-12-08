#ifndef AGENDA_H_
#define AGENDA_H_
#define MAX_P_PESSOAS 100 /* Tamanho fisico do vetor de Ponteiros de Pessoas */

#include "Pessoa.h"
#include <string>

class Agenda
{
    private:

        Pessoa* pessoas[MAX_P_PESSOAS];     /* Limite maximo de pessoas por agenda(Tamanho logico do vetor) */
        inline static int TAM_PESSOAS = 0;  /* Controla o tamanho logico do vetor de ponteiro de pessoas    */
                                            /* Escolhi usar inline static pois dessa forma ela é criada     */
                                            /* somente durante uma vez durante a execução do programa       */

    // Funções de apoio/complementares
    
        int lerTipo();
        void pessoasCadastradas(); // Debug
        void pausa();
        void pausa(const std::string &msg);
        void debug();

    public:
         
        // Construtor

        Agenda();
        Agenda(int tamanho);

        // Destrutor

        ~Agenda();

        // Funções da classe

        void menu ();
        bool cadastraPessoa();
        void listarPessoas();
        bool listarAniversariantes();
        bool pesquisaNome();
        bool pesquisaCPF();
        bool excluirPessoa_CPF();
        bool apagarTodasPessoas();

        bool arquivoParaVetor(Pessoa * pessoas[], std::string fileName);
        void vetorParaArquivo(Pessoa * pessoas[], std::string fileName);

        static void liberarVetor (Pessoa * pessoas[]);
        static void liberarVetor (Pessoa * pessoas[], int indice);

};


#endif