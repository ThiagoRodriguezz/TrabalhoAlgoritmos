//Dependencias Necessarias

#include "Data.h"

#include <iostream>

#include <string>
#include <cctype>
#include <cstring>


// Metodos da Classe Data

// Construtores


    Data::Data()
    {
        this->dia = 0;
        this->mes = 0;
        this->ano = 0;
    }

    Data::Data( int dia, int mes, int ano ) : dia(0), mes(0), ano(0)
    {

        if ( dataValida(dia, mes, ano))   /*  Foi usado a função dataValida dentro do construtor   */
        {                                 /*  pra evitar que datas invalidas sejam setadas.   */
            setData(dia, mes, ano);
        }

    }

// Destrutor    

    Data::~Data()
    {
    }

// Setters

/**
 * @brief Define o dia da data.
 *
 * Verifica se o dia está entre 1 e 31. Caso seja válido,
 * armazena o valor no atributo dia.
 *
 * @param dia Valor do dia.
 * @return true se o dia for válido; false caso contrário.
 */
bool Data::setDia(int dia)
{
    bool valido = false;
    
    if ( dia > 0 && dia <= 31 )
    {   
        this->dia = dia;
        valido = true;
    }

    return valido;
     
}

/**
 * @brief Define o mês da data.
 *
 * Verifica se o mês está entre 1 e 12. Caso seja válido,
 * armazena o valor no atributo mes.
 *
 * @param mes Valor do mês.
 * @return true se o mês for válido; false caso contrário.
 */
bool Data::setMes(int mes)
{
    bool valido = false;
    
    if ( mes > 0 && mes <= 12 )
    {   
        this->mes = mes;
        valido = true;
    }

    return valido;

}

/**
 * @brief Define o ano da data.
 *
 * Armazena diretamente o valor informado no atributo ano,
 * sem realizar validação.
 *
 * @param ano Valor do ano.
 * @return Sempre retorna true.
 */
bool Data::setAno(int ano)
{
    this->ano = ano;
    return true;
}

/**
 * @brief Define a data completa.
 *
 * Valida os valores de dia, mês e ano por meio de dataValida().
 * Caso sejam válidos, atualiza os três atributos do objeto.
 *
 * @param dia Dia da data.
 * @param mes Mês da data.
 * @param ano Ano da data.
 * @return true se a data for válida; false caso contrário.
 */
bool Data::setData( int dia, int mes, int ano )
{

    if (!dataValida(dia, mes, ano))
        return false;

    this->dia = dia;
    this->mes = mes;
    this->ano = ano;

    return true;

}

// Getters

/**
 * @brief Retorna o dia da data.
 *
 * @return Valor armazenado no atributo dia.
 */
int Data::getDia() const
{
    return this->dia;
}

/**
 * @brief Retorna o mês da data.
 *
 * @return Valor armazenado no atributo mes.
 */
int Data::getMes() const
{
    return this->mes;
}

/**
 * @brief Retorna o ano da data.
 *
 * @return Valor armazenado no atributo ano.
 */
int Data::getAno() const
{
    return this->ano;
}

// Funções da Classe

/**
 * @brief Verifica se o mês informado corresponde ao mês da data.
 *
 * Compara o mês recebido como parâmetro com o valor armazenado
 * no atributo mes.
 *
 * @param mes Mês utilizado na comparação.
 * @return true se os meses forem iguais; false caso contrário.
 */
bool Data::checkMes(int mes)
{
    return ( mes == this->mes );
}

/**
 * @brief Verifica se a data armazenada no objeto é válida.
 *
 * Verifica se o mês está entre 1 e 12, se o dia é positivo
 * e se respeita a quantidade de dias do mês correspondente,
 * considerando também os anos bissextos.
 *
 * @return true se a data armazenada for válida.
 * @return false caso contrário.
 */
