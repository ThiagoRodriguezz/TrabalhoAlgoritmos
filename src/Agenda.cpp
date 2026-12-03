
#include "Agenda.h"
#include "Pessoa.h"
#include <limits>

//Dependencias Necessarias

#include <iostream>
#include <string>
#include <cctype>

// Construtores 

Agenda::Agenda()
{

    for ( int i = 0; i < MAX_P_PESSOAS; i++ )
    {
        pessoas[i] = nullptr;
    }
}


Agenda::~Agenda()
{
    for (int i = 0; i < TAM_PESSOAS; i++)
    {
        delete pessoas[i];
    }
}


// Funções da Classe

void Agenda::menu()
{
    

   int x = -1;
    
    do 
    {

        std::cout << std::endl;
        std::cout << "\t=-=-=-= Menu. =-=-=-=" << std::endl;

        std::cout << std::endl;
        std::cout << "0 - Sair do programa." << std::endl;
        std::cout << "1 - Cadastrar uma pessoa." << std::endl;
        std::cout << "2 - Listar pessoas cadastradas." << std::endl;
        std::cout << "3 - Listar aniversariantes do mês." << std::endl;
        std::cout << "4 - Pesquisar por nome." << std::endl;
        std::cout << "5 - Pesquisar por CPF." << std::endl;
        std::cout << "6 - Excluir pessoa." << std::endl;
        std::cout << "7 - Apagar todas as pessoas cadastradas." << std::endl;

        x = Pessoa::lerInteiro("\nOpção: ");

        switch(x)
        {
            case 1: Agenda::cadastraPessoa(); break;
            case 2: Agenda::listarPessoas(); break;
            case 3: Agenda::listarAniversariantes(); break;
            case 4: Agenda::pesquisaNome(); break;
            case 5: Agenda::pesquisaCPF(); break;
            case 6: Agenda::excluirPessoa(); break;
            case 7: Agenda::apagarTodasPessoas(); break;
            case 0: break;

            default: 
                std::cout <<"Valor diferente das opcoes [0,7] - " << x << "."<< std::endl;
                getchar();
        }

    } while ( x != 0 );
    
}

/**
 * @brief Realiza o cadastro de uma nova pessoa na agenda.
 *
 * Solicita o tipo de pessoa que será cadastrada (Professor ou Aluno),
 * cria o objeto correspondente e armazena seu endereço no vetor de pessoas.
 *
 * @return true se o cadastro for realizado com sucesso.
 * @return false se o limite de pessoas for atingido ou se o usuário cancelar.
 */
bool Agenda::cadastraPessoa()
{
    std::cout << std::endl;
    std::cout << "\t=-=-=-= Cadastro de pessoas. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS >= MAX_P_PESSOAS ) /*Impede que sejam criados mais pessoas doq o limite maximo definido*/
    {
        std::cout << std::endl;
        std::cout << "\tNumero maximo de pessoas ja cadastrado." << std::endl; 
        return false;
    }


    int tipo = lerTipo();           /* Pergunta se quer cadastrar um professor ou aluno. */
    if ( tipo == 0 ) return false;  /* 0 -  representa a opção de sair.                  */


    Pessoa *p = nullptr;

    if ( tipo == 1 )
    {
        p = new Professor();
    }
    if ( tipo == 2 )
    {
       p = new Aluno();
    }


    p->escrevePessoa();

    pessoas[TAM_PESSOAS] = p; 
    TAM_PESSOAS++;

    pausa();

    return true;
}

/**
 * @brief Exibe os nomes de todas as pessoas cadastradas na agenda.
 *
 * Apresenta cada pessoa acompanhada de seu respectivo índice no vetor.
 * Caso não existam pessoas cadastradas, informa ao usuário.
 */
void Agenda::pessoasCadastradas()
{

    if ( TAM_PESSOAS == 0 ) /* TAM_PESSOAS é incrementado sempre que cadastraPessoa é executado com sucesso */
    {
        std::cout << std::endl;
        std::cout << "\tNenhuma pessoa cadastrada." << std::endl;
        return;
    }

    for ( int i = 0; i < TAM_PESSOAS; i++ )     /* Essa função foi criada para ser usada exclusivamente nas funções   */
    {                                                   /* que apagam uma pessoa ou a agenda inteira, ela mostra um nome e um */ 
        printf("[%d] - ", i+1);                         /* indice correspondente de cada pessoa.                               */
        pessoas[i]->ImprimeNome();
    }

    std::cout << std::endl;


}

