#include "Arquivo.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

void Arquivo::salvar(const std::string& nomeArquivo, const Biblioteca& biblioteca) const {
    std::ofstream out(nomeArquivo.c_str());
    if (!out.is_open()) {
        throw std::runtime_error("Nao foi possivel abrir o arquivo para salvar: " + nomeArquivo);
    }

    const std::vector<Musica>& musicas = biblioteca.listarTodasMusicas();
    for (size_t i = 0; i < musicas.size(); ++i) {
        const Musica& m = musicas[i];
        out << "M;" << m.getId() << ";" << m.getTitulo() << ";"
            << m.getArtista() << ";" << m.getGenero() << ";" << m.getDuracao() << "\n";
    }

    const std::vector<std::string>& nomesPlaylists = biblioteca.listarNomesPlaylists();
    for (size_t i = 0; i < nomesPlaylists.size(); ++i) {
        Playlist p;
        if (biblioteca.obterPlaylist(nomesPlaylists[i], p)) {
            out << "P;" << p.getNome();
            const std::list<Musica>& faixas = p.getFaixas();
            for (std::list<Musica>::const_iterator it = faixas.begin(); it != faixas.end(); ++it) {
                out << ";" << it->getId();
            }
            out << "\n";
        }
    }
}

void Arquivo::carregar(const std::string& nomeArquivo, Biblioteca& biblioteca) const {
    std::ifstream in(nomeArquivo.c_str());
    if (!in.is_open()) {
        throw std::runtime_error("Arquivo de dados nao encontrado: " + nomeArquivo);
    }

    std::string linha;
    while (std::getline(in, linha)) {
        if (linha.empty()) {
            continue;
        }

        std::stringstream ss(linha);
        std::string tipo;
        if (!std::getline(ss, tipo, ';')) {
            continue;
        }

        if (tipo == "M") {
            std::string idStr, titulo, artista, genero, durStr;
            if (std::getline(ss, idStr, ';') &&
                std::getline(ss, titulo, ';') &&
                std::getline(ss, artista, ';') &&
                std::getline(ss, genero, ';') &&
                std::getline(ss, durStr, ';')) {
                int id = std::stoi(idStr);
                int duracao = std::stoi(durStr);
                biblioteca.cadastrarMusica(id, titulo, artista, genero, duracao);
            }
        } else if (tipo == "P") {
            std::string nomePlaylist;
            if (std::getline(ss, nomePlaylist, ';')) {
                biblioteca.criarPlaylist(nomePlaylist);
                std::string idMusicaStr;
                while (std::getline(ss, idMusicaStr, ';')) {
                    if (!idMusicaStr.empty()) {
                        int idMusica = std::stoi(idMusicaStr);
                        biblioteca.adicionarMusicaNaPlaylist(nomePlaylist, idMusica);
                    }
                }
            }
        }
    }
}