bool Data::dataValida()
{
    int dia = this->dia;
    int mes = this->mes;
    int ano = this->ano;

    if ( mes < 1 || mes > 12 )
        return false;

    if ( dia < 1 )
        return false;

    if ( dia > diaMes(mes, ano) ) /*  Aqui diaMes é chamado pra confirmar se dia inserido  */
        return false;             /*  esta dentro do escopo dos dias do mês informado   */  

    if ( dia == 29 && mes == 2 && !eBisexto(ano) )
        return false;

    return true;
}

/**
 * @brief Verifica se uma data informada é válida.
 *
 * Analisa os valores de dia, mês e ano, verificando se o mês
 * está dentro do intervalo permitido e se o dia corresponde
 * à quantidade de dias do mês informado.
 * Considera a ocorrência de anos bissextos.
 *
 * @param dia Dia a ser validado.
 * @param mes Mês a ser validado.
 * @param ano Ano a ser validado.
 *
 * @return true se a data for válida.
 * @return false caso contrário.
 */
bool Data::dataValida(int dia, int mes, int ano)
{
    if (mes < 1 || mes > 12)
    {
        std::cout << "ERRO: Mês fora do escopo." << std::endl;
        return false;
    }
        

    if (dia < 1)
        {
            std::cout << "ERRO: Dia negativo." << std::endl;
            return false;
        }

    int diasM[12] = {
        31, 28, 31, 30,
        31, 30, 31, 31,
        30, 31, 30, 31
    };

    if (eBisexto(ano))
        diasM[1] = 29;  /*  1 se refere a Fevereiro.   */

    if (dia > diasM[mes - 1]) 
        {
            std::cout << "\nERRO: Dia informado maior que o numero de dias no mês." << std::endl;
            return false;
        }

    return true;
}

/**
 * @brief Verifica se existe uma data definida no objeto.
 *
 * Utiliza o atributo mes para identificar se o objeto ainda
 * possui os valores padrão do construtor ou se uma data foi definida.
 *
 * @return true se o mês estiver definido.
 * @return false caso contrário.
 */
bool Data::dataEstaDefinida() const  
{                                    /*  Criada pra verificar se a data foi definido pelo     */
        return mes != 0;             /*  usuario ou se ta usando o construtor padrão. (0/0/0) */

}

/**
 * @brief Retorna o nome do mês armazenado no objeto.
 *
 * Utiliza um vetor de strings contendo os nomes dos meses
 * para converter o valor numérico do atributo mes em seu
 * respectivo nome por extenso.
 *
 * @return Nome do mês correspondente.
 * @return "Mês invalido." caso o mês esteja fora do intervalo permitido.
 */
std::string Data::mesExtenso()
{

    static const std::string mes[12] 
                        {
                            "Janeiro", "Fevereiro", "Março",
                            "Abril",   "Maio",      "Junho", 
                            "Julho",   "Agosto",    "Setembro", 
                            "Outubro", "Novembro",  "Dezembro"
                        };

    if (this->mes < 1 || this->mes > 12)
        return "Mês invalido.";
            
    return mes[this->mes-1];
}

/**
 * @brief Determina a quantidade de dias de um mês específico.
 *
 * Consulta a quantidade de dias correspondente ao mês informado,
 * considerando a ocorrência de anos bissextos para o mês de fevereiro.
 *
 * @param mes Mês utilizado na consulta.
 * @param ano Ano utilizado para verificar se é bissexto.
 *
 * @return Quantidade de dias do mês informado.
 * @return 0 caso o mês esteja fora do intervalo permitido.
 */
int Data::diaMes(int mes, int ano)
{
    if (mes < 1 || mes > 12)
        {
            std::cout << "ERRO: Mês fora do escopo." << std::endl;
            return 0;
        }

    int diasM[12] = {
        31, 28, 31,
        30, 31, 30,
        31, 31, 30,
        31, 30, 31
    };

    int mesAlvo = diasM[mes - 1];  /*  subtraido 1 para corrigir o indice do vetor  */

    if (eBisexto(ano) && mes == 2)
    {
        mesAlvo = 29;
    }

    return mesAlvo;
}

