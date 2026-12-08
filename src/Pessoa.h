#ifndef PESSOA_H
#define PESSOA_H

#define TIPO_PESSOA 0
#define TIPO_PROFESSOR 1
#define TIPO_ALUNO 2

#include "Data.h"

// Definição da Classe

class Pessoa
{
    private:

        std::string nome;
        std::string CPF;
        Data nascimento;

    public:


        // Construtores e Destrutor

        Pessoa();
        virtual ~Pessoa();

        // Setters 

        void setNome ( const std::string &nome ); /* Const para deixar claro que nome não é alterado pela função*/
        void setCPF ( const std::string &CPF );   /* Const para deixar claro que CPF não é alterado pela função*/
        void setNascimento ( int dia, int mes, int ano );

        // Getters

        std::string getNome () const;       /* Const pois nenhum atributo é alterado, por boas praticas. */
        std::string getCPF ()  const;       /* Const pois nenhum atributo é alterado, por boas praticas. */
        Data getNascimento()   const;       /* Const pois nenhum atributo é alterado, por boas praticas. */

        virtual int getTipo () const;       /* Virtual pois as classes filhas podem alterar a função. Const pois nenhum atributo é alterado, por boas praticas. */

        // Funções da Classe

        void ImprimeNome()           const; /* Const pois nenhum atributo é alterado, por boas praticas. */
        virtual void ImprimePessoa() const; /* Virtual pois as classes filhas podem alterar. Const pois nenhum atributo é alterado, por boas praticas. */
        virtual void imprimeTipo()   const;
        void ImprimeCPF()            const; /* Const pois nenhum atributo é alterado, por boas praticas. */

        void escreveNome();
        void escreveCPF();
        void escreveNascimento();
        virtual void escrevePessoa(); /* Virtual pois as classes filhas podem alterar a função. */

        // Funções Complementares

        static bool formataCPF( const std::string &CPF, std::string &formatado); /* Do tipo static int pois ela nao depende de nenhum atributo da classe, apenas parametros */
                                                                                 /* Pode ser usada por outras funções por meio de Pessoa::formataCPF() */

        static int lerInteiro(const std::string &msg);


};


// Classe Professor e Classe aluno. Ambas herdando os atributos e metodos da Classe pessoa.

// #PROFESSOR
class Professor : public Pessoa
{

    private:
        std::string titulacao;
    public:

        inline static int quantidade_Professores = 0;

        Professor();
        Professor(std::string nome, std::string CPF, std::string titulacao);
        ~Professor() override; /* Override - Confere se a função sobrescreve uma virtual e da erro caso a assinatura esteja divergente*/

        std::string getTitulacao ()   const; /* Const pois nenhum atributo é alterado, por boas praticas. */
        int getTipo ()       const override; /* Const pois nenhum atributo é alterado. */
                                             /* Override - Confere se a função sobrescreve uma virtual e da erro caso a assinatura esteja divergente*/

        void escreveProfessor();
        void setTitulacao(std::string titulacao);

        void escrevePessoa()       override; /* Override - Confere se a função sobrescreve uma virtual e da erro caso a assinatura esteja divergente*/
        void ImprimePessoa() const override; /* Const pois nenhum atributo é alterado. */
                                            /* Override - Confere se a função sobrescreve uma virtual e da erro caso a assinatura esteja divergente*/
        void imprimeTipo()   const override;
};  

// #ALUNO
class Aluno : public Pessoa
{

    private:

        std::string matricula;
    
    public:

        inline static int quantidade_Alunos = 0; /*Inline pra ser criada somente uma vez durante a execução*/

        Aluno();
        Aluno( std::string nome, std::string CPF );
        ~Aluno() override;

        std::string getMatricula ()     const; /* Const pois nenhum atributo é alterado.*/
        int getTipo () const override; /* Const pois nenhum atributo é alterado. */
                                    /* Override - Confere se a função sobrescreve uma virtual e da erro caso a assinatura esteja divergente*/

        void setMatricula(std::string matricula);

        void escreveMatricula();
        void escrevePessoa()       override; /* Override - Confere se a função sobrescreve uma virtual e da erro caso a assinatura esteja divergente*/
        void ImprimePessoa() const override; /* Const pois nenhum atributo é alterado. */
                                             /* Override - Confere se a função sobrescreve uma virtual e da erro caso a assinatura esteja divergente*/
        void imprimeTipo() const override;
};

#endif