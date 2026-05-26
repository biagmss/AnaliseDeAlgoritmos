#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <stdexcept>

struct Aresta {
    std::string destino;
    int peso;

    Aresta(const std::string& d, int p = 0) : destino(d), peso(p) {}

    // Ordenação lexicográfica pelo destino (auxilia na BFS/DFS determinísticas)
    bool operator<(const Aresta& outro) const {
        return destino < outro.destino;
    }
};

/*
 * Grafo representado por lista de adjacência.
 * Suporta grafos dirigidos e não-dirigidos.
 */
class Grafo {
public:
    // std::map garante que os vértices fiquem sempre em ordem lexicográfica na iteração
    std::map<std::string, std::vector<Aresta>> adj;
    bool dirigido;

    explicit Grafo(bool dir = false) : dirigido(dir) {}

    // Adiciona vértice (caso ainda não exista)
    void adicionarVertice(const std::string& v) {
        if (adj.find(v) == adj.end()) {
            adj[v] = std::vector<Aresta>();
        }
    }

    // Adiciona aresta; se não-dirigido, adiciona nos dois sentidos
    void adicionarAresta(const std::string& u, const std::string& v, int peso = 0) {
        adicionarVertice(u);
        adicionarVertice(v);
        adj[u].emplace_back(v, peso);
        if (!dirigido) {
            adj[v].emplace_back(u, peso);
        }
    }

    /*
     * Ordena as listas de adjacência em ordem lexicográfica.
     * Chamado após a leitura completa do arquivo para garantir
     * visitação determinística nos algoritmos de busca.
     */
    void ordenarAdjacencias() {
        for (auto& par : adj) {
            std::sort(par.second.begin(), par.second.end());
        }
    }

    // Exibe a lista de adjacência (para depuração e atendimento ao critério 1)
    void exibir() const {
        for (const auto& par : adj) {
            std::cout << "  " << par.first << " -> ";
            for (const auto& a : par.second) {
                std::cout << a.destino;
                if (a.peso != 0) std::cout << "(" << a.peso << ")";
                std::cout << " ";
            }
            std::cout << "\n";
        }
    }
};

// ============================================================
// Funções de leitura dos arquivos
// ============================================================

/*
 * Lê um arquivo de grafo não-ponderado (G1 e G2).
 * Formato de cada linha: "origem;destino;"
 */
Grafo lerGrafoSimples(const std::string& nomeArquivo, bool dirigido) {
    Grafo g(dirigido);
    std::ifstream arquivo(nomeArquivo);

    if (!arquivo.is_open()) {
        throw std::runtime_error("Erro: nao foi possivel abrir o arquivo '" + nomeArquivo + "'.");
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (linha.empty()) continue;

        // Limpa caracteres de controle de quebra de linha comuns (\r)
        linha.erase(std::remove(linha.begin(), linha.end(), '\r'), linha.end());
        linha.erase(std::remove(linha.begin(), linha.end(), ' '),  linha.end());

        if (linha.empty()) continue;

        std::stringstream ss(linha);
        std::string origem, destino;

        if (std::getline(ss, origem, ';') && std::getline(ss, destino, ';')) {
            if (!origem.empty() && !destino.empty()) {
                g.adicionarAresta(origem, destino);
            }
        }
    }

    arquivo.close();
    g.ordenarAdjacencias();
    return g;
}

/*
 * Lê um arquivo de grafo ponderado (G3).
 * Formato de cada linha: "origem;destino;peso;"
 */
Grafo lerGrafoPonderado(const std::string& nomeArquivo) {
    Grafo g(false); // G3 é não-dirigido
    std::ifstream arquivo(nomeArquivo);

    if (!arquivo.is_open()) {
        throw std::runtime_error("Erro: nao foi possivel abrir o arquivo '" + nomeArquivo + "'.");
    }

    std::string linha;
    while (std::getline(arquivo, linha)) {
        if (linha.empty()) continue;

        linha.erase(std::remove(linha.begin(), linha.end(), '\r'), linha.end());
        linha.erase(std::remove(linha.begin(), linha.end(), ' '),  linha.end());

        if (linha.empty()) continue;

        std::stringstream ss(linha);
        std::string origem, destino, pesStr;

        if (std::getline(ss, origem, ';') && std::getline(ss, destino, ';') && std::getline(ss, pesStr, ';')) {
            if (!origem.empty() && !destino.empty() && !pesStr.empty()) {
                int peso = std::stoi(pesStr);
                g.adicionarAresta(origem, destino, peso);
            }
        }
    }

    arquivo.close();
    g.ordenarAdjacencias();
    return g;
}

// ============================================================
// BFS — Busca em Largura
// ============================================================

void bfs(const Grafo& g, const std::string& inicio) {
    if (g.adj.find(inicio) == g.adj.end()) {
        std::cout << "Vertice '" << inicio << "' nao encontrado no grafo.\n";
        return;
    }

    std::map<std::string, bool> visitado;
    for (const auto& par : g.adj) {
        visitado[par.first] = false;
    }

    std::queue<std::string> fila;
    visitado[inicio] = true;
    fila.push(inicio);

    bool primeiro = true;
    while (!fila.empty()) {
        std::string atual = fila.front();
        fila.pop();

        if (!primeiro) std::cout << " ";
        std::cout << atual;
        primeiro = false;

        // As adjacências já foram ordenadas na leitura (garante critério lexicográfico nos empates)
        if (g.adj.find(atual) != g.adj.end()) {
            for (const auto& aresta : g.adj.at(atual)) {
                if (!visitado[aresta.destino]) {
                    visitado[aresta.destino] = true;
                    fila.push(aresta.destino);
                }
            }
        }
    }
    std::cout << "\n";
}

