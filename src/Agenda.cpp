
#include "Agenda.h"
#include "Pessoa.h"
#include <limits>

//Dependencias Necessarias

#include <iostream>
#include <string>

// Construtores 

Agenda::Agenda()
{

    for ( int i = 0; i < quantidadeDePessoas; i++ )
    {
        pessoas[i] = nullptr;
    }
}


Agenda::~Agenda()
{
    for (int i = 0; i < quantidadeDePessoas; i++)
    {
        delete pessoas[i];
    }
}


// Funções da Classe

void Agenda::menu()
{
    

   int x;
    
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

        
        std::cout<< "\nOpção: ";
        std::cin >> x;
        std::cout << std::endl;

        std::cin.ignore(1000, '\n');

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

    }while ( x != 0 );
    
}


bool Agenda::cadastraPessoa()
{

    std::cout << "\t=-=-=-= Cadastro de pessoas. =-=-=-=\n" << std::endl;

    if ( quantidadeDePessoas >= MAX_P_PESSOAS )
    {
        std::cout << "Numero maximo de pessoas ja cadastrado." << std::endl; 
        return false;
    }


    int tipo = lerTipo();
    if ( tipo == 0 ) return false; 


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

    pessoas[quantidadeDePessoas] = p;
    quantidadeDePessoas++;
    return true;
}

void Agenda::pessoasCadastradas()
{

    if ( quantidadeDePessoas == 0 )
    {
        std::cout << "Nenhuma pessoa cadastrada." << std::endl;
        return;
    }

    for ( int i = 0; i < quantidadeDePessoas; i++ )
    {
        printf("[%d] - ", i+1);
        pessoas[i]->ImprimeNome();
    }

    std::cout << std::endl;


}

void Agenda::listarPessoas()
{

    std::cout << "\t=-=-=-= Listagem de pessoas. =-=-=-=\n" << std::endl;

    if ( quantidadeDePessoas == 0 )
    {
        std::cout << "Nenhuma pessoa cadastrada." << std::endl;
        return;
    }

    int tipo = Agenda::lerTipo();
    bool achou = false;

    if ( tipo == 0 )
    {
        return;
    }

    if ( tipo == TIPO_PROFESSOR )
    {
        std::cout << "\n\tProfessores: " << std::endl;
    }
    if ( tipo == TIPO_ALUNO )
    {
        std::cout << "\n\tAlunos: " << std::endl;
    }

    for ( int i = 0; i < quantidadeDePessoas; i++)
    {
        if ( pessoas[i]->getTipo() == tipo )
        {
            pessoas[i]->ImprimePessoa();
            achou = true;
        }
    }

    if ( !achou )
    {
        if ( tipo == TIPO_PROFESSOR )
        {
            std::cout << "\nNenhum professor cadastrado." << std::endl;
        }
        
        if ( tipo == TIPO_ALUNO )
        {
            std::cout << "\nNenhum aluno cadastrado." << std::endl;
        }
    }

    std::cout << "\nAperte ENTER para terminar...";
    getchar();
}

