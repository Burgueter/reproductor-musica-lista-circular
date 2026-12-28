#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <windows.h>
#include <algorithm>
#include <SFML/Audio.hpp>

using namespace std;
using namespace sf;

// Estructura para representar una canción
struct Cancion {
    string titulo;
    string artista;
    string ruta;
    bool meGusta;

    Cancion(string t, string a, string r) : titulo(t), artista(a), ruta(r), meGusta(false) {}
};

// Nodo de la lista circular
struct Nodo {
    Cancion cancion;
    Nodo* siguiente;

    Nodo(Cancion c) : cancion(c), siguiente(nullptr) {}
};

// Clase para manejar la lista circular
class ListaCircular {
private:
    Nodo* actual;
    Music musica;
    vector<string> extensionesPermitidas = { ".mp3", ".ogg" };

public:
    ListaCircular() : actual(nullptr) {
        // Inicializar el dispositivo de audio
        if (!musica.openFromFile("")) {
            // Esto fallará intencionalmente, solo para inicializar
        }
    }

    ~ListaCircular() {
        musica.stop();
    }

    // Verificar si una extensión es permitida
    bool esExtensionPermitida(const string& nombreArchivo) {
        for (const auto& ext : extensionesPermitidas) {
            if (nombreArchivo.size() >= ext.size() &&
                nombreArchivo.compare(nombreArchivo.size() - ext.size(), ext.size(), ext) == 0) {
                return true;
            }
        }
        return false;
    }

