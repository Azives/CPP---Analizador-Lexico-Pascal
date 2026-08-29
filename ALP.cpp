#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include <fstream>
#include <limits>
#include <cstdlib>
#include <iomanip>

using namespace std;

struct cord
{
    int Linha;
    string Palavra;
    string Tipo;
};

bool VVariavel(const string &palavra)
{
    bool ret;
    if (!palavra.empty() && all_of(palavra.begin(), palavra.end(), ::isalpha))
    {
        ret = true;
    }
    else
    {
        ret = false;
    }
    return ret;
}

bool VNumero(const string &palavra)
{
    bool ret;
    if (!palavra.empty() && all_of(palavra.begin(), palavra.end(), ::isdigit))
    {
        ret = true;
    }
    else
    {
        ret = false;
    }
    return ret;
}

bool VFloat(const string &palavra)
{
    bool ret;
    int qtp = 0;
    if (!VNumero(palavra))
    {
        for (int i = 0; i < palavra.size(); i++)
        {
            if (::isdigit(palavra[i]) || palavra[i] == '.')
            {
                if (palavra[i] == '.')
                {
                    qtp++;
                }
            }
            else
            {
                ret = false;
            }
        }
        if (qtp != 1)
        {
            ret = false;
        }
        else
        {
            ret = true;
        }
    }
    return ret;
}

string Classe(string palavra)
{
    string ret = "ERRO";

    if (palavra == "+" || palavra == "-" || palavra == "/" || palavra == "%" || palavra == "<" || 
        palavra == ">" || palavra == "<>" || palavra == "<=" || palavra == ">=" || palavra == "*" || 
        palavra == "@" || palavra == "^")
    {
        ret = "SIMBOLO";
    }

    else if (palavra == ";" || palavra == ":" || palavra == "," || palavra == "." || palavra == ".." || 
            palavra == "'" || palavra == "(" || palavra == ")" || palavra == "[" || palavra == "]" || 
            palavra == "{" || palavra == "}" || palavra == "(*" || palavra == "*)" || palavra == "//")
    {
        ret = "PONTUACAO";
    }

    else if (palavra == "and" || palavra == "array" || palavra == "begin" || palavra == "case" ||
             palavra == "const" || palavra == "div" || palavra == "do" || palavra == "downto" ||
             palavra == "else" || palavra == "end" || palavra == "file" || palavra == "for" ||
             palavra == "function" || palavra == "goto" || palavra == "if" || palavra == "in" ||
             palavra == "label" || palavra == "mod" || palavra == "nil" || palavra == "not" ||
             palavra == "of" || palavra == "or" || palavra == "packed" || palavra == "procedure" ||
             palavra == "program" || palavra == "record" || palavra == "repeat" || palavra == "set" ||
             palavra == "then" || palavra == "to" || palavra == "type" || palavra == "until" ||
             palavra == "var" || palavra == "while" || palavra == "with" || palavra == "xor")
    {
        ret = "RESERVADA";
    }

    else if (VNumero(palavra) || VFloat(palavra))
    {
        ret = "NUMERO";
    }

    else if (palavra == ":=")
    {
        ret = "ATRIBUICAO";
    }

    else if (VVariavel(palavra))
    {
        ret = "VARIAVEL";
    }

    return ret;
}

void AClasse(vector<cord> &vet)
{
    for (int i = 0; i < vet.size(); i++)
    {

        vet[i].Tipo = Classe(vet[i].Palavra);
    }
}

void Llinha(vector<cord> &vet, ifstream &arq, bool ARQV)
{
    string aux, tipo;
    string LinhaP = "";
    int LinhaN = 1, i = 0;

    while (LinhaP != "#")
    {
        if(ARQV)
        {
            getline(arq, LinhaP);
        }
        else
        {
            getline(cin, LinhaP);
        }

        if (LinhaP != "#")
        {
            i = 0;
            while (LinhaP[i] != '\0')
            {
                aux = "";
                while (LinhaP[i] != ' ' && LinhaP[i] != '\0')
                {
                    aux += LinhaP[i];
                    i++;
                }
                if (!aux.empty())
                {
                    vet.push_back({LinhaN, aux, tipo});
                }
                if (LinhaP[i] == ' ')
                    i++;
            }
            LinhaN++;
        }
    }
}

void Imprimir(const vector<cord> &vet)
{
    cout << left
         << setw(20) << "PALAVRA"
         << setw(10) << "LINHA"
         << setw(15) << "TIPO" << endl;

    cout << string(45, '-') << endl;

    for (size_t i = 0; i < vet.size(); i++)
    {
        cout << left
             << setw(20) << vet[i].Palavra
             << setw(10) << vet[i].Linha
             << setw(15) << vet[i].Tipo << endl;
    }
}

void LTela()
{
#if defined(_WIN32) || defined(_WIN64)
    system("cls");
#else
    system("clear");
#endif
}

int main()
{
    vector<cord> vet;
    string EsqArq;
    
    cin >> EsqArq;
    EsqArq += ".txt";
    cout << EsqArq;
    ifstream arq(EsqArq);
    if(arq.is_open())
    {
    LTela();

    Llinha(vet, arq,true);
    cout << endl;
    AClasse(vet);
    Imprimir(vet);
    arq.close();

    cin.ignore(1000, '\n');
    cin.get();
    }
    return 0;
    
}
