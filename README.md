# Vascolet2Decomp

Descompilación *no idéntica* (non-matching) de **Vascolet 2: La Fórmula Secreta** (Batoví, 2011),
reescrita como código C++ legible. Al compilarla se obtiene un programa de Windows que se juega
como el original, aunque no es igual byte por byte.

| | |
|---|---|
| ![Menú principal](docs/capturas/menu.png) | ![Escena de introducción](docs/capturas/escena.png) |
| ![Mundo 1](docs/capturas/mundo1.png) | ![Mundo 3](docs/capturas/mundo3.png) |

*Capturas tomadas con esta versión, usando los gráficos de una copia instalada del juego.*

## Necesitas tu propia copia del juego

**Este repositorio no incluye los archivos del juego**: no hay gráficos sueltos, sonidos, niveles,
textos ni el programa original. Las únicas imágenes son las capturas de esta página. El programa lee
todo lo demás desde tu copia instalada mientras se ejecuta.

Este proyecto no es oficial. No fue creado, aprobado ni respaldado por Batoví ni por Nestlé. El
juego, sus personajes y sus marcas pertenecen a sus respectivos dueños. Gran parte del código fue
escrita con ayuda de un asistente de IA.

## Cómo compilar

Hace falta g++ de MinGW de 32 bits, con `make` y `bash`. Por ejemplo,
[w64devkit](https://github.com/skeeto/w64devkit) en su versión **x86**. En Git Bash:

    export W64DEVKIT=/c/ruta/a/w64devkit/bin
    bash build.sh

El resultado es `build/vascolet2.exe`. Con `bash build.sh test` se compilan y ejecutan las pruebas
del motor, que también necesitan el juego instalado.

## Cómo jugar

    build/vascolet2.exe

El juego se busca en `C:/Program Files (x86)/Vascolet2`. Si está en otra carpeta:

    build/vascolet2.exe --game "D:/Juegos/Vascolet2"

| Teclas | Acción |
|---|---|
| Flechas | Moverse |
| Z o S | Saltar (volar en el mundo 3) |
| X o A | Disparar |
| Enter | Seleccionar |
| Esc | Pausa |

La partida se guarda en `%APPDATA%/Vascolet2-Rebuild`. La partida del juego original nunca se toca.

## Estado

- El juego arranca, se puede jugar y guarda la partida.
- La pantalla de inicio, los menús, la primera escena, el comienzo del mundo 1 y la pausa se
  compararon lado a lado con el original y coinciden a simple vista.
- Los 239 estados y las 58 tablas de comportamiento de los personajes son iguales a los datos del
  original.
- Falta comparar con el original los jefes, el final del mundo 1 y los mundos 2 a 5.

## Diferencias conocidas

- La partida se guarda en una carpeta propia.
- No se incluyen funciones que el juego publicado no usa: consola y teclas de depuración, contador
  de FPS, pantalla de pruebas, selector con todos los niveles abiertos y sistema de partículas.
- Si aparece un nombre desconocido en los datos, se registra un aviso; el original se cerraría.

## Organización del código

Los comentarios como `// 0x4b9690` indican la dirección de la función en el programa original.

| Carpeta | Contenido |
|---|---|
| `src/engine` | Ventana, dibujo con Direct3D 9, sonido, teclado y archivos |
| `src/assets` | Lectura de gráficos, animaciones, fuentes, textos y sonidos |
| `src/script` | Comportamiento de los personajes; las tablas están en `src/script/data` |
| `src/game` | Niveles, física y cámara |
| `src/ui` | Menús, indicadores en pantalla y guardado |
| `docs` | Notas técnicas (en inglés) |
| `tests`, `tools` | Pruebas y generadores |

`tools/gen_scripts.py`, `tests/compare_scripts.py` y `tests/physics_cases.py` necesitan datos o
herramientas de análisis que no se incluyen. No hacen falta para compilar.