bool Agenda::listarAniversariantes()
{
    std::cout << "\t=-=-=-= Listagem de aniversariantes. =-=-=-=\n" << std::endl;

    if ( quantidadeDePessoas == 0 )
    {
        std::cout << "Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    int mes = 0;    
    bool valido = false;

    while (!valido)
    {
        std::cout << "Mes [1-12]: ";

        if (std::cin >> mes && mes >= 1 && mes <= 12)
        {
            valido = true;
        }
        else
        {
            std::cout << "Entrada invalida." << std::endl;
            std::cin.clear();                  // 1) tira o cin do estado de erro
            std::cin.ignore(1000, '\n');       // 2) descarta o que sobrou na linha
        }
    }

    std::cin.ignore(1000, '\n');

    bool anivesariantes = false;
    for ( int i = 0; i < quantidadeDePessoas; i++)
    {
        if ( pessoas[i]->getNascimento().getMes() == mes )
        {
            pessoas[i]->ImprimePessoa();
            anivesariantes = true;
        } 
    }

    if ( !anivesariantes )
    {
        std::cout << "\nNão existem aniversariantes cadastrados nesse mês\n" << std::endl;
    }
   
    std::cout << "\nAperte ENTER para terminar...";
    getchar();

    return anivesariantes;
}

 bool Agenda::pesquisaNome()
 {

    std::cout << "\t=-=-=-= Pesquisa por nome. =-=-=-=\n" << std::endl;

    if ( quantidadeDePessoas == 0 )
    {
        std::cout << "Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    bool encontrado = false;
    std::string nome;
    std::cout << "Nome: ";
    std::getline(std::cin, nome);

    for ( int i = 0; i < quantidadeDePessoas; i++)
    {
        if ( pessoas[i]->getNome() == nome )
        {
            pessoas[i]->ImprimePessoa();
            encontrado = true;
        } 
    }

    if ( !encontrado )
    {
        std::cout << "\nNão existem pessoas cadastradas com esse nome." << std::endl;
    }
   
    std::cout << "\nAperte ENTER para terminar...";
    getchar();
    return encontrado;

 }

 bool Agenda::pesquisaCPF()
 {

    std::cout << "\t=-=-=-= Pesquisa por CPF. =-=-=-=\n" << std::endl;

    if ( quantidadeDePessoas == 0 )
    {
        std::cout << "Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    bool encontrado = false;
    std::string CPF;
    std::string CPF_FORMATADO;

    std::cout << "CPF: ";
    std::getline(std::cin, CPF);

    if (!Pessoa::formataCPF(CPF, CPF_FORMATADO))
    {
        std::cout << "CPF invalido.\n" << std::endl;
        return false;
    }

    for ( int i = 0; i < quantidadeDePessoas; i++)
    {

        if ( pessoas[i]->getCPF() == CPF_FORMATADO )
        {
            pessoas[i]->ImprimePessoa();
            encontrado = true;
        } 
    }

    std::cout << "\nAperte ENTER para terminar...";
    getchar();
    return encontrado;

 }

bool Agenda::excluirPessoa()
{
    std::cout << "\t=-=-=-= Excluir uma pessoa. =-=-=-=\n" << std::endl;
    
    if ( quantidadeDePessoas == 0 )
    {
        std::cout << "Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    pessoasCadastradas();

    int indice = 0;
    std::cout << "Qual pessoa voce deseja excluir? ";

    if ( scanf("%d", &indice) != 1 )
    {
        std::cout << "Valor invalido." << std::endl;
        return false;
    }

    if ( indice > quantidadeDePessoas || indice < 1 )
    {
        std::cout << "Indice invalido." << std::endl;
        return false;
    }

    
    delete pessoas[indice-1];

    for ( int i = indice - 1; i < quantidadeDePessoas; i++ )
    {
        pessoas[i] = pessoas[i+1];
    }

    pessoas[quantidadeDePessoas] = nullptr;
    quantidadeDePessoas--;

    std::cout << "Excluido com sucesso." << std::endl;

    std::cin.ignore(1000, '\n');
    std::cout << "Aperte ENTER para terminar...";
    getchar();
    
    return true;
}

bool Agenda::apagarTodasPessoas()
{

    std::cout << "\t=-=-=-= Excluir uma pessoa. =-=-=-=\n" << std::endl;
    
    if ( quantidadeDePessoas == 0 )
    {
        std::cout << "Nenhuma pessoa cadastrada." << std::endl;
        return false;
    }

    pessoasCadastradas();
    
    int x;

    do 
    {
        std::cout << "Tem certeza que deseja excluir todas pessoas?\n" << std::endl;
        std::cout << "[1] - Sim\n[2] - Não\n\nOpcao: ";

        std::cin >> x;

        if ( x < 1 || x > 2 )
        {
            std::cout << "Opção invalida.\n" << std::endl;
        }

    } while ( x < 1 || x > 2 );
    
    if ( x == 2 )
    {
        return false;
    }

    for ( int i = 0; i < quantidadeDePessoas; i++ )
    {
        delete pessoas[i];
        pessoas[i] = nullptr;
        quantidadeDePessoas--;
    }

    return true;

}


// Função complementar


int Agenda::lerTipo()
{
    int tipo = -1;
    bool valido = false;

    do 
    {
        printf("[1] - Professor.\n");
        printf("[2] - Aluno.\n");
        printf("\n[0] - Sair.\n");

        std::cout << "\nTipo: ";

        if ( std::cin >> tipo )
        {
            if ( tipo == TIPO_ALUNO || tipo == TIPO_PROFESSOR || tipo == 0 )
            {
                valido = true;
            }
        }
        else
        {
            std::cin.clear();
        }

        std::cin.ignore(1000, '\n'); // limpa o buffer depois do cin.

        if ( !valido )
        {
            std::cout << "\nOpção invalida\nEntre com 1, 2 ou 0.\n\n";
        }

    } while(!valido);


    return tipo;
}