    // Cargar canciones desde una carpeta
   // Cargar canciones desde una carpeta (versión Windows)
    void cargarCancionesDesdeCarpeta(const string& carpeta) {
        string patron = carpeta + "\\*";
        WIN32_FIND_DATAA findFileData;
        HANDLE hFind = FindFirstFileA(patron.c_str(), &findFileData);

        if (hFind == INVALID_HANDLE_VALUE) {
            cerr << "No se pudo abrir el directorio: " << carpeta << endl;
            return;
        }
        do {
            string nombreArchivo = findFileData.cFileName;
            if (findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            if (esExtensionPermitida(nombreArchivo)) {
                size_t lastdot = nombreArchivo.find_last_of(".");
                string titulo = (lastdot != string::npos) ? nombreArchivo.substr(0, lastdot) : nombreArchivo;
                string ruta = carpeta + "\\" + nombreArchivo;
                agregarCancion(Cancion(titulo, "Artista Desconocido", ruta));
            }
        } while (FindNextFileA(hFind, &findFileData) != 0);
        FindClose(hFind);
    }


    // Agregar una canción a la lista
    void agregarCancion(const Cancion& cancion) {
        Nodo* nuevo = new Nodo(cancion);
        if (!actual) {
            actual = nuevo;
            actual->siguiente = actual; // Apunta a sí mismo
        }
        else {
            Nodo* temp = actual;
            while (temp->siguiente != actual) {
                temp = temp->siguiente;
            }
            temp->siguiente = nuevo;
            nuevo->siguiente = actual;
        }
    }

    // Mostrar la lista de reproducción
    void mostrarLista() {
        if (!actual) {
            cout << "La lista de reproducción está vacía." << endl;
            return;
        }
        Nodo* temp = actual;
        int index = 1;
        do {
            cout << index++ << ". Título: " << temp->cancion.titulo
                << ", Artista: " << temp->cancion.artista
                << ", Me gusta: " << (temp->cancion.meGusta ? "Sí" : "No") << endl;
            temp = temp->siguiente;
        } while (temp != actual);
    }

    // Reproducir la canción actual
    void reproducirActual() {
        if (!actual) {
            cout << "No hay canciones para reproducir." << endl;
            return;
        }

        musica.stop();
        if (!musica.openFromFile(actual->cancion.ruta)) {
            cerr << "Error al cargar el archivo: " << actual->cancion.ruta << endl;
            return;
        }

        musica.play();
        cout << "Reproduciendo: " << actual->cancion.titulo
            << " - " << actual->cancion.artista << endl;
    }

    // Detener la reproducción
    void detenerReproduccion() {
        musica.stop();
        cout << "Reproducción detenida." << endl;
    }

    // Pausar la reproducción
    void pausarReproduccion() {
        if (musica.getStatus() == Music::Playing) {
            musica.pause();
            cout << "Reproducción pausada." << endl;
        }
        else if (musica.getStatus() == Music::Paused) {
            musica.play();
            cout << "Reproducción reanudada." << endl;
        }
    }

    // Marcar la canción actual como "Me gusta"
    void marcarMeGusta() {
        if (!actual) {
            cout << "No hay canciones para marcar como 'Me gusta'." << endl;
            return;
        }
        actual->cancion.meGusta = !actual->cancion.meGusta; // Alternar estado
        cout << "Has " << (actual->cancion.meGusta ? "marcado" : "quitado el marcado de")
            << " 'Me gusta' en: " << actual->cancion.titulo << endl;
    }

    // Reproducir la siguiente canción
    void siguienteCancion() {
        if (!actual) {
            cout << "No hay canciones en la lista." << endl;
            return;
        }
        actual = actual->siguiente;
        reproducirActual();
    }

    // Reproducir la canción anterior
    void cancionAnterior() {
        if (!actual) {
            cout << "No hay canciones en la lista." << endl;
            return;
        }

        // Encontrar el nodo anterior
        Nodo* anterior = actual;
        while (anterior->siguiente != actual) {
            anterior = anterior->siguiente;
        }
        actual = anterior;
        reproducirActual();
    }

    // Reproducir una canción aleatoria
    void reproducirAleatoria() {
        if (!actual) {
            cout << "No hay canciones en la lista." << endl;
            return;
        }

        int totalCanciones = 0;
        Nodo* temp = actual;
        do {
            totalCanciones++;
            temp = temp->siguiente;
        } while (temp != actual);

        srand(time(0));
        int saltos = rand() % totalCanciones;
        for (int i = 0; i < saltos; i++) {
            actual = actual->siguiente;
        }
        reproducirActual();
    }

    // Obtener estado de reproducción
    string obtenerEstadoReproduccion() {
        if (!actual) return "No hay canciones";

        switch (musica.getStatus()) {
        case Music::Playing: return "Reproduciendo";
        case Music::Paused: return "Pausado";
        case Music::Stopped: return "Detenido";
        default: return "Estado desconocido";
        }
    }
};

int main() {
    ListaCircular lista;
    int opcion;

    // Cargar canciones desde la carpeta MUSICAESTRUCTURA
    lista.cargarCancionesDesdeCarpeta("MUSICAESTRUCTURA");

    do {
        cout << "\n--- Reproductor de Música ---\n";
        cout << "Estado actual: " << lista.obtenerEstadoReproduccion() << "\n\n";
        cout << "1. Mostrar lista de reproducción\n";
        cout << "2. Reproducir canción actual\n";
        cout << "3. Pausar/Reanudar reproducción\n";
        cout << "4. Detener reproducción\n";
        cout << "5. Marcar canción actual como 'Me gusta'\n";
        cout << "6. Reproducir siguiente canción\n";
        cout << "7. Reproducir canción anterior\n";
        cout << "8. Reproducir canción aleatoria\n";
        cout << "9. Salir\n";
        cout << "Elige una opción: ";
        cin >> opcion;

        switch (opcion) {
        case 1:
            lista.mostrarLista();
            break;
        case 2:
            lista.reproducirActual();
            break;
        case 3:
            lista.pausarReproduccion();
            break;
        case 4:
            lista.detenerReproduccion();
            break;
        case 5:
            lista.marcarMeGusta();
            break;
        case 6:
            lista.siguienteCancion();
            break;
        case 7:
            lista.cancionAnterior();
            break;
        case 8:
            lista.reproducirAleatoria();
            break;
        case 9:
            cout << "Saliendo del reproductor..." << endl;
            break;
        default:
            cout << "Opción no válida. Intenta de nuevo." << endl;
        }
    } while (opcion != 9);

    return 0;
}