// ============================================================
// DFS — Busca em Profundidade
// ============================================================

void dfsRecursivo(const Grafo& g, const std::string& atual, std::map<std::string, bool>& visitado, bool& primeiro) {
    visitado[atual] = true;

    if (!primeiro) std::cout << " ";
    std::cout << atual;
    primeiro = false;

    if (g.adj.find(atual) != g.adj.end()) {
        for (const auto& aresta : g.adj.at(atual)) {
            if (!visitado[aresta.destino]) {
                dfsRecursivo(g, aresta.destino, visitado, primeiro);
            }
        }
    }
}

void dfs(const Grafo& g, const std::string& inicio) {
    if (g.adj.find(inicio) == g.adj.end()) {
        std::cout << "Vertice '" << inicio << "' nao encontrado no grafo.\n";
        return;
    }

    std::map<std::string, bool> visitado;
    for (const auto& par : g.adj) {
        visitado[par.first] = false;
    }

    bool primeiro = true;
    dfsRecursivo(g, inicio, visitado, primeiro);
    std::cout << "\n";
}

// ============================================================
// Dijkstra — Caminho Mínimo
// ============================================================

void dijkstra(const Grafo& g, const std::string& origem, std::map<std::string, int>& dist, std::map<std::string, std::string>& anterior) {
    const int INF = std::numeric_limits<int>::max();

    for (const auto& par : g.adj) {
        dist[par.first] = INF;
        anterior[par.first] = "";
    }
    dist[origem] = 0;

    // Min-heap usando std::greater. Par: <custo, vertice>
    std::priority_queue<
        std::pair<int, std::string>,
        std::vector<std::pair<int, std::string>>,
        std::greater<std::pair<int, std::string>>
    > pq;

    pq.push({0, origem});

    while (!pq.empty()) {
        auto p = pq.top();
        pq.pop();
        int custoAtual = p.first;
        std::string u = p.second;

        if (custoAtual > dist[u]) continue;

        if (g.adj.find(u) == g.adj.end()) continue;

        for (const auto& aresta : g.adj.at(u)) {
            const std::string& v = aresta.destino;
            int novoCusto = dist[u] + aresta.peso;

            if (novoCusto < dist[v]) {
                dist[v] = novoCusto;
                anterior[v] = u;
                pq.push({novoCusto, v});
            }
        }
    }
}

void exibirCaminhoMinimo(const Grafo& g, const std::string& origem, const std::string& destino) {
    if (g.adj.find(origem) == g.adj.end() || g.adj.find(destino) == g.adj.end()) {
        std::cout << "Vertice de origem ou destino nao encontrado em G3.\n";
        return;
    }

    std::map<std::string, int> dist;
    std::map<std::string, std::string> anterior;

    dijkstra(g, origem, dist, anterior);

    const int INF = std::numeric_limits<int>::max();
    if (dist[destino] == INF) {
        std::cout << "Nao existe caminho de '" << origem << "' ate '" << destino << "'.\n";
        return;
    }

    // Reconstrução do caminho de trás para a frente
    std::vector<std::string> caminho;
    std::string atual = destino;
    while (!atual.empty()) {
        caminho.push_back(atual);
        if (atual == origem) break;
        atual = anterior.at(atual);
    }
    std::reverse(caminho.begin(), caminho.end());

    // Exibição dos resultados conforme os critérios do Enunciado (Custo + Lista de Arestas)
    std::cout << "Custo do menor caminho: " << dist[destino] << "\n";
    std::cout << "Arestas correspondentes a este caminho:\n";

    for (std::size_t i = 0; i + 1 < caminho.size(); ++i) {
        const std::string& u = caminho[i];
        const std::string& v = caminho[i + 1];

        int pesoAresta = 0;
        for (const auto& a : g.adj.at(u)) {
            if (a.destino == v) {
                pesoAresta = a.peso;
                break;
            }
        }
        std::cout << "  " << u << " -> " << v << " (peso: " << pesoAresta << ")\n";
    }
}

// ============================================================
// Função Principal
// ============================================================

int main() {
    std::cout << "========================================================\n";
    std::cout << "          ANALISE DE ALGORITMOS - TRABALHO II          \n";
    std::cout << "========================================================\n\n";

    Grafo g1, g2, g3;

    // 1) Leitura dos arquivos e construção das listas de adjacência
    try {
        g1 = lerGrafoSimples("g1.txt", false); // G1: Não-dirigido
        g2 = lerGrafoSimples("g2.txt", true);  // G2: Dirigido
        g3 = lerGrafoPonderado("g3.txt");      // G3: Não-dirigido Ponderado
        
        std::cout << "1) Listas de adjacencia criadas com sucesso na memoria.\n";
    } catch (const std::exception& e) {
        std::cerr << "Erro fatal na leitura dos arquivos: " << e.what() << "\n";
        return 1;
    }

    // 2) Busca em largura em G1 partindo do vértice b
    std::cout << "\n2) Ordem de visitacao da Busca em Largura (BFS) em G1 a partir de 'b':\n";
    bfs(g1, "b");

    // 3) Busca em profundidade em G2 partindo do vértice a
    std::cout << "\n3) Ordem de visitacao da Busca em Profundidade (DFS) em G2 a partir de 'a':\n";
    dfs(g2, "a");

    // 4) Algoritmo de caminho mínimo em G3 entre x e t
    std::cout << "\n4) Resultado do Caminho Minimo (Dijkstra) em G3 de 'x' ate 't':\n";
    exibirCaminhoMinimo(g3, "x", "t");

    std::cout << "\n========================================================\n";
    return 0;
}