/**
 * @brief Solicita e realiza a leitura de uma data de nascimento.
 *
 * Recebe a data informada pelo usuário no formato dd/mm/aaaa,
 * utiliza formataData() para padronizar a entrada e textToNum()
 * para converter os valores e armazená-los no objeto.
 * Repete a solicitação enquanto a entrada for inválida.
 */
void Data::escreveData()
{
    bool valido = false;
    
    std::string linha;      /* Porque dessa função: */
    char formatado[50];     /* Era necessario que a data inserida pelo usuario fosse convertida para dd/mm/aaaa    */
                            /* Essa função rejeita inputs fora desse formato e formata eles. Caso o usuario digite */
    do                      /* 1/1/2001 ela transforma em 01/01/2001.                                              */
    {

        std::cout << "Data de Nascimento - [dd/mm/aaaa]: ";
        std::getline(std::cin, linha); 

        if ( formataData(linha.c_str(), formatado) && textToNum(formatado) ) /*  Funções usadas para formatar e depois converter de texto para numero */
        {
            valido = true;
        }
        else
        {
            std::cout<< "Insira novamente.\n"<< std::endl;
        }


    } while ( !valido );

}

/**
 * @brief Exibe a data armazenada no objeto.
 *
 * Verifica se existe uma data definida antes de realizar a impressão.
 * Caso contrário, informa que a data não foi fornecida.
 *
 * A data é exibida no formato dia/mês/ano.
 */
bool Data::imprimeData()
{
    if ( !dataEstaDefinida())  /* Evita imprimir a data padrao do construtor (0/0/0000) */
    {
        std::cout << "ERRO. Data não informada" << std::endl;
        return false;
    }

    std::cout << "" << getDia() << "/" << "" << getMes() << "/" << getAno() << std::endl;
    return true;
}


// Funções complementares

/**
 * @brief Verifica se determinado ano é bissexto.
 *
 * Utiliza as regras do calendário gregoriano para determinar
 * se o ano possui 366 dias.
 *
 * @param ano Ano que será verificado.
 *
 * @return true se o ano for bissexto.
 * @return false caso contrário.
 */
bool Data::eBisexto( int ano )  /*  Verifica se um ano é bisexto ou nao   */
{
    bool bisexto = false;

    if ( (ano % 400 == 0) || (ano % 4 == 0 && ano % 100 != 0) )
    {
        bisexto = true;
    }

    return bisexto;
}

/**
 * @brief Valida e padroniza uma data informada como texto.
 *
 * Verifica a estrutura da entrada, identifica os separadores
 * e valida a quantidade de caracteres de cada componente.
 * Padroniza dia e mês com dois dígitos e mantém o ano com
 * até quatro dígitos, permitindo também anos negativos.
 *
 * @param texto String contendo a data informada pelo usuário.
 * @param formatado Vetor de caracteres que receberá a data formatada.
 *
 * @return true se a entrada possuir formato válido.
 * @return false caso sejam encontrados caracteres ou formatos inválidos.
 */
