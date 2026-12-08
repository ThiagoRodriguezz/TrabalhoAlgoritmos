#ifndef DATA_H
#define DATA_H

// Dependencias

#include <string>

// Definição da Classe

class Data
{
    private:

        int dia;
        int mes;
        int ano;
    
    public:

        // construtor
        
        Data();
        Data( int dia, int mes, int ano );
        
        // destrutor

        ~Data();
        
        // setters

        bool setDia  (int n);
        bool setMes  (int n);
        bool setAno  (int n);
        bool setData (int dia, int mes, int ano);
        
        // getters

        int getDia() const; /* Const pois nenhum atributo é alterado, por boas praticas. */
        int getMes() const; /* Const pois nenhum atributo é alterado, por boas praticas. */
        int getAno() const; /* Const pois nenhum atributo é alterado, por boas praticas. */
        

        // Funções da classe

        bool        checkMes(int mes);

        bool        dataValida();
        bool        dataValida( int dia, int mes, int ano );
        bool        dataEstaDefinida() const; /* Const pois nenhum atributo é alterado, por boas praticas. */

        std::string mesExtenso();

        static int      diaMes( int mes, int ano ); /* do tipo static int pois ela nao depende de nenhum atributo da classe, apenas parametros */

        void       escreveData();
        bool       imprimeData();

        // Funções complementares

        static bool   eBisexto( int ano );  /* do tipo static bool pois ela nao depende de nenhum atributo da classe, apenas parametros */
        static bool  formataData( const char texto[], char formatado[] ); /* char texto[] é const para deixar claro de que ele nao é alterado pela função. */ 
        bool         textToNum( const char data[] ); /* char data[] é const para deixar claro de que ela nao é alterada pela função. */

};

#endif