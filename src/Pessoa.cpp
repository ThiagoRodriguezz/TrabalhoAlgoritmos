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

/**
 * @brief Exibe o nome da pessoa.
 *
 * Imprime o nome armazenado no objeto, seguido de uma quebra de linha.
 */
void Pessoa::ImprimeNome() const
{

    std::cout << getNome() << std::endl; 
    return;

}

/**
 * @brief Exibe os dados pessoais da pessoa.
 *
 * Imprime o nome, CPF e data de nascimento do objeto.
 */
void Pessoa::ImprimePessoa() const
{

    std::cout << std::endl; 

    std::cout << "Nome: " << getNome() << std::endl; 
    std::cout << "CPF: " << getCPF() << std::endl; 
    std::cout << "Data de Nascimento: "; getNascimento().imprimeData();

}

/**
 * @brief Exibe os dados pessoais da pessoa.
 *
 * Imprime o nome, CPF e data de nascimento do objeto.
 */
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

/**
 * @brief Solicita, valida e armazena o CPF da pessoa.
 *
 * Recebe o CPF informado pelo usuário, utiliza formataCPF() para
 * validar e formatar o documento e armazena o resultado no objeto.
 * Caso seja inválido, solicita uma nova entrada.
 */
void Pessoa::escreveCPF()
{
    std::string formatado = "";
    std::string CPF = "";

    bool valido = false;

    do 
    {
        std::cout << "CPF: ";
        std::getline(std::cin, CPF);

        if ( formataCPF(CPF, formatado) ) /*Passa pelo validador antes de ser setado*/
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

/**
 * @brief Solicita e armazena a data de nascimento da pessoa.
 *
 * Encaminha a leitura da data de nascimento para o método
 * escreveData() do atributo nascimento.
 */
void Pessoa::escreveNascimento()
{
    this->nascimento.escreveData();
}

/**
 * @brief Realiza a leitura dos dados pessoais da pessoa.
 *
 * Executa sequencialmente os métodos responsáveis pela leitura
 * do nome, CPF e data de nascimento.
 */
void Pessoa::escrevePessoa()
{
    escreveNome();
    escreveCPF();
    escreveNascimento();
}

// Funções Complementares

/**
 * @brief Valida e formata uma string contendo um CPF.
 *
 * Percorre o texto informado, extraindo os caracteres numéricos
 * e permitindo apenas os separadores '.' e '-'.
 * Verifica se o resultado contém exatamente 11 dígitos.
 *
 * @param texto String contendo o CPF informado.
 * @param formatado String de saída que receberá o CPF sem formatação.
 *
 * @return true se o CPF possuir formato válido.
 * @return false se houver caracteres inválidos ou quantidade incorreta de dígitos.
 */
bool Pessoa::formataCPF(const std::string &texto, std::string &formatado)
{
    std::string digitos = "";                   /* Porque dessa função?  */
    bool valido = true;                         /* Era necessario uma função que recebesse um input ( do tipo CPF ) e filtrasse */
                                                /* somente os numeros. Ex.: Input: 123.456.789-10 Output: 12345678910           */
    int tamanho = texto.size();  

    for (int i = 0; i < tamanho && valido; i++)
    {
        char c = texto[i];

        if (std::isdigit(static_cast<unsigned char>(c))) /*Verifica se cada char presente na string é realmente um numero*/
            {
                digitos = digitos + c; /* Quando for um numero, ele adiciona esse char a string digitos*/
            }
            else if (c != '.' && c != '-') /* Se houver algum digito alem de . e , ele descarta e da erro. */ 
            {
                valido = false;
            }
    }

    if ( valido && digitos.size() == 11) /* Verifica se é valido e se o tamanho do CPF correpsonde a 11 numeros */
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

/**
 * @brief Realiza a leitura dos dados de um professor.
 *
 * Executa a leitura dos dados pessoais herdados de Pessoa e
 * solicita ao usuário a instituição e a matéria lecionada.
 * Os valores informados são armazenados no objeto.
 */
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

/**
 * @brief Exibe os dados completos do professor.
 *
 * Imprime os dados pessoais herdados de Pessoa, além da
 * instituição e da matéria lecionada.
 */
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

Aluno::Aluno() : matricula(0)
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


/**
 * @brief Realiza a leitura dos dados de um aluno.
 *
 * Executa a leitura dos dados pessoais herdados de Pessoa,
 * solicita o curso do aluno e atribui automaticamente sua matrícula.
 */
void Aluno::escrevePessoa()
{

    Pessoa::escrevePessoa();

    std::string Curso;
    std::cout << "Curso: ";
    std::getline(std::cin, curso);

    setCurso(curso);
    setMatricula(); /* Setada automaticamente de acordo com o numero de alunos cadastrados. O numero total nunca é decrementado. */
                    /* Ou seja, cada pessoa recebe uma matricula unica. */
}

/**
 * @brief Exibe os dados completos do aluno.
 *
 * Imprime os dados pessoais herdados de Pessoa, além da
 * matrícula e do curso.
 */
void Aluno::ImprimePessoa() const
{

    Pessoa::ImprimePessoa();
    std::cout << "Matricula: " << getMatricula() << std::endl; 
    std::cout << "Curso: "     << getCurso()     << std::endl;

}