/**
 * @brief Lista as pessoas cadastradas de acordo com seu tipo.
 *
 * Permite ao usuário escolher entre listar Professores ou Alunos.
 * Percorre o vetor de pessoas e imprime os dados dos objetos
 * que correspondem ao tipo selecionado.
 */
void Agenda::listarPessoas()
{
    std::cout << std::endl;
    std::cout << "\t=-=-=-= Listagem de pessoas. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS == 0 )
    {
        std::cout << std::endl;
        std::cout << "\tNenhuma pessoa cadastrada." << std::endl;
        return;
    }

    bool achou = false;             /*FLAG pra caso não tenha professores ou alunos cadastrados. */

    int tipo = Agenda::lerTipo();   /* Pergunta se quer listar um professor ou aluno. */
    if ( tipo == 0 ) return;        /* 0 -  representa a opção de sair. */

    if ( tipo == TIPO_PROFESSOR )
    {
        std::cout << std::endl;
        std::cout << "\tProfessores: " << std::endl;
    }
    if ( tipo == TIPO_ALUNO )
    {
        std::cout << std::endl;
        std::cout << "\tAlunos: " << std::endl;
    }

    for ( int i = 0; i < TAM_PESSOAS; i++)  
    {                                               
        if ( pessoas[i]->getTipo() == tipo )        /* Percorre o vetor de ponteiros verificando se o tipo é */
        {                                           /* o mesmo que o usuario inseriu, caso for ele imprime.  */
            pessoas[i]->ImprimePessoa();
            achou = true;
        }
    }

    if ( !achou )   
    {
        if ( tipo == TIPO_PROFESSOR )
        {
            std::cout << std::endl;
            std::cout << "\tNenhum professor cadastrado." << std::endl;
        }
        
        if ( tipo == TIPO_ALUNO )
        {
            std::cout << std::endl;
            std::cout << "\tNenhum aluno cadastrado." << std::endl;
        }
    }

    pausa();
}

/**
 * @brief Lista as pessoas que fazem aniversário em determinado mês.
 *
 * Solicita ao usuário um mês válido e percorre o vetor de pessoas,
 * verificando o mês de nascimento de cada uma.
 *
 * @return true se pelo menos um aniversariante for encontrado.
 * @return false se não existirem pessoas cadastradas ou aniversariantes no mês.
 */
