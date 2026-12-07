#include "Biblioteca.hpp"
#include <algorithm>
#include <stdexcept>

void Biblioteca::cadastrarMusica(int id, const std::string& titulo, const std::string& artista, const std::string& genero, int duracao) {
    if (id <= 0) {
        throw std::invalid_argument("O ID da musica deve ser maior que zero.");
    }
    if (titulo.empty() || artista.empty() || genero.empty()) {
        throw std::invalid_argument("Titulo, artista e genero nao podem ser vazios.");
    }
    if (duracao <= 0) {
        throw std::invalid_argument("A duracao deve ser maior que zero.");
    }
    if (catalogo.find(id) != catalogo.end()) {
        throw std::invalid_argument("Ja existe uma musica com esse ID.");
    }
    for (std::map<int, Musica>::const_iterator it = catalogo.begin(); it != catalogo.end(); ++it) {
        if (it->second.getTitulo() == titulo) {
            throw std::invalid_argument("Ja existe uma musica com esse titulo.");
        }
    }

    Musica nova(id, titulo, artista, genero, duracao);
    catalogo[id] = nova;
    generosUnicos.insert(genero);
}

std::vector<Musica> Biblioteca::listarTodasMusicas() const {
    std::vector<Musica> lista;
    for (std::map<int, Musica>::const_iterator it = catalogo.begin(); it != catalogo.end(); ++it) {
        lista.push_back(it->second);
    }
    std::sort(lista.begin(), lista.end());
    return lista;
}

bool Biblioteca::buscarMusicaPorTitulo(const std::string& titulo, Musica& resultado) const {
    for (std::map<int, Musica>::const_iterator it = catalogo.begin(); it != catalogo.end(); ++it) {
        if (it->second.getTitulo() == titulo) {
            resultado = it->second;
            return true;
        }
    }
    return false;
}

void Biblioteca::criarPlaylist(const std::string& nome) {
    if (nome.empty()) {
        throw std::invalid_argument("O nome da playlist nao pode ser vazio.");
    }
    if (playlists.find(nome) != playlists.end()) {
        throw std::invalid_argument("Ja existe uma playlist com esse nome.");
    }
    playlists[nome] = Playlist(nome);
}

void Biblioteca::adicionarMusicaNaPlaylist(const std::string& nomePlaylist, int idMusica) {
    std::map<std::string, Playlist>::iterator itP = playlists.find(nomePlaylist);
    if (itP == playlists.end()) {
        throw std::invalid_argument("Playlist nao encontrada.");
    }
    std::map<int, Musica>::const_iterator itM = catalogo.find(idMusica);
    if (itM == catalogo.end()) {
        throw std::invalid_argument("Musica nao encontrada no catalogo.");
    }
    itP->second.adicionarMusica(itM->second);
}

bool Biblioteca::obterPlaylist(const std::string& nomePlaylist, Playlist& p) const {
    std::map<std::string, Playlist>::const_iterator it = playlists.find(nomePlaylist);
    if (it != playlists.end()) {
        p = it->second;
        return true;
    }
    return false;
}

std::vector<std::string> Biblioteca::listarNomesPlaylists() const {
    std::vector<std::string> nomes;
    for (std::map<std::string, Playlist>::const_iterator it = playlists.begin(); it != playlists.end(); ++it) {
        nomes.push_back(it->first);
    }
    return nomes;
}
