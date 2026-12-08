//Dependencias Necessarias

#include "Agenda.h"
#include "Pessoa.h"

#include <iostream>
#include <fstream>

#include <new>
#include <algorithm>
#include <string>

// Construtores 

Agenda::Agenda()
{

    for ( int i = 0; i < MAX_P_PESSOAS; i++ )
    {
        pessoas[i] = nullptr;
    }
}

Agenda::Agenda(int tamanho)
{

    for ( int i = 0; i < tamanho; i++ )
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
        std::cout << "1 - Carregar dados." << std::endl;
        std::cout << "2 - Cadastrar uma pessoa." << std::endl;
        std::cout << "3 - Listar pessoas cadastradas." << std::endl;
        std::cout << "4 - Listar aniversariantes do mês." << std::endl;
        std::cout << "5 - Pesquisar por nome." << std::endl;
        std::cout << "6 - Pesquisar por CPF." << std::endl;
        std::cout << "7 - Excluir pessoa pelo CPF." << std::endl;
        std::cout << "8 - Apagar todas as pessoas cadastradas." << std::endl;

        x = Pessoa::lerInteiro("\nOpção: ");
        

        switch(x)
        {
            case 0: Agenda::vetorParaArquivo( pessoas, "dados.txt"); break;
            case 1: Agenda::arquivoParaVetor( pessoas, "dados.txt"); break;
            case 2: Agenda::cadastraPessoa();        break;
            case 3: Agenda::listarPessoas();         break;
            case 4: Agenda::listarAniversariantes(); break;
            case 5: Agenda::pesquisaNome();          break;
            case 6: Agenda::pesquisaCPF();           break;
            case 7: Agenda::excluirPessoa_CPF();     break;
            case 8: Agenda::apagarTodasPessoas();    break;
            
            case 9: Agenda::pessoasCadastradas();    break; // debug
            case 10:Agenda::debug();                 break; // debug

            default: 
                std::cout <<"Valor diferente das opcoes [0,8] - " << x << "."<< std::endl;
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
    std::cout << "=-=-=-= Cadastro de pessoas. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS >= MAX_P_PESSOAS ) /*Impede que sejam criados mais pessoas doq o limite maximo definido*/
    {
        std::cout << std::endl;
        std::cout << "     Numero maximo de pessoas ja cadastrado." << std::endl; 
        pausa();
        return false;
    }


    std::cout << "[0] - Voltar ao menu anterior.\n[1] - Cadastrar Professor.\n[2] - Cadastrar Aluno." << std::endl;
    int tipo = lerTipo();           /* Pergunta se quer cadastrar um professor ou aluno. */
    if ( tipo == 0 ) return false;  /* 0 -  representa a opção de sair.                  */


    Pessoa *p = nullptr;

    if ( tipo == 1 )
    {   
        try 
            {
                p = new Professor();
            }
            catch ( const std::bad_alloc& e)
            {
                std::cout << "     Não foi possível alocar memória." << std::endl;
                return false;
            }
    }
    if ( tipo == 2 )
    {
        try 
            {
                p = new Aluno();
            }
            catch ( const std::bad_alloc& e)
            {
                std::cout << "     Não foi possível alocar memória." << std::endl;
                return false;
            }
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
        std::cout << "     Nenhuma pessoa cadastrada." << std::endl;
        pausa();
        return;
    }

    for ( int i = 0; i < TAM_PESSOAS; i++ )             
    {                                                       /* Essa função foi criada para ser usada exclusivamente nas funções   */                                           /* indice correspondente de cada pessoa.*/
            std::cout << "[" << i+1 << "] - ";            
            pessoas[i]->imprimeTipo(); std::cout << ": "; pessoas[i]->ImprimeNome();
    }

    for (int i = 0; i < TAM_PESSOAS; i++) {
            // pessoas[i] imprime o endereço do objeto Pessoa apontado
            std::cout << "Posicao [" << i << "] -> " << pessoas[i] << "\n";
        }

    pausa();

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
    std::cout << "=-=-=-= Listagem de pessoas. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS == 0 )
    {
        std::cout << "     Nenhuma pessoa cadastrada." << std::endl;
        return;
    }

    bool achou = false;             /*FLAG pra caso não tenha professores ou alunos cadastrados. */

    std::cout << "[0] - Voltar ao menu anterior.\n[1] - Listar Professores.\n[2] - Listar Alunos." << std::endl;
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
            std::cout << "     Nenhum professor cadastrado." << std::endl;
        }
        
        if ( tipo == TIPO_ALUNO )
        {
            std::cout << std::endl;
            std::cout << "     Nenhum aluno cadastrado." << std::endl;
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
    std::cout << "=-=-=-= Listagem de aniversariantes. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS == 0 )
    {
        std::cout << "     Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }


    std::cout << "[0] - Voltar ao menu anterior.\n[1] - Listar Professores Aniversariantes.\n[2] - Listar Alunos Aniversariantes." << std::endl;
    int tipo = lerTipo();
    int mes = -1;
    int contador = 0;    
    bool anivesariantes = false; /*FLAG criada para caso nao tenha aniversariantes cadastrados no mês pesquisado*/
    
    while ( mes < 1 || mes > 12 )
    {
        mes = Pessoa::lerInteiro("\nMes [1 - 12]: ");

        if ( mes < 1 || mes > 12 )
        {
            std::cout << std::endl;
            std::cout << "     Mes invalido.\n" << std::endl;
        }
    }


    if ( tipo == 1 ) std::cout << "\n\tProfessores Aniversariantes:" << std::endl;
    if ( tipo == 2 ) std::cout << "\n\tAlunos Aniversariantes:" << std::endl;

    for ( int i = 0; i < TAM_PESSOAS; i++)
    {
        if ( pessoas[i]->getNascimento().getMes() == mes && pessoas[i]->getTipo() == tipo )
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
        std::cout << "Não existem aniversariantes cadastrados nesse mês." << std::endl;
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
    std::cout << "=-=-=-= Pesquisa por nome. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS == 0 )
    {
        std::cout << "     Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    bool encontrado = false; /* FLAG para caso nao encontre pessoas cadastradas com esse nome.*/
    std::cout << "[0] - Voltar ao menu anterior.\n[1] - Pesquisar Professores por nome.\n[2] - Pesquisar Alunos por nome." << std::endl;
    int tipo = lerTipo();

    std::string nome;
    std::cout << "Entre com o nome completo: ";
    std::getline(std::cin, nome);

    if ( tipo == 1 ) std::cout << "\n\tProfessores:" << std::endl;
    if ( tipo == 2 ) std::cout << "\n\tAlunos:"      << std::endl;

    for ( int i = 0; i < TAM_PESSOAS; i++)
    {
        if ( pessoas[i]->getNome() == nome && pessoas[i]->getTipo() == tipo )
        {
            pessoas[i]->ImprimePessoa();
            encontrado = true;
        } 
    }

    if ( !encontrado )
    {
        std::cout << std::endl;
        std::cout << "     Não existem pessoas cadastradas com esse nome." << std::endl;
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
    std::cout << "=-=-=-= Pesquisa por CPF. =-=-=-=\n" << std::endl;

    if ( TAM_PESSOAS == 0 )
    {
        std::cout << "     Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    bool encontrado = false; /* FLAG usada para caso nao tenha pessoas cadastradas com esse CPF */

    std::string CPF;
    std::string CPF_FORMATADO;

    std::cout << "[0] - Voltar ao menu anterior.\n[1] - Pesquisar Professores por nome.\n[2] - Pesquisar Alunos por nome." << std::endl;
    int tipo = lerTipo();

    std::cout << "CPF: ";
    std::getline(std::cin, CPF);

    if (!Pessoa::formataCPF(CPF, CPF_FORMATADO))
    {
        return false;
    }

    if ( tipo == 1 ) std::cout << "\n\tProfessores:" << std::endl;
    if ( tipo == 2 ) std::cout << "\n\tAlunos:"      << std::endl;

    for ( int i = 0; i < TAM_PESSOAS; i++)
    {

        if ( pessoas[i]->getCPF() == CPF_FORMATADO && pessoas[i]->getTipo() == tipo )
        {
            pessoas[i]->ImprimePessoa();
            encontrado = true;
        } 
    }


    if (!encontrado)
    {
        std::cout << "\n\tNenhuma pessoa cadastrada com esse CPF." << std::endl;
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
bool Agenda::excluirPessoa_CPF()
{
    std::cout << std::endl;
    std::cout << "=-=-=-= Excluir uma pessoa. =-=-=-=\n" << std::endl;
    
    if ( TAM_PESSOAS == 0 )
    {
        std::cout << "     Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    std::string CPF;
    std::string CPF_FORMATADO;

    std::cout << "[0] - Voltar ao menu anterior.\n[1] - Excluir Professores pelo CPF.\n[2] - Excluir Alunos pelo CPF." << std::endl;
    int tipo = lerTipo();

    if ( tipo == 0 )
    {
        return false;
    }

    if ( tipo == 1 && Professor::quantidade_Professores < 1 )
    {
        std::cout << "     Nenhuma professor cadastrado." << std::endl;
        return false;
    }
    if ( tipo == 2 && Professor::quantidade_Professores < 1 )
    {
        std::cout << "     Nenhum aluno cadastrado." << std::endl;
        return false;
    }

    std::cout << "CPF: ";
    std::getline(std::cin, CPF);

    if (!Pessoa::formataCPF(CPF, CPF_FORMATADO)) return false;

    for ( int i = 0; i < TAM_PESSOAS; i++ )
    {
        if ( pessoas[i]->getTipo() == tipo && 
             pessoas[i]->getCPF() == CPF_FORMATADO)
        {
            delete pessoas[i];
            
            // Desloca os elementos seguintes para a esquerda
            for (int j = i; j < TAM_PESSOAS - 1; j++)
            {
                pessoas[j] = pessoas[j + 1];
            }

            TAM_PESSOAS--;

            // Limpa a última posição
            pessoas[TAM_PESSOAS] = nullptr;

            std::cout << "\n\tPessoa excluída com sucesso." << std::endl;
            pausa();

            return true;

        }
        
    }

    std::cout << "\n     Pessoa não encontrada." << std::endl;
    pausa();
    
    return false;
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
    std::cout << "=-=-=-= Limpar a agenda. =-=-=-=\n" << std::endl;
    
    if ( TAM_PESSOAS == 0 )
    {
        std::cout << "\n     Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }
    
    std::cout << "[0] - Voltar ao menu anterior.\n[1] - Excluir todos Professores.\n[2] - Excluir todos Alunos." << std::endl;

    int tipo = lerTipo();
    if ( tipo == 0 ) return false;

    if ( tipo == 1 && Professor::quantidade_Professores < 1 )
    {
        std::cout << "\n     Nenhum professor cadastrado." << std::endl;
        pausa();
        return false;
    }
    if ( tipo == 2 && Aluno::quantidade_Alunos < 1 )
    {
        std::cout << "\n     Nenhum aluno cadastrado." << std::endl;
        pausa();
        return false;
    }

    int novaQuantidade = 0;

    for ( int i = 0; i < TAM_PESSOAS; i++)
    {
        if ( pessoas[i]->getTipo() == tipo )
        {
            delete pessoas[i];
        }
        else
        {
            pessoas[novaQuantidade] = pessoas[i];
            novaQuantidade++;
        }
    }

    // Limpa as posições que sobraram
    for (int i = novaQuantidade; i < TAM_PESSOAS; i++)
    {
        pessoas[i] = nullptr;
    }
    
    TAM_PESSOAS = novaQuantidade;

    std::cout << std::endl;
    if ( TAM_PESSOAS > 0 )  std::cout << "\tPessoas excluidas com sucesso." << std::endl;
    if ( TAM_PESSOAS == 0 ) std::cout << "\tAgenda limpa com sucesso."      << std::endl;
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

/**
 * @brief Aguarda o usuário pressionar ENTER para continuar.
 *
 * Utiliza std::getline para consumir a entrada e aguardar
 * a interação do usuário antes de prosseguir com o programa.
 */
void Agenda::pausa(const std::string &msg)
{
    std::string lixo;                                   /* Essa função serve unicamente para esperar o usuario digitar ENTER,*/ 
    std::cout << msg << std::endl;    /* a string lixo pega tudo oq tiver dentro do buffer e evita         */ 
    std::getline(std::cin, lixo);                       /* comportamento indefinido no caso de buffer com lixo.              */ 

}

/*  GRAVAÇÃO DOS DADOS DO VETOR DENTRO DO ARQUIVO PARA CONTINUIDADE  */

/**
 * @brief Carrega os dados de um arquivo para o vetor de pessoas.
 *
 * Lê os registros armazenados em um arquivo, identifica o tipo de cada
 * pessoa (Professor ou Aluno), instancia o objeto correspondente e
 * armazena seu endereço no vetor de pessoas.
 *
 * Verifica a capacidade disponível no vetor antes de realizar a importação
 * e valida os dados lidos durante o processamento.
 *
 * @param pessoas Vetor de ponteiros para objetos da classe Pessoa.
 * @param fileName Nome do arquivo que contém os dados a serem importados.
 *
 * @return true se a importação for realizada sem erros.
 * @return false se ocorrer algum erro na abertura, leitura ou validação
 *         dos dados, ou se o usuário cancelar a operação.
 */
bool Agenda::arquivoParaVetor(Pessoa * pessoas[], std::string fileName)
{
    std::cout << std::endl;
    std::cout << "=-=-=-= Carregar Arquivo. =-=-=-=\n" << std::endl;

    std::ifstream arquivo(fileName);

    if (!arquivo.is_open())
    {
        std::cout << "     Erro ao abrir o arquivo." << std::endl;
        pausa();
        return false;
    }

    int controle = 0;

    if (!(arquivo >> controle) || controle < 1)
    {
        std::cout << "     Erro: Arquivo sem dados ou inválido." << std::endl;
        pausa();
        return false;
    }

    arquivo.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    int disponiveis = MAX_P_PESSOAS - TAM_PESSOAS;
    int quantidadeImportar = std::min(controle, disponiveis);

    if (quantidadeImportar == 0)
    {
        std::cout << "     Agenda atingiu sua capacidade máxima." << std::endl;
        pausa();
        return false;
    }

    if (quantidadeImportar < controle)
    {
        std::cout << "\t\t\t!!! AVISO !!!\n"
                  << "Você está tentando importar mais pessoas que o sistema comporta.\n"
                  << "Alguns dados não serão importados.\n" << std::endl;

        int opcao = Pessoa::lerInteiro(
            "\tDeseja continuar?\n\n"
            "[0] - Retornar\n"
            "[1] - Continuar\n\n"
            "Opção: "
        );

        if (opcao == 0)
            return false;
    }

    bool valido = true;
    int importadas = 0;

    std::string tipo_str, nome_str, CPF_str;
    std::string nascimento_str, matricula_str, titulacao_str;

    char nascimentoFormatado[30];
    Data dataNascimento;

    while (valido && importadas < quantidadeImportar)
    {
        if (!getline(arquivo, tipo_str, ';'))
            valido = false;

        if (valido)
        {
            if (!getline(arquivo, nome_str, ';') ||
                !getline(arquivo, CPF_str, ';') ||
                !getline(arquivo, nascimento_str, ';'))
            {
                valido = false;
            }
        }

        if (valido && tipo_str != "1" && tipo_str != "2")
            valido = false;

        if (valido)
        {
            if (!dataNascimento.formataData(
                    nascimento_str.c_str(), nascimentoFormatado) ||
                !dataNascimento.textToNum(nascimentoFormatado))
            {
                valido = false;
            }
        }

        Pessoa *p = nullptr;

        if (valido && tipo_str == "1")
        {
            if (!getline(arquivo, titulacao_str, '\n'))
                valido = false;

            if (valido)
            {
                Professor *professor = new Professor();

                professor->setNome(nome_str);
                professor->setCPF(CPF_str);
                professor->setNascimento(
                    dataNascimento.getDia(),
                    dataNascimento.getMes(),
                    dataNascimento.getAno()
                );
                professor->setTitulacao(titulacao_str);

                p = professor;
            }
        }
        else if (valido && tipo_str == "2")
        {
            if (!getline(arquivo, matricula_str, '\n'))
                valido = false;

            if (valido)
            {
                Aluno *aluno = new Aluno();

                aluno->setNome(nome_str);
                aluno->setCPF(CPF_str);
                aluno->setNascimento(
                    dataNascimento.getDia(),
                    dataNascimento.getMes(),
                    dataNascimento.getAno()
                );
                aluno->setMatricula(matricula_str);

                p = aluno;
            }
        }

        if (valido)
        {
            pessoas[TAM_PESSOAS + importadas] = p;
            importadas++;
        }
    }

    TAM_PESSOAS += importadas;

    if (valido)
    {
        std::cout << "\t\nDados carregados com sucesso!" << std::endl;
    }
    else
    {
        std::cout << "\tErro ao ler um registro do arquivo."
                  << "\n\tForam importadas " << importadas << " pessoas."
                  << std::endl;
    }

    pausa();
    arquivo.close();

    return valido;
}


/**
 * @brief Grava os dados das pessoas cadastradas em um arquivo.
 *
 * Percorre o vetor de pessoas, identifica o tipo de cada objeto e grava
 * seus respectivos atributos no arquivo, utilizando ponto e vírgula
 * como separador entre os campos.
 *
 * @param pessoas Vetor de ponteiros para objetos da classe Pessoa.
 * @param fileName Nome do arquivo em que os dados serão armazenados.
 */
void Agenda::vetorParaArquivo(Pessoa * pessoas[], std::string fileName)
{
    std::ofstream arquivo (fileName);

    if (!arquivo.is_open())
    {
        std::cout << "     Error: Não foi possivel abrir o arquivo." << std::endl;
        return;
    }

    arquivo << TAM_PESSOAS << "\n";
    
    /* Gravação dos dados de Aluno dentro do arquivo:
    *  O while vai percorrer cada indice do vetor gravando no arquivo todos os dados dos alunos
    *  separando cada dado por um ; pra facilitar na hora da leitura dos dados.
    *  O mesmo metodo vai ser usado na gravação de dados dos prefessores.                       */ 

    int i = 0;
    bool valido = true;
    while ( valido && i < TAM_PESSOAS )
    {
        if ( pessoas[i]->getTipo() == TIPO_ALUNO  )
        {
            Aluno * aluno = dynamic_cast<Aluno*>(pessoas[i]);  /* Converte o vetor no indice 'i' de Pessoas* para Aluno*
                                                                * para poder acessar os atributos da classe Aluno ( convertido uma instancia de pessoa pra aluno) */
        
            if ( aluno != nullptr )
            {
                /*
                        *   No caso da conversão dar errado, ele sai do programa pra evitar comportamento 
                        *   indefinido ao tentar acessar os metodos de aluno.
                        * 
                        *   Nessa primeira parte ele imprime no arquivo todos os atributos de pessoa ( Nome, CPF, Nascimento )
                        *   Logo abaixo ele acessa aluno no indice 'i' de pessoa e pega a matricula
                */

                arquivo << pessoas[i]->getTipo()                     << ";"
                        << pessoas[i]->getNome()                     << ";" 
                        << pessoas[i]->getCPF()                      << ";" 
                        << pessoas[i]->getNascimento().getDia()      << "/"
                        << pessoas[i]->getNascimento().getMes()      << "/"
                        << pessoas[i]->getNascimento().getAno()      << ";";
                arquivo << aluno->getMatricula()                     << "\n";
            }
            else
            {
                std::cout << "Erro ao gravar os dados." << std::endl;
                valido = false;
            }
                    
        }

        if ( pessoas[i]->getTipo() == TIPO_PROFESSOR )
        {
            Professor * professor = dynamic_cast<Professor*>(pessoas[i]); /* Converte o vetor no indice 'i' de *Pessoas para *Professor
                                                                           * para poder acessar os atributos da classe professor (convertido uma instancia de pessoa pra Professor)*/
            if ( professor != nullptr )
            {
                /*
                        *   No caso da conversão dar errado, ele sai do programa pra evitar comportamento 
                        *   indefinido ao tentar acessar os metodos de aluno.
                        * 
                        *   Nessa primeira parte ele imprime no arquivo todos os atributos de pessoa ( Nome, CPF, Nascimento )
                        *   Logo abaixo ele acessa aluno no indice 'i' de pessoa e pega a titulação
                */

                arquivo << pessoas[i]->getTipo()                     << ";"
                        << pessoas[i]->getNome()                     << ";" 
                        << pessoas[i]->getCPF()                      << ";" 
                        << pessoas[i]->getNascimento().getDia()      << "/"
                        << pessoas[i]->getNascimento().getMes()      << "/"
                        << pessoas[i]->getNascimento().getAno()      << ";";
                arquivo << professor->getTitulacao()                 << "\n";
            }
            else
            {
                valido = false;
                std::cout << "Erro ao gravar os dados." << std::endl;
            }

        }
        i++;
    }

    if ( valido )
    {
        std::cout << "\tDados gravados com sucesso." << std::endl;
    }
    else
    {
        std::cout << "\tErro ao gravar os dados." << std::endl;
    }

} // end função

/**
 * @brief Libera a memória alocada pelos objetos armazenados no vetor.
 *
 * Percorre todas as posições do vetor, verifica se existem objetos
 * alocados e libera a memória utilizando delete. Após a liberação,
 * atribui nullptr às posições correspondentes.
 *
 * @param pessoas Vetor de ponteiros para objetos da classe Pessoa.
 */
void Agenda::liberarVetor(Pessoa * pessoas[])
{
    for ( int i = 0; i < MAX_P_PESSOAS; i++)
    {
        if (pessoas[i] != nullptr )
        {
            delete pessoas[i];
            pessoas[i] = nullptr;
        }
    }
}

/**
 * @brief Libera a memória dos objetos a partir de um índice específico.
 *
 * Percorre o vetor a partir do índice informado até sua última posição,
 * liberando a memória dos objetos existentes e atribuindo nullptr
 * às posições liberadas.
 *
 * @param pessoas Vetor de ponteiros para objetos da classe Pessoa.
 * @param indice Índice inicial a partir do qual a memória será liberada.
 */
void Agenda::liberarVetor(Pessoa * pessoas[], int indice)
{
    for ( int i = indice; i < MAX_P_PESSOAS; i++)
    {
        if (pessoas[i] != nullptr )
        {
            delete pessoas[i];
            pessoas[i] = nullptr;
        }
    }
}

/**
 * @brief Exibe informações internas da agenda para depuração.
 *
 * Apresenta o tamanho lógico atual do vetor e a quantidade de instâncias
 * existentes das classes Aluno e Professor.
 *
 * Aguarda a interação do usuário após exibir as informações.
 */
void Agenda::debug()
{
    std::cout << "Tamanho logico do vetor [TAM_PESSOAS]: " << TAM_PESSOAS << std::endl;
    std::cout << "Quantidade de instancias [Aluno]: " << Aluno::quantidade_Alunos << std::endl;
    std::cout << "Quantidade de instancias [Professor]: " << Professor::quantidade_Professores << std::endl;
    std::cout << std::endl;
    pausa();
}