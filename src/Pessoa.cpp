

// Dependencias Necessarias

#include "Pessoa.h"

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

/**
 * @brief Define o nome da pessoa.
 *
 * Armazena o nome informado no atributo nome.
 *
 * @param nome Nome que será atribuído à pessoa.
 */
void Pessoa::setNome(const std::string &nome)
{
    this->nome = nome;
}

/**
 * @brief Define o CPF da pessoa.
 *
 * Armazena o CPF informado no atributo CPF.
 *
 * @param CPF CPF que será atribuído à pessoa.
 */
void Pessoa::setCPF(const std::string &CPF)
{
    this->CPF = CPF;
}

/**
 * @brief Define a data de nascimento da pessoa.
 *
 * Encaminha os valores informados para o método setData()
 * do atributo nascimento.
 *
 * @param dia Dia de nascimento.
 * @param mes Mês de nascimento.
 * @param ano Ano de nascimento.
 */
void Pessoa::setNascimento( int dia, int mes, int ano )
{
    this->nascimento.setData(dia, mes, ano);
}


// Getters

/**
 * @brief Retorna o nome da pessoa.
 *
 * @return Nome armazenado no objeto.
 */
std::string Pessoa::getNome() const
{
    return this->nome;
}

/**
 * @brief Retorna o CPF da pessoa.
 *
 * @return CPF armazenado no objeto.
 */
std::string Pessoa::getCPF() const
{
    return this->CPF;
}

/**
 * @brief Retorna a data de nascimento da pessoa.
 *
 * @return Objeto Data correspondente ao nascimento.
 */
Data Pessoa::getNascimento() const
{
    return this->nascimento;
}

/**
 * @brief Retorna o tipo da pessoa.
 *
 * @return Código que identifica uma pessoa como Pessoa.
 */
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
 * @brief Exibe o tipo da pessoa.
 *
 * Imprime a identificação "Pessoa" na saída padrão.
 */
void Pessoa::imprimeTipo() const
{
    std::cout << "Pessoa";
}

/**
 * @brief Solicita e armazena o nome da pessoa.
 *
 * Solicita o nome completo ao usuário e verifica se a entrada
 * não está vazia. Caso esteja, solicita uma nova entrada.
 */
