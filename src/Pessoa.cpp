#include "Pessoa.h"


// Dependencias Necessarias

#include <iostream>
#include <string>

// Metodos da Classe Pessoa

// Construtor

Pessoa::Pessoa() : nome(""), CPF("")
{
}

// Destrutor

Pessoa::~Pessoa()
{
}

// Setters

void Pessoa::setNome(const std::string &nome)
{
    this->nome = nome;
}


void Pessoa::setCPF(const std::string &CPF)
{
    this->CPF = CPF;
}

bool Pessoa::setNascimento( int dia, int mes, int ano )
{
    return this->nascimento.setData(dia, mes, ano);
}

// Getters

std::string Pessoa::getNome() const
{
    return this->nome;
}

std::string Pessoa::getCPF() const
{
    return this->CPF;
}

Data Pessoa::getNascimento() const
{
    return this->nascimento;
}

int Pessoa::getTipo() const
{
    return TIPO_PESSOA;
}

// Funções da Classe

void Pessoa::ImprimeNome() const
{

    std::cout << getNome() << std::endl; 

}

void Pessoa::ImprimePessoa() const
{

    std::cout << std::endl; 

    std::cout << "Nome: " << getNome() << std::endl; 
    std::cout << "CPF: " << getCPF() << std::endl; 
    std::cout << "Data de Nascimento: "; getNascimento().imprimeData();

}


void Pessoa::escreveNome()
{
    std::string nome;
    bool valido = false;
    
    do 
    {
        std::cout << "\nNome: ";
        std::getline(std::cin, nome);

            if ( nome.empty())
            {
                std::cout << "O nome nao pode ser vazio!\n";
                std::cout<< "Insira novamente."<< std::endl;
            }
            else
            {
                setNome(nome);
                valido = true;
            }

    } while( !valido );

}

void Pessoa::escreveCPF()
{
    std::string formatado = "";
    std::string CPF = "";

    bool valido = false;

    do 
    {
        std::cout << "CPF: ";
        std::getline(std::cin, CPF);

        if ( formataCPF(CPF, formatado) )
        {
            setCPF(formatado);
            valido = true;
        }
        else
        {
            std::cout<< "Insira novamente.\n"<< std::endl;
        }


    } while (!valido);

}

void Pessoa::escreveNascimento()
{
    this->nascimento.escreveData();
}

void Pessoa::escrevePessoa()
{
    escreveNome();
    escreveCPF();
    escreveNascimento();
}

// Funções Complementares

bool Pessoa::formataCPF(const std::string &texto, std::string &formatado)
{
    std::string digitos = "";
    bool valido = true;

    int tamanho = texto.size();  

    for (int i = 0; i < tamanho && valido; i++)
    {
        char c = texto[i];

        if (std::isdigit(static_cast<unsigned char>(c)))
            {
                digitos = digitos + c;
            }
        else if (c != '.' && c != '-')
            {
                valido = false;
            }
    }

    if ( valido && digitos.size() == 11)
    {
        formatado = digitos;
        return true;
    }

    std::cout<< "\nErro: CPF invalido." << std::endl;
    return false;
}

// CLASSE PROFESSOR 


// Construtor

Professor::Professor() : instituicao(""), materia("")
{
}

Professor::~Professor()
{
}

std::string Professor::getInstituicao () const
{
    return this->instituicao;
}

std::string Professor::getMateria () const
{
    return this->materia;
}

int Professor::getTipo() const
{
    return TIPO_PROFESSOR;
}

// Metodos da Classe Professor

void Professor::escrevePessoa()
{

    std::string faculdade;
    std::string materia;

    Pessoa::escrevePessoa();

    std::cout << "Instituição: ";
    std::getline(std::cin, faculdade);
    Professor::setinstituicao(faculdade);

    std::cout << "Materia: ";
    std::getline(std::cin, materia);
    std::cout << std::endl;
    Professor::setMateria(materia);

}

void Professor::ImprimePessoa() const
{

    Pessoa::ImprimePessoa();
    std::cout << "Instituição: " << getInstituicao() << std::endl; 
    std::cout << "Materia: "     << getMateria()     << std::endl;

}

void Professor::setinstituicao(std::string instituicao)
{
    this->instituicao = instituicao;
}

void Professor::setMateria(std::string materia)
{
    this->materia = materia;
}


// CLASSE Aluno


// Construtor

Aluno::Aluno()
{
    matriculados++;
}

// Destrutor

Aluno::~Aluno()
{
}

int Aluno::getMatricula() const
{
    return this->matricula;
}

std::string Aluno::getCurso() const
{
    return this->curso;
}

int Aluno::getTipo() const
{
    return TIPO_ALUNO;
}

// Metodos da Classe Aluno

void Aluno::setMatricula()
{
    this->matricula = matriculados;
}

void Aluno::setCurso(std::string curso)
{
    this->curso = curso;
}


void Aluno::escrevePessoa()
{

    Pessoa::escrevePessoa();

    std::string Curso;
    std::cout << "Curso: ";
    std::getline(std::cin, curso);

    setCurso(curso);
    setMatricula();

}


void Aluno::ImprimePessoa() const
{

    Pessoa::ImprimePessoa();
    std::cout << "Matricula: " << getMatricula() << std::endl; 
    std::cout << "Curso: "     << getCurso()     << std::endl;

}