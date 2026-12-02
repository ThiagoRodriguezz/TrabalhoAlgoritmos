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
        bool setNascimento ( int dia, int mes, int ano );

        // Getters

        std::string getNome () const;       /* Const pois nenhum atributo é alterado, por boas praticas. */
        std::string getCPF ()  const;       /* Const pois nenhum atributo é alterado, por boas praticas. */
        Data getNascimento()   const;       /* Const pois nenhum atributo é alterado, por boas praticas. */

        virtual int getTipo () const;       /* Virtual pois as classes filhas podem alterar. Const pois nenhum atributo é alterado, por boas praticas. */

        // Funções da Classe

        void ImprimeNome()           const; /* Const pois nenhum atributo é alterado, por boas praticas. */
        virtual void ImprimePessoa() const; /* Virtual pois as classes filhas podem alterar. Const pois nenhum atributo é alterado, por boas praticas. */
        void ImprimeCPF()            const; /* Const pois nenhum atributo é alterado, por boas praticas. */

        void escreveNome();
        void escreveCPF();
        void escreveNascimento();
        virtual void escrevePessoa(); /* Virtual pois as classes filhas podem alterar. */

        // Funções Complementares

        static bool formataCPF( const std::string &CPF, std::string &formatado); /* Do tipo static int pois ela nao depende de nenhum atributo da classe, apenas parametros */
                                                                                 /* Pode ser usada por outras funções por meio de Pessoa::formataCPF() */
};


// Classe Professor e Classe aluno. Ambas herdando os atributos e metodos da Classe pessoa.

class Professor : public Pessoa
{

    private:
        std::string instituicao;
        std::string materia;
    public:

    Professor();
    ~Professor() override; /*Override impoe que a função seja chamada conforme a assinatura da chamada da classe base*/

    std::string getInstituicao () const; /* Const pois nenhum atributo é alterado, por boas praticas. */
    std::string getMateria ()     const; /* Const pois nenhum atributo é alterado, por boas praticas. */
    int getTipo ()       const override; /* Const pois nenhum atributo é alterado. */
                                         /* Override impoe que a função seja chamada conforme a assinatura da chamada da classe base*/

    void escreveProfessor();
    void setinstituicao(std::string instituicao);
    void setMateria(std::string materia);

    void escrevePessoa()       override; /* Override impoe que a função seja chamada conforme a assinatura da chamada da classe base*/
    void ImprimePessoa() const override; /* Const pois nenhum atributo é alterado. */
                                         /* Override impoe que a função seja chamada conforme a assinatura da chamada da classe base*/
};  

class Aluno : public Pessoa
{

    private:

        int matricula;
        std::string curso;

    public:

    inline static int matriculados = 0; /* inline static faz com que o int seja criado uma vez só durante a execução do programa*/
                                        /* matriculados vai ser usado somente para que cada pessoa tenha uma matricula unica ate o fim do programa*/
    Aluno();
    ~Aluno() override;

    int getMatricula ()     const; /* Const pois nenhum atributo é alterado.*/
    std::string getCurso () const; /* Const pois nenhum atributo é alterado.*/
    int getTipo () const override; /* Const pois nenhum atributo é alterado. */
                                   /* Override impoe que a função seja chamada conforme a assinatura da chamada da classe base*/

    void setMatricula();
    void setCurso(std::string curso);

    void escrevePessoa()       override; /* Override impoe que a função seja chamada conforme a assinatura da chamada da classe base*/
    void ImprimePessoa() const override; /* Const pois nenhum atributo é alterado. */
                                         /* Override impoe que a função seja chamada conforme a assinatura da chamada da classe base*/

};

#endif