void Pessoa::escreveNome()
{
    std::string nome;
    bool valido = false;
    
    do 
    {
        std::cout << "\nNome completo: ";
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

// #PROFESSOR 


// Construtor

Professor::Professor()
{
    quantidade_Professores++;
}

Professor::Professor(std::string nome, std::string CPF, std::string titulacao)
{
    setNome(nome);
    setCPF(CPF);
    setTitulacao(titulacao);
}

Professor::~Professor()
{
    quantidade_Professores--;
}

/**
 * @brief Define a titulação do professor.
 *
 * Armazena a titulação informada no atributo titulacao.
 *
 * @param titulacao Titulação que será atribuída ao professor.
 */
void Professor::setTitulacao(std::string titulacao)
{
    this->titulacao = titulacao;
}

/**
 * @brief Retorna a titulação do professor.
 *
 * @return Titulação armazenada no objeto.
 */
std::string Professor::getTitulacao () const
{
    return this->titulacao;
}

/**
 * @brief Retorna o tipo do objeto.
 *
 * @return Código que identifica o objeto como Professor.
 */
int Professor::getTipo() const
{
    return TIPO_PROFESSOR;
}

// Metodos da Classe Professor

/**
 * @brief Realiza a leitura dos dados de um professor.
 *
 * Executa a leitura dos dados pessoais herdados de Pessoa e
 * solicita ao usuário a titulação do professor.
 * Os valores informados são armazenados no objeto.
 */
void Professor::escrevePessoa()
{

    std::string titulacao;

    Pessoa::escrevePessoa();

    int opcao = -1;
    do 
    {
     
        std::cout << "\n\t\tQual titulação?\n[1] - Especialista. [2] - Mestre. [3] - Doutor."<< std::endl;
        opcao = Pessoa::lerInteiro("\nOpção: ");

        if ( opcao < 1 || opcao > 3 )
        {
            std::cout << "\nOpção invalida!\nInsira novamente.\n";
        }

    } while ( opcao < 1 || opcao > 3);

    if ( opcao == 1 ) setTitulacao("Especialista");
    if ( opcao == 2 ) setTitulacao("Mestre");
    if ( opcao == 3 ) setTitulacao("Doutor");
}

/**
 * @brief Exibe os dados completos do professor.
 *
 * Imprime os dados pessoais herdados de Pessoa, além da
 * titulação.
 */
void Professor::ImprimePessoa() const
{

    Pessoa::ImprimePessoa();
    std::cout << "Titulação: " << getTitulacao() << std::endl; 

}

/**
 * @brief Exibe o tipo do objeto.
 *
 * Imprime a identificação "Professor" na saída padrão.
 */
void Professor::imprimeTipo() const
{
    std::cout << "Professor";
}

// #ALUNO


// Construtor

Aluno::Aluno()
{
    quantidade_Alunos++;
}

Aluno::Aluno(std::string nome, std::string CPF)
{
    quantidade_Alunos++;
    setNome(nome);
    setCPF(CPF);
}

// Destrutor

Aluno::~Aluno()
{
    quantidade_Alunos--;
}

// Setters

/**
 * @brief Define a matrícula do aluno.
 *
 * Armazena a matrícula informada no atributo matricula.
 *
 * @param matricula Matrícula que será atribuída ao aluno.
 */
void Aluno::setMatricula(std::string matricula)
{
    this->matricula = matricula;
}

// Getters

/**
 * @brief Retorna a matrícula do aluno.
 *
 * @return Matrícula armazenada no objeto.
 */
std::string  Aluno::getMatricula() const
{
    return this->matricula;
}

/**
 * @brief Retorna o tipo do objeto.
 *
 * @return Código que identifica o objeto como Aluno.
 */
int Aluno::getTipo() const
{
    return TIPO_ALUNO;
}

// Metodos da Classe Aluno

/**
 * @brief Solicita e armazena a matrícula do aluno.
 *
 * Solicita uma matrícula ao usuário e verifica se ela possui
 * entre 1 e 6 caracteres. Caso contrário, solicita novamente.
 */
void Aluno::escreveMatricula()
{
    std::string matricula;
    bool valido = false;

    while(!valido) 
    {
        std::cout << "Matricula [6 caracteres]: ";
        getline(std::cin, matricula);

        if ( matricula.size() < 1 || matricula.size() > 6 )
        {
            std::cout << "\nErro: Insira no maximo 6 caracteres.\n" << std::endl; 
        }
        else
        {
            valido = true;
        }
    }


    setMatricula(matricula);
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
    escreveMatricula(); 
                    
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


}

/**
 * @brief Exibe o tipo do objeto.
 *
 * Imprime a identificação "Aluno" na saída padrão.
 */
void Aluno::imprimeTipo() const
{
    std::cout << "Aluno";
}

/**
 * @brief Lê e valida um número inteiro informado pelo usuário.
 *
 * Aceita somente entradas compostas por dígitos numéricos,
 * com comprimento entre 1 e 9 caracteres.
 *
 * @param msg Mensagem apresentada ao usuário antes da leitura.
 *
 * @return Valor inteiro correspondente à entrada validada.
 */
int Pessoa::lerInteiro(const std::string &msg)
{

    std::string linha;      /* Porque dessa função?:                                                      */
    int valor = 0;          /* Como durante a criação do codigo eu escolhi pedir pro usuario digitar      */
    bool valido = false;    /* um numero para selecionar uma opção, muita das vezes ficava um \n preso    */
                            /* no buffer que o getLine acabava comendo, por consequencia: Strings vazias. */
    while ( !valido )
    {
        std::cout << msg; // Imprime a mensagem passada pelo Usuario.
        std::getline(std::cin, linha);

        int tam = linha.size(); // devolve a quantidade de bytes da string
        valido = ( tam >= 1 && tam <= 9 );  // tam <= 9 pra garantir que o numero digitado caiba dentro de um int

        for ( int i = 0; i < tam && valido; i++ )
        {
            if (!std::isdigit(static_cast<unsigned char>(linha[i])))    /* isDigit checa se um char é digito ou nao entre 0 - 9. */
                valido = false;                                         /* static_cast foi usado somente para deixar explicito a conversao */
        }                                                               /* de um char ( linha[i] ) para um unsigned char, que é um caractere sem sinal */

        if ( valido )
        {
            valor = 0;

            for ( int i = 0; i < tam; i++ )
            {
                valor = valor * 10 + (linha[i] - '0');   /* Caso todos caracteres sejam numeros, essa parte da função */ 
            }                                            /* vai passar de caractere em caractere convertendo em numero*/
        }                                                /* e depois em unidade, dezena, centena e assim por diante   */
        else
        {
                std::cout << "Digite apenas numeros." << std::endl; /* Mensagem de erro caso oq foi digitado tenha letras.*/
        }

    }

    return valor; // Devolve o valor convertido
}