bool Data::formataData(const char texto[], char formatado[])
{
    int posFinal = strlen(texto);

    if (posFinal > 11 || posFinal < 5)
        {
            std::cout << "\nERRO: Data com tamanho invalido." << std::endl;
            return false;
        }

    char *posPB = nullptr;

    int posicaoBarra1 = 0;
    int posicaoBarra2 = 0;

    // Procura a primeira barra
    posPB = (char*)strchr(texto, '/');

    if (posPB == nullptr)
        {
            std::cout << "\nERRO: Data digitada de forma incorreta." << std::endl;
            return false;
        }

    posicaoBarra1 = posPB - texto;

    // Verifica o tamanho do dia
    if (posicaoBarra1 < 1 || posicaoBarra1 > 2)
        {
            std::cout << "\nERRO: Dia com tamanho invalido." << std::endl;
            return false;
        }

    // Procura a segunda barra
    posPB = (char*)strchr(posPB + 1, '/');

    if (posPB == nullptr)
        {
            std::cout << "\nERRO: Data digitada de forma incorreta." << std::endl;
            return false;
        }

    posicaoBarra2 = posPB - texto;

    // Verifica o tamanho do mês
    int tamMes = posicaoBarra2 - posicaoBarra1 - 1;

    if (tamMes < 1 || tamMes > 2)
        {
            std::cout << "\nERRO: Mês com tamanho invalido." << std::endl;
            return false;
        }

    // Verifica se dia e mês possuem apenas dígitos
    for (int i = 0; i < posicaoBarra1; i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(texto[i])))
            {
                std::cout << "\nERRO: Caracteres invalidos (dia). Insira somente numeros." << std::endl;
                return false;
            }
    }

    for (int i = posicaoBarra1 + 1; i < posicaoBarra2; i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(texto[i])))
            {
                std::cout << "\nERRO: Caracteres invalidos (mes). Insira somente numeros." << std::endl;
                return false;
            }
    }

    // Formata o dia

    int pos = 0;

    if (posicaoBarra1 == 1)
        formatado[pos++] = '0';

    for (int i = 0; i < posicaoBarra1; i++)
    {
        formatado[pos++] = texto[i];
    }

    formatado[pos++] = '/';

    // Formata o mês

    if (tamMes == 1)
        formatado[pos++] = '0';

    for (int i = posicaoBarra1 + 1; i < posicaoBarra2; i++)
    {
        formatado[pos++] = texto[i];
    }

    formatado[pos++] = '/';

    // Verifica se o ano é negativo

    int inicioAno = posicaoBarra2 + 1;

    if (texto[inicioAno] == '-')
    {
        formatado[pos++] = '-';
        inicioAno++;
    }

    // Verifica quantidade de dígitos do ano

    int tamAno = posFinal - inicioAno;

    if (tamAno < 1 || tamAno > 4)
        {
            std::cout << "\nERRO: Ano com tamanho invalido." << std::endl;
            return false;
        }

    // Verifica se o ano possui somente dígitos

    for (int i = inicioAno; i < posFinal; i++)
    {
        if (!std::isdigit(static_cast<unsigned char>(texto[i])))
           {
            std::cout << "\nERRO: Caracteres invalidos (ano). Insira somente numeros." << std::endl;
            return false;
            }
    }

    // Copia o ano

    for (int i = inicioAno; i < posFinal; i++)
    {
        formatado[pos++] = texto[i];
    }

    formatado[pos] = '\0';

    return true;
}

/**
 * @brief Converte uma data formatada em texto para valores numéricos.
 *
 * Extrai os valores de dia, mês e ano da string recebida,
 * realiza a conversão dos caracteres para números inteiros,
 * verifica a validade da data e, caso seja válida,
 * armazena os valores no objeto utilizando setData().
 *
 * @param data String contendo a data no formato dd/mm/aaaa.
 *
 * @return true se a conversão e o armazenamento forem realizados com sucesso.
 * @return false se a data for inválida.
 */
bool Data::textToNum(const char data[])
{
    int dia, mes, ano = 0;

    dia = (data[0] - '0') * 10 + (data[1] - '0'); /*Transforma o primeiro numero de dia em dezena e o segundo em unidade */
    mes = (data[3] - '0') * 10 + (data[4] - '0'); /*Transforma o primeiro numero de mes em dezena e o segundo em unidade */

    int inicioAno = 6;
    int sinal = 1;

    if (data[inicioAno] == '-')
    {
        sinal = -1;
        inicioAno++;
    }

    for (int i = inicioAno; data[i] != '\0'; i++)
    {
        ano = ano * 10 + (data[i] - '0'); /*Formata os digitos de ano em milhar, centena, dezena, unidade.*/
    }

    ano *= sinal;

    if (!dataValida(dia, mes, ano))
        return false;

    return setData(dia, mes, ano);
}

