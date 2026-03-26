#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

struct Produto {
    int id;
    string nome;
    string categoria;
    double preco;
    int qtd;
};

vector<Produto> v;
int proximoId = 1;

void linha() {
    cout << "    =============================================\n";
}

void menu() {
    cout << "\n";
    linha();
    cout << "    |         SUPERMERCADO - ESTOQUE           |\n";
    linha();
    cout << "    | [1] - CADASTRAR PRODUTO                  |\n";
    cout << "    | [2] - LISTAR PRODUTOS                    |\n";
    cout << "    | [3] - BUSCAR POR NOME                    |\n";
    cout << "    | [4] - BUSCAR POR CATEGORIA               |\n";
    cout << "    | [5] - EDITAR PRODUTO                     |\n";
    cout << "    | [6] - REMOVER PRODUTO                    |\n";
    cout << "    | [7] - ENTRADA (COMPRA)                   |\n";
    cout << "    | [8] - SAIDA (VENDA)                      |\n";
    cout << "    | [9] - RELATORIO GERAL                    |\n";
    cout << "    | [0] - SAIR                               |\n";
    linha();
    cout << "    ESCOLHA UMA OPCAO: ";
}

void cadastrar() {
    Produto p;
    p.id = proximoId++;
    
    cout << "\n    --- CADASTRAR PRODUTO ---\n";
    cout << "    Nome: "; cin >> p.nome;
    cout << "    Categoria: "; cin >> p.categoria;
    cout << "    Preco (R$): "; cin >> p.preco;
    cout << "    Quantidade: "; cin >> p.qtd;
    
    v.push_back(p);
    cout << "\n    >>> PRODUTO CADASTRADO! ID: " << p.id << " <<<\n";
}

void listar() {
    cout << "\n    --- LISTA DE PRODUTOS ---\n";
    linha();
    cout << "    | ID   | NOME           | CATEGORIA    | QTD  | PRECO    |\n";
    linha();
    for (auto& p : v) {
        cout << "    | " << setw(4) << p.id 
             << " | " << setw(14) << p.nome 
             << " | " << setw(12) << p.categoria 
             << " | " << setw(4) << p.qtd 
             << " | R$" << fixed << setprecision(2) << p.preco << " |\n";
    }
    linha();
}

void buscarNome() {
    string nome;
    cout << "\n    --- BUSCAR POR NOME ---\n";
    cout << "    Nome: "; cin >> nome;
    for (auto& p : v) {
        if (p.nome == nome) {
            cout << "\n    ID: " << p.id << endl;
            cout << "    Nome: " << p.nome << endl;
            cout << "    Categoria: " << p.categoria << endl;
            cout << "    Preco: R$" << p.preco << endl;
            cout << "    Quantidade: " << p.qtd << endl;
            cout << "    Total: R$" << p.preco * p.qtd << endl;
        }
    }
}

void buscarCategoria() {
    string cat;
    cout << "\n    --- BUSCAR POR CATEGORIA ---\n";
    cout << "    Categoria: "; cin >> cat;
    for (auto& p : v) {
        if (p.categoria == cat) {
            cout << "    - " << p.nome << " | Qtd: " << p.qtd << " | R$" << p.preco << endl;
        }
    }
}

void editar() {
    int id;
    cout << "\n    --- EDITAR PRODUTO ---\n";
    cout << "    ID do produto: "; cin >> id;
    for (auto& p : v) {
        if (p.id == id) {
            cout << "    Novo nome: "; cin >> p.nome;
            cout << "    Nova categoria: "; cin >> p.categoria;
            cout << "    Novo preco: "; cin >> p.preco;
            cout << "    Nova quantidade: "; cin >> p.qtd;
            cout << "\n    >>> PRODUTO ATUALIZADO! <<<\n";
            return;
        }
    }
    cout << "    Produto nao encontrado!\n";
}

void remover() {
    int id;
    cout << "\n    --- REMOVER PRODUTO ---\n";
    cout << "    ID: "; cin >> id;
    for (int i = 0; i < v.size(); i++) {
        if (v[i].id == id) {
            v.erase(v.begin() + i);
            cout << "\n    >>> PRODUTO REMOVIDO! <<<\n";
            return;
        }
    }
    cout << "    Produto nao encontrado!\n";
}

void entrada() {
    int id, qtd;
    cout << "\n    --- ENTRADA (COMPRA) ---\n";
    cout << "    ID: "; cin >> id;
    cout << "    Quantidade: "; cin >> qtd;
    for (auto& p : v) {
        if (p.id == id) {
            p.qtd += qtd;
            cout << "\n    >>> ENTRADA REGISTRADA! <<<\n";
            return;
        }
    }
    cout << "    Produto nao encontrado!\n";
}

void saida() {
    int id, qtd;
    cout << "\n    --- SAIDA (VENDA) ---\n";
    cout << "    ID: "; cin >> id;
    cout << "    Quantidade: "; cin >> qtd;
    for (auto& p : v) {
        if (p.id == id) {
            if (p.qtd >= qtd) {
                p.qtd -= qtd;
                cout << "\n    >>> VENDA REGISTRADA! <<<\n";
            } else {
                cout << "\n    >>> ESTOQUE INSUFICIENTE! <<<\n";
            }
            return;
        }
    }
    cout << "    Produto nao encontrado!\n";
}

void relatorio() {
    int totalQtd = 0;
    double totalValor = 0;
    for (auto& p : v) {
        totalQtd += p.qtd;
        totalValor += p.preco * p.qtd;
    }
    
    cout << "\n    --- RELATORIO GERAL ---\n";
    linha();
    cout << "    Total de produtos: " << v.size() << endl;
    cout << "    Quantidade total em estoque: " << totalQtd << endl;
    cout << "    Valor total em estoque: R$" << fixed << setprecision(2) << totalValor << endl;
    linha();
}

int main() {
    int op;
    
    do {
        menu();
        cin >> op;
        
        switch(op) {
            case 1: cadastrar(); break;
            case 2: listar(); break;
            case 3: buscarNome(); break;
            case 4: buscarCategoria(); break;
            case 5: editar(); break;
            case 6: remover(); break;
            case 7: entrada(); break;
            case 8: saida(); break;
            case 9: relatorio(); break;
        }
    } while (op != 0);
    
    cout << "\n    >>> OBRIGADO! VOLTE SEMPRE! <<<\n";
    return 0;
}
