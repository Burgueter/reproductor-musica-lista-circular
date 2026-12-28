# Reproductor de Música con Lista Circular (C++ & SFML)

Reproductor multimedia de consola escrito en **C++** que gestiona canciones, navegación circular (siguiente / anterior en bucle), marcado de favoritos y reproducción real de audio utilizando **SFML Audio** y una **lista doblemente ligada circular** implementada manualmente con punteros.

## Características
- Estructura `Cancion` (título, artista, ruta, favorito) dentro de nodos de lista circular.
- Inserción, eliminación, búsqueda, reproducción continua y recorrido bidireccional.
- Integración con `SFML/Audio.hpp` (`sf::Music`).

## Requisitos
- Compilador C++17 o superior (`g++` / MSVC)
- Librería **SFML** (`libsfml-dev` en Linux o paquete SFML en Windows)

## Autor
**Diego Ulises Burguete Ruiz** — Ingeniería en Computación (IPN)
