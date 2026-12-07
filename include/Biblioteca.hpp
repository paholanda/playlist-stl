#ifndef BIBLIOTECA_HPP
#define BIBLIOTECA_HPP

#include <map>
#include <set>
#include <vector>
#include <string>
#include "Musica.hpp"
#include "Playlist.hpp"

class Biblioteca {
private:
    std::map<int, Musica> catalogo;
    std::set<std::string> generosUnicos;
    std::map<std::string, Playlist> playlists;

public:
    void cadastrarMusica(int id, const std::string& titulo, const std::string& artista, const std::string& genero, int duracao);
    std::vector<Musica> listarTodasMusicas() const;
    bool buscarMusicaPorTitulo(const std::string& titulo, Musica& resultado) const;

    void criarPlaylist(const std::string& nome);
    void adicionarMusicaNaPlaylist(const std::string& nomePlaylist, int idMusica);
    bool obterPlaylist(const std::string& nomePlaylist, Playlist& p) const;
    std::vector<std::string> listarNomesPlaylists() const;
};

#endif