bool Agenda::listarAniversariantes()
{
    std::cout << std::endl;
    std::cout << "\t=-=-=-= Listagem de aniversariantes. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS == 0 )
    {
        std::cout << std::endl;
        std::cout << "\tNenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    int mes = -1;    
    
    while ( mes < 1 || mes > 12 )
    {
        mes = Pessoa::lerInteiro("Mes [1 - 12]: ");

        if ( mes < 1 || mes > 12 )
        {
            std::cout << std::endl;
            std::cout << "\tMes invalido.\n" << std::endl;
        }
    }


    bool anivesariantes = false; /*FLAG criada para caso nao tenha aniversariantes cadastrados no mês pesquisado*/
    
    int contador = 0;
    for ( int i = 0; i < TAM_PESSOAS; i++)
    {
        if ( pessoas[i]->getNascimento().getMes() == mes )
        {

            contador++;

            std::cout << "\n[" << contador << "] - " << pessoas[i]->getNome() << " - ";
            pessoas[i]->getNascimento().imprimeData();
            
            anivesariantes = true;
        } 
    }

    if ( !anivesariantes )
    {
        std::cout << std::endl;
        std::cout << "\tNão existem aniversariantes cadastrados nesse mês\n" << std::endl;
    }
   
    pausa();

    return anivesariantes;
}

/**
 * @brief Pesquisa pessoas cadastradas utilizando o nome.
 *
 * Solicita ao usuário um nome e percorre o vetor de pessoas,
 * comparando o nome informado com os nomes cadastrados.
 *
 * @return true se pelo menos uma pessoa for encontrada.
 * @return false se nenhuma pessoa corresponder à pesquisa ou se a agenda estiver vazia.
 */
bool Agenda::pesquisaNome()
 {

    std::cout << std::endl;
    std::cout << "\t=-=-=-= Pesquisa por nome. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS == 0 )
    {
        std::cout << std::endl;
        std::cout << "\tNenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    bool encontrado = false; /* FLAG para caso nao encontre pessoas cadastradas com esse nome.*/

    std::string nome;
    std::cout << "Entre com o primero nome: ";
    std::getline(std::cin, nome);

    for ( int i = 0; i < TAM_PESSOAS; i++)
    {
        if ( pessoas[i]->getNome() == nome )
        {
            pessoas[i]->ImprimePessoa();
            encontrado = true;
        } 
    }

    if ( !encontrado )
    {
        std::cout << std::endl;
        std::cout << "\tNão existem pessoas cadastradas com esse nome." << std::endl;
    }
   
    pausa();

    return encontrado;

 }

 /**
 * @brief Pesquisa uma pessoa cadastrada utilizando seu CPF.
 *
 * Solicita um CPF ao usuário, verifica sua validade e formata
 * o documento antes de compará-lo com os CPFs cadastrados.
 *
 * @return true se uma pessoa correspondente for encontrada.
 * @return false se o CPF for inválido, não houver correspondência
 *         ou a agenda estiver vazia.
 */
bool Agenda::pesquisaCPF()
 {
    std::cout << std::endl;
    std::cout << "\t=-=-=-= Pesquisa por CPF. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS == 0 )
    {
        std::cout << std::endl;
        std::cout << "\tNenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    bool encontrado = false; /* FLAG usada para caso nao tenha pessoas cadastradas com esse CPF */

    std::string CPF;
    std::string CPF_FORMATADO;

    std::cout << "CPF: ";
    std::getline(std::cin, CPF);

    if (!Pessoa::formataCPF(CPF, CPF_FORMATADO))
    {
        std::cout << std::endl;
        std::cout << "\tCPF invalido.\n" << std::endl;
        return false;
    }

    for ( int i = 0; i < TAM_PESSOAS; i++)
    {

        if ( pessoas[i]->getCPF() == CPF_FORMATADO )
        {
            pessoas[i]->ImprimePessoa();
            encontrado = true;
        } 
    }

    pausa();

    return encontrado;

 }

 /**
 * @brief Exclui uma pessoa específica da agenda.
 *
 * Exibe as pessoas cadastradas, solicita o índice da pessoa que
 * deverá ser excluída, libera a memória ocupada pelo objeto e
 * reorganiza os elementos restantes do vetor.
 *
 * @return true se a exclusão for realizada com sucesso.
 * @return false se a agenda estiver vazia, se o índice for inválido
 *         ou se o usuário cancelar a operação.
 */
bool Agenda::excluirPessoa()
{
    std::cout << std::endl;
    std::cout << "\t=-=-=-= Excluir uma pessoa. =-=-=-=\n" << std::endl;
    
    if ( TAM_PESSOAS == 0 )
    {
        std::cout << std::endl;
        std::cout << "\tNenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    pessoasCadastradas();

    std::cout << "[0] - Sair.\n" << std::endl;
    int indice = Pessoa::lerInteiro("Qual pessoa você deseja excluir?: ");

    if ( indice == 0 ) return false;

    if ( indice > TAM_PESSOAS )
    {
        std::cout << std::endl;
        std::cout << "\tIndice invalido." << std::endl;
        return false;
    }

    indice = indice - 1; /* Corrige o indice, o listarPessoas mostra pessoas de 1 - 30 */
    delete pessoas[indice];

    for ( int i = indice; i < TAM_PESSOAS - 1; i++ )
    {
        pessoas[i] = pessoas[i+1];
    }

    TAM_PESSOAS--;
    pessoas[TAM_PESSOAS] = nullptr;

    std::cout << std::endl;
    std::cout << "\tExcluido com sucesso." << std::endl;
    pausa();
    
    return true;
}

/**
 * @brief Exclui todas as pessoas cadastradas na agenda.
 *
 * Solicita confirmação do usuário antes de percorrer o vetor,
 * liberar a memória de todos os objetos cadastrados e redefinir
 * a quantidade de pessoas para zero.
 *
 * @return true se todas as pessoas forem excluídas.
 * @return false se a agenda estiver vazia ou se o usuário cancelar.
 */
bool Agenda::apagarTodasPessoas()
{
    std::cout << std::endl;
    std::cout << "\t=-=-=-= Limpar a agenda. =-=-=-=\n" << std::endl;
    
    if ( TAM_PESSOAS == 0 )
    {
        std::cout << std::endl;
        std::cout << "\tNenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    pessoasCadastradas();
    
    int x;

    do 
    {
        std::cout << "Tem certeza que deseja excluir todas pessoas?\n" << std::endl;
        x = Pessoa::lerInteiro("[1] - Sim.\n[2] - Não.\n\nOpcao: ");
        
        if ( x < 1 || x > 2 )
        {
            std::cout << std::endl;
            std::cout << "\tOpção invalida.\n" << std::endl;
        }

    } while ( x < 1 || x > 2 );
    
    if ( x == 2 ) return false;

    for ( int i = 0; i < TAM_PESSOAS; i++ )
    {
        delete pessoas[i];      /*Deleta a pessoa cadastrada na posição do vetor*/
        pessoas[i] = nullptr;   /*Transforma o ponteiro que antes apontava pra pessoa em null por boas praticas.*/
    }

    TAM_PESSOAS = 0;  /*Redefine a quantidade de pessoas pra 0, zerando a agenda.*/
    
    std::cout << std::endl;
    std::cout << "\tAgenda limpa com sucesso." << std::endl;
    pausa();

    return true;

}


// Função complementar

/**
 * @brief Solicita e valida o tipo de pessoa desejado pelo usuário.
 *
 * Apresenta as opções de Professor, Aluno ou sair.
 * Repete a solicitação enquanto o usuário informar uma opção inválida.
 *
 * @return TIPO_PROFESSOR para Professor.
 * @return TIPO_ALUNO para Aluno.
 * @return 0 caso o usuário escolha sair.
 */
int Agenda::lerTipo()
{
    int tipo = -1;          /* Porque dessa função? */
    bool valido = false;    /* Como o usuario pode escolher entre cadastrar um professor e um aluno */
                            /* se fez necessario que houvesse a opção de escolher entre um dos dois */
    do                      /* letTipo() faz essa pergunta. */
    {
        
        printf("[1] - Professor.\n");
        printf("[2] - Aluno.\n");

        printf("\n[0] - Voltar ao menu anterior.\n");
        

        tipo = Pessoa::lerInteiro("\nTipo: ");

        if ( tipo == TIPO_ALUNO || tipo == TIPO_PROFESSOR || tipo == 0 )
        {
            valido = true;
        }

        if ( !valido )
        {
            std::cout << "\nOpção invalida\nEntre com 1, 2 ou 0.\n\n";
        }

    } while(!valido );


    return tipo;
}

// /**
//  * @brief Lê e valida um número inteiro informado pelo usuário.
//  *
//  * Aceita somente entradas compostas por dígitos numéricos,
//  * com comprimento entre 1 e 9 caracteres.
//  *
//  * @param msg Mensagem apresentada ao usuário antes da leitura.
//  *
//  * @return Valor inteiro correspondente à entrada validada.
//  */
// int Agenda::lerInteiro(const std::string &msg)
// {

//     std::string linha;      /* Porque dessa função?:                                                      */
//     int valor = 0;          /* Como durante a criação do codigo eu escolhi pedir pro usuario digitar      */
//     bool valido = false;    /* um numero para selecionar uma opção, muita das vezes ficava um \n preso    */
//                             /* no buffer que o getLine acabava comendo, por consequencia: Strings vazias. */
//     while ( !valido )
//     {
//         std::cout << msg; // Imprime a mensagem passada pelo Usuario.
//         std::getline(std::cin, linha);

//         int tam = linha.size(); // devolve a quantidade de bytes da string
//         valido = ( tam >= 1 && tam <= 9 );  // tam <= 9 pra garantir que o numero digitado caiba dentro de um int

//         for ( int i = 0; i < tam && valido; i++ )
//         {
//             if (!std::isdigit(static_cast<unsigned char>(linha[i])))    /* isDigit checa se um char é digito ou nao entre 0 - 9. */
//                 valido = false;                                         /* static_cast foi usado somente para deixar explicito a conversao */
//         }                                                               /* de um char ( linha[i] ) para um unsigned char, que é um caractere sem sinal */

//         if ( valido )
//         {
//             valor = 0;

//             for ( int i = 0; i < tam; i++ )
//             {
//                 valor = valor * 10 + (linha[i] - '0');   /* Caso todos caracteres sejam numeros, essa parte da função */ 
//             }                                            /* vai passar de caractere em caractere convertendo em numero*/
//         }                                                /* e depois em unidade, dezena, centena e assim por diante   */
//         else
//         {
//                 std::cout << "Digite apenas numeros." << std::endl; /* Mensagem de erro caso oq foi digitado tenha letras.*/
//         }

//     }

//     return valor; // Devolve o valor convertido
// }

/**
 * @brief Aguarda o usuário pressionar ENTER para continuar.
 *
 * Utiliza std::getline para consumir a entrada e aguardar
 * a interação do usuário antes de prosseguir com o programa.
 */
void Agenda::pausa()
{
    std::string lixo;                                   /* Essa função serve unicamente para esperar o usuario digitar ENTER,*/ 
    std::cout << "\nAperte ENTER para continuar...";    /* a string lixo pega tudo oq tiver dentro do buffer e evita         */ 
    std::getline(std::cin, lixo);                       /* comportamento indefinido no caso de buffer com lixo.              */ 

}