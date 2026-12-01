#ifndef PESSOA_H
#define PESSOA_H

#define TIPO_PESSOA 0
#define TIPO_PROFESSOR 1
#define TIPO_ALUNO 2

#include "Data.h"

// Dependencias necessarias.

#include <iostream>
#include <string>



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

        void setNome ( const std::string &nome );
        void setCPF ( const std::string &CPF );
        bool setNascimento ( int dia, int mes, int ano );

        // Getters

        std::string getNome () const;
        std::string getCPF () const;
        Data getNascimento() const;
        virtual int getTipo () const;

        // Funções da Classe

        void ImprimeNome() const;
        virtual void ImprimePessoa() const;
        void ImprimeCPF() const;

        void escreveNome();
        void escreveCPF();
        void escreveNascimento();
        virtual void escrevePessoa();

        // Funções Complementares

        static bool formataCPF( const std::string &CPF, std::string &formatado);
       
};


// Classe Professor e Classe aluno. Ambas herdando os atributos e metodos da Classe pessoa.

class Professor : public Pessoa
{

    private:
        std::string instituicao;
        std::string materia;
    public:

    Professor();
    ~Professor() override;

    std::string getInstituicao () const;
    std::string getMateria () const;
    int getTipo () const override ;

    void escreveProfessor();
    void setinstituicao(std::string instituicao);
    void setMateria(std::string materia);

    void escrevePessoa() override;
    void ImprimePessoa() const override;

};  

class Aluno : public Pessoa
{

    private:

        int matricula;
        std::string curso;

    public:

    inline static int matriculados = 0;

    Aluno();
    ~Aluno() override;

    int getMatricula () const;
    std::string getCurso () const;
    int getTipo () const override;

    void setMatricula();
    void setCurso(std::string curso);

    void escrevePessoa() override;
    void ImprimePessoa() const override;

};

#endif