#include <iostream>
#include <vector>
#include <string>
#include <windows.h>
#include <mmsystem.h> // Necesario para MCI
#pragma comment(lib, "winmm.lib") // Vincula automáticamente la librería winmm

using namespace std;

struct Cancion {
    string titulo;
    string artista;
    string ruta;

    Cancion(const string& t, const string& a, const string& r) {
        titulo = t;
        artista = a;
        ruta = r;
    }
};

class Playlist {
public:
    string nombre;
    vector<Cancion> canciones;
    int indiceActual;
    bool estaPausada;

    Playlist(const string& nombre) : nombre(nombre), indiceActual(-1), estaPausada(false) {}

    void agregarCancion(const Cancion& cancion) {
        canciones.push_back(cancion);
        cout << "Canción agregada correctamente: " << cancion.titulo << " - " << cancion.artista << "\n";
    }

    void mostrarCanciones() const {
        cout << "\nLista de canciones en " << nombre << ":\n";
        for (size_t i = 0; i < canciones.size(); ++i) {
            cout << i + 1 << ". " << canciones[i].titulo << " - " << canciones[i].artista << endl;
        }
    }

    void reproducirCancion(int indice) {
        if (indice >= 0 && indice < static_cast<int>(canciones.size())) {
            indiceActual = indice;
            estaPausada = false;
            const Cancion& cancion = canciones[indice];
            cout << "Reproduciendo: " << cancion.titulo << " - " << cancion.artista << endl;
            mciSendString("close all", NULL, 0, NULL);
            string command = "open \"" + cancion.ruta + "\" type mpegvideo alias mySound";
            mciSendString(command.c_str(), NULL, 0, NULL);
            mciSendString("play mySound", NULL, 0, NULL);
        } else {
            cout << "Índice de canción inválido.\n";
        }
    }

    void pausarOReanudarCancion() {
        if (indiceActual >= 0 && indiceActual < static_cast<int>(canciones.size())) {
            if (estaPausada) {
                cout << "Reanudando la canción...\n";
                mciSendString("resume mySound", NULL, 0, NULL);
            } else {
                cout << "Pausando la canción...\n";
                mciSendString("pause mySound", NULL, 0, NULL);
            }
            estaPausada = !estaPausada;
        } else {
            cout << "No hay canción en reproducción.\n";
        }
    }

    void siguienteCancion() {
        if (canciones.empty()) {
            cout << "La playlist está vacía.\n";
            return;
        }
        indiceActual = (indiceActual + 1) % canciones.size();
        reproducirCancion(indiceActual);
    }

    void cancionAnterior() {
        if (canciones.empty()) {
            cout << "La playlist está vacía.\n";
            return;
        }
        indiceActual = (indiceActual - 1 + canciones.size()) % canciones.size();
        reproducirCancion(indiceActual);
    }
    
    void mostrarInformacionCancion() const {
    if (indiceActual >= 0 && indiceActual < static_cast<int>(canciones.size())) {
        const Cancion& cancion = canciones[indiceActual];
        cout << "\n--- Información de la canción ---\n";
        cout << "Título: " << cancion.titulo << endl;
        cout << "Artista: " << cancion.artista << endl;
        cout << "Ruta: " << cancion.ruta << endl;
    } else {
        cout << "No hay ninguna canción en reproducción.\n";
    }
}
    
};

class ReproductorMusica {
private:
    vector<Playlist> playlists;

public:
    void crearPlaylist(const string& nombre) {
        playlists.push_back(Playlist(nombre));
        cout << "Playlist creada correctamente: " << nombre << "\n";
    }

    void mostrarPlaylists() const {
        cout << "\nLista de playlists:\n";
        for (size_t i = 0; i < playlists.size(); ++i) {
            cout << i + 1 << ". " << playlists[i].nombre << endl;
        }
    }

    Playlist* seleccionarPlaylist(int indice) {
        if (indice >= 0 && indice < static_cast<int>(playlists.size())) {
            return &playlists[indice];
        } else {
            cout << "Índice de playlist inválido.\n";
            return NULL;
        }
    }

    void eliminarPlaylist(int indice) {
        if (indice >= 0 && indice < static_cast<int>(playlists.size())) {
            playlists.erase(playlists.begin() + indice);
            cout << "Playlist eliminada correctamente.\n";
        } else {
            cout << "Índice de playlist inválido.\n";
        }
    }
};




