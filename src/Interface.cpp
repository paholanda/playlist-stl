#include "Interface.hpp"
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

Interface::Interface() : nomeArquivoDados("dados_playlist.txt") {}

int Interface::lerInteiro(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string entrada;
        if (!std::getline(std::cin, entrada)) {
            throw std::runtime_error("Falha na leitura da entrada padrao.");
        }
        try {
            size_t pos = 0;
            int valor = std::stoi(entrada, &pos);
            if (pos != entrada.size()) {
                throw std::invalid_argument("Caractere extra na entrada.");
            }
            return valor;
        } catch (const std::exception&) {
            std::cout << "Entrada invalida! Digite um numero inteiro.\n";
        }
    }
}

void Interface::executar() {
    try {
        arquivo.carregar(nomeArquivoDados, biblio);
    } catch (const std::exception& e) {
        std::cout << "Aviso: " << e.what() << " Iniciando biblioteca vazia.\n";
    }

    int opcao = 0;
    while (opcao != 7) {
        std::cout << "\n=== GERENCIADOR DE MUSICAS ===\n"
                  << "1. Cadastrar Musica\n"
                  << "2. Listar Todas as Musicas (Ordenadas por Titulo)\n"
                  << "3. Buscar Musica por Titulo\n"
                  << "4. Criar Playlist\n"
                  << "5. Adicionar Musica a Playlist\n"
                  << "6. Exibir Playlist\n"
                  << "7. Sair e Salvar\n";

        opcao = lerInteiro("Escolha uma opcao: ");

        try {
            if (opcao == 1) {
                int id = lerInteiro("ID: ");
                std::string titulo, artista, genero;
                std::cout << "Titulo: ";
                std::getline(std::cin, titulo);
                std::cout << "Artista: ";
                std::getline(std::cin, artista);
                std::cout << "Genero: ";
                std::getline(std::cin, genero);
                int duracao = lerInteiro("Duracao (segundos): ");

                biblio.cadastrarMusica(id, titulo, artista, genero, duracao);
                std::cout << "Musica cadastrada com sucesso!\n";
            } else if (opcao == 2) {
                std::vector<Musica> lista = biblio.listarTodasMusicas();
                if (lista.empty()) {
                    std::cout << "Nenhuma musica cadastrada.\n";
                } else {
                    std::cout << "\n--- CATALOGO ---\n";
                    for (size_t i = 0; i < lista.size(); ++i) {
                        const Musica& m = lista[i];
                        std::cout << "[" << m.getId() << "] " << m.getTitulo()
                                  << " - " << m.getArtista() << " (" << m.getGenero() << ") "
                                  << m.getDuracao() << "s\n";
                    }
                }
            } else if (opcao == 3) {
                std::string titulo;
                std::cout << "Digite o titulo exato: ";
                std::getline(std::cin, titulo);
                Musica m;
                if (biblio.buscarMusicaPorTitulo(titulo, m)) {
                    std::cout << "Encontrada: [" << m.getId() << "] " << m.getTitulo()
                              << " - " << m.getArtista() << "\n";
                } else {
                    std::cout << "Musica nao encontrada.\n";
                }
            } else if (opcao == 4) {
                std::string nome;
                std::cout << "Nome da Playlist: ";
                std::getline(std::cin, nome);
                biblio.criarPlaylist(nome);
                std::cout << "Playlist criada!\n";
            } else if (opcao == 5) {
                std::string nome;
                std::cout << "Nome da Playlist: ";
                std::getline(std::cin, nome);
                int id = lerInteiro("ID da Musica: ");
                biblio.adicionarMusicaNaPlaylist(nome, id);
                std::cout << "Musica adicionada com sucesso!\n";
            } else if (opcao == 6) {
                std::string nome;
                std::cout << "Nome da Playlist: ";
                std::getline(std::cin, nome);
                Playlist p;
                if (biblio.obterPlaylist(nome, p)) {
                    std::cout << "\n--- PLAYLIST: " << p.getNome() << " ---\n";
                    if (p.getFaixas().empty()) {
                        std::cout << "Playlist vazia.\n";
                    } else {
                        for (std::list<Musica>::const_iterator it = p.getFaixas().begin();
                             it != p.getFaixas().end(); ++it) {
                            std::cout << "- " << it->getTitulo() << " (" << it->getArtista() << ")\n";
                        }
                    }
                } else {
                    std::cout << "Playlist nao encontrada.\n";
                }
            } else if (opcao == 7) {
                arquivo.salvar(nomeArquivoDados, biblio);
                std::cout << "Dados salvos em " << nomeArquivoDados << ". Saindo...\n";
            } else {
                std::cout << "Opcao inexistente.\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Erro: " << e.what() << "\n";
        }
    }
}
