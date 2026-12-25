# Reproductor de música en C++ (estilo Spotify)

Reproductor de música para consola de Windows, inspirado en Spotify, desarrollado como proyecto de la materia de Estructura de Datos. Permite trabajar con canciones locales en formato `.wav` organizadas en playlists.

## Qué hace

- Crear, mostrar, seleccionar y eliminar playlists.
- Agregar canciones a una playlist (título y artista; el archivo se busca como `<título>.wav` en la ruta base configurada en el código).
- Mostrar las canciones de la playlist seleccionada.
- Reproducir una canción, pausarla/reanudarla y saltar a la siguiente o la anterior.

## Tecnologías

- C++ (consola), con `vector` y `string` de la STL.
- API de Windows: `windows.h` y `mmsystem.h`, usando MCI (`mciSendString`) para reproducir el audio y enlazando la librería `winmm`.
- Proyecto creado con Dev-Cpp (MinGW); se incluye el `Makefile.win` generado por el IDE.

## Cómo compilar y ejecutar

En Windows, con MinGW (por ejemplo el de Dev-Cpp):

```bat
g++ Spotify.cpp -o Spotify.exe -lwinmm
Spotify.exe
```

Antes de ejecutarlo, ajusta la variable `rutaBase` en `main()` para que apunte a la carpeta donde tengas tus archivos `.wav`, y coloca ahí las canciones con el nombre exacto del título que ingreses en el programa.

## Qué se excluyó de este repositorio

- Los archivos `.wav` de las canciones (~330 MB, material con derechos de autor): debes usar tus propios archivos de audio locales.
- Binarios y archivos del IDE: `Spotify.exe`, `Spotify.o`, `Spotify.dev`, `Spotify.layout`.
- La subcarpeta `spotify/` duplicada del proyecto original.