int main() {
    setlocale(LC_ALL, "Spanish");
    ReproductorMusica reproductor;
    int opcion;
    Playlist* playlistSeleccionada = NULL;

    // Ruta base de tus archivos de audio
    string rutaBase = "D:\\ESTRUCTURA DE DATOS\\SEGUNDO PARCIAL\\spotify\\";

    do {
        cout << "\n--- Spotify ---\n";
        cout << "1. Crear nueva playlist\n";
        cout << "2. Mostrar todas las playlists\n";
        cout << "3. Seleccionar playlist\n";
        cout << "4. Agregar canción a la playlist seleccionada\n";
        cout << "5. Mostrar canciones de la playlist seleccionada\n";
        cout << "6. Reproducir canción de la playlist seleccionada\n";
        cout << "7. Pausar/Reanudar canción\n";
        cout << "8. Canción siguiente\n";
        cout << "9. Canción anterior\n";
        cout << "10. Eliminar playlist\n";
        cout<< "11. Mostrar info\n";
        cout<<"12.Salir\n";
        
        cout << "Seleccione una opción: ";
        cin >> opcion;

        switch (opcion) {
            case 1: {
                string nombrePlaylist;
                cout << "Ingrese el nombre de la nueva playlist: ";
                cin.ignore();
                getline(cin, nombrePlaylist);
                reproductor.crearPlaylist(nombrePlaylist);
                break;
            }
            case 2:
                reproductor.mostrarPlaylists();
                break;
            case 3: {
                int indicePlaylist;
                reproductor.mostrarPlaylists();
                cout << "Seleccione el número de la playlist: ";
                cin >> indicePlaylist;
                playlistSeleccionada = reproductor.seleccionarPlaylist(indicePlaylist - 1);
                break;
            }
            case 4:
                if (playlistSeleccionada != NULL) {
                    string titulo, artista;
                    cout << "Ingrese el título de la canción: ";
                    cin.ignore();
                    getline(cin, titulo);
                    cout << "Ingrese el nombre del artista: ";
                    getline(cin, artista);
                    playlistSeleccionada->agregarCancion(Cancion(titulo, artista, rutaBase + titulo + ".wav"));
                } else {
                    cout << "No hay playlist seleccionada.\n";
                }
                break;
            case 5:
                if (playlistSeleccionada != NULL) {
                    playlistSeleccionada->mostrarCanciones();
                } else {
                    cout << "No hay playlist seleccionada.\n";
                }
                break;
            case 6:
                if (playlistSeleccionada != NULL) {
                    int indiceCancion;
                    playlistSeleccionada->mostrarCanciones();
                    cout << "Seleccione el número de la canción a reproducir: ";
                    cin >> indiceCancion;
                    playlistSeleccionada->reproducirCancion(indiceCancion - 1);
                } else {
                    cout << "No hay playlist seleccionada.\n";
                }
                break;
            case 7:
                if (playlistSeleccionada != NULL) {
                    playlistSeleccionada->pausarOReanudarCancion();
                } else {
                    cout << "No hay playlist seleccionada.\n";
                }
                break;
            case 8:
                if (playlistSeleccionada != NULL) {
                    playlistSeleccionada->siguienteCancion();
                } else {
                    cout << "No hay playlist seleccionada.\n";
                }
                break;
            case 9:
                if (playlistSeleccionada != NULL) {
                    playlistSeleccionada->cancionAnterior();
                } else {
                    cout << "No hay playlist seleccionada.\n";
                }
                break;
            case 10: {
                int indicePlaylist;
                reproductor.mostrarPlaylists();
                cout << "Seleccione el número de la playlist a eliminar: ";
                cin >> indicePlaylist;
                reproductor.eliminarPlaylist(indicePlaylist - 1);
                playlistSeleccionada = NULL; // Resetear la selección
                break;
                
            case 11: // Mostrar información de la canción en reproducción
			    if (playlistSeleccionada != NULL) {
			        playlistSeleccionada->mostrarInformacionCancion();
			    } else {
			        cout << "No hay playlist seleccionada.\n";
			    }
			    break;

                
            }
            case 12:
                cout << "Saliendo del reproductor...\n";
                mciSendString("close mySound", NULL, 0, NULL); // Detener cualquier sonido en reproducción
                break;
                

                
            default:
                cout << "Opción inválida. Intente de nuevo.\n";
        }
    } while (opcion != 12);

    return 0;
}

