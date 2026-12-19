<div align="center">

# 🏝️ cub3D

**Un motor 3D en primera persona escrito en C, con raycasting al estilo Wolfenstein 3D.**

![C](https://img.shields.io/badge/C-gnu89-00599C?style=for-the-badge&logo=c&logoColor=white)
![MiniLibX](https://img.shields.io/badge/MiniLibX-X11-F2C14E?style=for-the-badge)
![Linux](https://img.shields.io/badge/Linux-FCC624?style=for-the-badge&logo=linux&logoColor=black)
![42](https://img.shields.io/badge/42-cursus-000000?style=for-the-badge&logo=42&logoColor=white)

<img src="docs/gameplay.gif" alt="Partida: caminar, disparar, recargar, abrir una puerta, golpear y ver el mapa" width="720">

[Qué es](#-qué-es) · [Características](#-características) · [Instalación](#-instalación) · [Controles](#-controles) · [Mapas](#%EF%B8%8F-crea-tu-propio-mapa) · [Cómo funciona](#-cómo-funciona) · [Estructura](#-estructura-del-proyecto)

</div>

---

## 📖 Qué es

**cub3D** es un proyecto del cursus de [42](https://42.fr). Lee un mapa 2D de un archivo de texto `.cub` y lo convierte en un mundo 3D que puedes recorrer en primera persona. No usa OpenGL ni ningún motor: cada píxel se calcula en la CPU y se escribe en una imagen de [MiniLibX](https://github.com/42Paris/minilibx-linux), la librería gráfica de 42.

Sobre esa base, esta versión añade una ambientación de isla tropical, puertas, armas animadas, inventario, estamina, minimapa y un menú de pausa con ajustes.

> [!NOTE]
> Es un motor para explorar: no hay enemigos, los disparos y los golpes son solo animaciones y no hay sonido.

---

## ✨ Características

| | Característica | Detalle |
|:-:|---|---|
| 🧱 | **Paredes con textura** | Una textura distinta para cada orientación: norte, sur, este y oeste |
| 🏖️ | **Suelo y cielo** | Arena con perspectiva y oscurecimiento por distancia, y cielo en degradado, teñidos con los colores del mapa |
| 🚪 | **Puertas** | Se abren y se cierran con `E`, con un aviso en pantalla al mirarlas de cerca |
| 🔫 | **Glock** | 17 balas, retroceso, fogonazo y recarga animada de 34 fotogramas |
| 👊 | **Puños** | Golpes alternos con la derecha y la izquierda |
| 🎒 | **Inventario** | 5 huecos con animación al cambiar de arma (los huecos 3 a 5 están vacíos) |
| 🏃 | **Sprint y estamina** | La barra se gasta al correr y se recupera al descansar |
| 🗺️ | **Minimapa y mapa completo** | Minimapa con desplazamiento suave y mapa a pantalla completa con `TAB` |
| ⏸️ | **Menú de pausa** | Sensibilidad del ratón, teclas de movimiento y mira personalizable |
| ⏱️ | **Velocidad estable** | El movimiento depende del tiempo real, no de los FPS, y en diagonal no se va más rápido |

---

## 📸 Galería

<table>
  <tr>
    <td width="50%" align="center"><img src="docs/start.png" alt="Inicio de la partida"><br><b>Punto de inicio</b></td>
    <td width="50%" align="center"><img src="docs/fire.png" alt="Disparo con la Glock"><br><b>Disparo con fogonazo</b></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/door.png" alt="Puerta con el aviso Press E"><br><b>Puerta interactiva</b></td>
    <td align="center"><img src="docs/bigmap.png" alt="Mapa a pantalla completa"><br><b>Mapa completo (<code>TAB</code>)</b></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/settings.png" alt="Menú de ajustes"><br><b>Ajustes y teclas</b></td>
    <td align="center"><img src="docs/crosshair.png" alt="Editor de la mira"><br><b>Editor de la mira</b></td>
  </tr>
  <tr>
    <td align="center"><img src="docs/fists.png" alt="Golpe con los puños"><br><b>Puños</b></td>
    <td align="center"><img src="docs/pause.png" alt="Menú de pausa"><br><b>Menú de pausa</b></td>
  </tr>
</table>

---

## 🚀 Instalación

### 1. Requisitos

Linux con servidor gráfico X11 (o XWayland), `gcc`, `make` y las cabeceras de X11. La ventana es de **1920×1080** fijos, así que conviene una pantalla de al menos ese tamaño.

```bash
# Debian / Ubuntu
sudo apt install build-essential libx11-dev libxext-dev libxrandr-dev
```

MiniLibX y Libft ya vienen incluidas en el repositorio y se compilan solas.

### 2. Clonar y compilar

```bash
git clone https://github.com/robercarpio/cub3d.git
cd cub3d
make
```

### 3. Jugar

```bash
./cub3D maps/map.cub
```

> [!IMPORTANT]
> Ejecútalo **desde la raíz del repositorio**: las imágenes se cargan con rutas relativas (`img/...`).

### Reglas del Makefile

| Comando | Qué hace |
|---|---|
| `make` | Compila Libft, MiniLibX y el juego |
| `make clean` | Borra los objetos |
| `make fclean` | Borra los objetos y el ejecutable |
| `make re` | Recompila todo desde cero |

---

## 🎮 Controles

| Tecla | Acción | ¿Configurable? |
|:-:|---|:-:|
| `W` `A` `S` `D` | Moverse | ✅ |
| `Shift` izquierdo | Correr (gasta estamina) | ✅ |
| Ratón | Girar la cámara | Sensibilidad de 1 a 20 |
| `←` `→` | Girar la cámara con el teclado | — |
| Clic izquierdo | Disparar o golpear | — |
| `R` | Recargar | — |
| `1` … `5` | Elegir hueco: `1` puños, `2` Glock | — |
| `E` | Abrir o cerrar la puerta que miras | — |
| `TAB` (mantener) | Ver el mapa completo | — |
| `ESC` | Pausa, o volver atrás en el menú | — |

Para salir, pulsa `ESC` → **Leave game** o cierra la ventana.

### 🧪 Recorrido de prueba

1. Arranca con `maps/map.cub` y mueve el ratón para girar.
2. Mantén `Shift` mientras avanzas hasta vaciar la barra: no podrás volver a correr hasta recuperar un 30 %.
3. Dispara unas balas y pulsa `R`. Si vacías el cargador, otro clic también recarga.
4. Pulsa `1` y haz clic varias veces para alternar los puños.
5. Mantén `TAB`, busca la casilla naranja (la puerta) y ve hasta ella. Ábrela con `E`.
6. Pulsa `ESC` → **Settings** para cambiar teclas y sensibilidad, y **Crosshair** para la mira.

### 🎯 Opciones de la mira

| Opción | Valores |
|---|---|
| **Style** | Cross · Dot · Cross + dot · Circle · T-shape |
| **Color** | White · Red · Green · Yellow · Cyan · Pink |
| **Size** | De 1 a 10 |
| **Outline** | On / Off |

Los ajustes duran hasta que cierras el juego; no se guardan en disco.

---

## 🗺️ Crea tu propio mapa

Un archivo `.cub` tiene una cabecera, con las texturas y los colores, y después el mapa.

```text
NO ./img/island/bamboo.xpm
SO ./img/island/planks.xpm
WE ./img/island/rock.xpm
EA ./img/island/thatch.xpm

F 236,212,160
C 96,178,235

1111111111
1000000001
1000110001
10001D1111
1000000001
10N0000001
1111111111
```

### Cabecera

| Clave | Significado |
|:-:|---|
| `NO` `SO` `WE` `EA` | Textura XPM de las paredes que ves al mirar al norte, sur, oeste y este |
| `F` | Color del suelo en `R,G,B` (de 0 a 255) |
| `C` | Color del cielo en `R,G,B` (de 0 a 255) |

### Casillas

| Carácter | Significado | En el mapa |
|:-:|---|:-:|
| `1` | Pared | 🟩 |
| `0` | Suelo | 🟨 |
| `D` | Puerta cerrada | 🟧 |
| `N` `S` `E` `W` | Posición inicial, mirando al norte, sur, este u oeste | 🔺 |
| espacio | Exterior (mar) | 🟦 |

### Reglas

- El archivo debe terminar en `.cub`.
- El mapa tiene que estar **rodeado de paredes**: ninguna casilla transitable puede tocar el exterior.
- Debe haber **exactamente una** posición inicial. La letra indica hacia dónde miras al empezar.
- Las cuatro texturas son obligatorias. Texturas y colores pueden ir en cualquier orden, siempre antes del mapa.
- Las texturas de pared deben ser XPM de **64×64 píxeles**.

### Texturas incluidas

<div align="center">

| Bambú | Tablones | Roca | Paja | Puerta | Arena |
|:-:|:-:|:-:|:-:|:-:|:-:|
| <img src="docs/tex_bamboo.png" width="96" alt="Bambú"> | <img src="docs/tex_planks.png" width="96" alt="Tablones"> | <img src="docs/tex_rock.png" width="96" alt="Roca"> | <img src="docs/tex_thatch.png" width="96" alt="Paja"> | <img src="docs/tex_door.png" width="96" alt="Puerta"> | <img src="docs/tex_sand.png" width="96" alt="Arena"> |
| `bamboo.xpm` | `planks.xpm` | `rock.xpm` | `thatch.xpm` | `door.xpm` | `sand.xpm` |

</div>

Están en `img/island/`. La puerta y la arena son fijas; en `img/` hay además cuatro paredes alternativas, de `wall1.xpm` a `wall4.xpm`.

---

## 🧠 Cómo funciona

### Del archivo a la pantalla

```mermaid
flowchart TD
    A["Archivo .cub"] --> B["Cargar texturas y colores"]
    B --> C["Construir el mapa y situar al jugador"]
    C --> D{"¿Mapa válido y cerrado?"}
    D -- No --> E["Mensaje de error y salida"]
    D -- Sí --> F["Abrir la ventana"]
    F --> G["Actualizar: movimiento, estamina, arma, puertas"]
    G --> H["Dibujar cielo y arena"]
    H --> I["Lanzar un rayo por columna y dibujar paredes"]
    I --> J["Dibujar arma, HUD, mapa y menú"]
    J --> K["Enviar la imagen a la ventana"]
    K --> G
```

### Raycasting con DDA

Para cada una de las 1920 columnas de la pantalla:

1. **Se lanza un rayo** desde el jugador. Su dirección combina el vector de visión y el plano de cámara, que mide 0,66 y da un campo de visión de unos 67°.
2. **El algoritmo DDA** avanza de casilla en casilla hasta tocar una pared o una puerta cerrada.
3. **Se calcula la distancia perpendicular** al plano de cámara, no la distancia directa. Así se evita el efecto «ojo de pez».
4. **Se obtiene la altura** de la pared: `altura = alto_pantalla / distancia`.
5. **Se dibuja la franja** con la columna de la textura que corresponde al punto de impacto.

```text
        Vista desde arriba                  Lo que ves

      1 1 1 1 1 1 1 1 1                ┌───────────────────┐
      1 . . \ | / . . 1                │       cielo       │
      1 . . .\|/. . . 1       ──▶      │█▇▆▅▄▄▄▄▄▄▄▄▄▄▅▆▇█│
      1 . . . P . . . 1                │       arena       │
      1 1 1 1 1 1 1 1 1                └───────────────────┘
```

### Otros detalles técnicos

- **Mapa cerrado:** un relleno por inundación (*flood fill*) parte del exterior. Si llega al suelo, el mapa está abierto y se rechaza.
- **Suelo:** usa coordenadas en coma fija y una tabla de colores por fila, sin operaciones en coma flotante por píxel.
- **Colisiones:** los ejes X e Y se comprueban por separado, y por eso el jugador se desliza por las paredes.
- **Sprites:** el arma admite rotación y escala. Los sprites sin rotar usan un camino de dibujo más rápido.
- **Animación:** el balanceo avanza con la distancia recorrida, así que los pasos encajan con la velocidad.

<div align="center">

| Recarga (34 fotogramas) | Golpe (10 fotogramas) |
|:-:|:-:|
| <img src="docs/anim_reload.gif" alt="Animación de recarga" width="390"> | <img src="docs/anim_punch.gif" alt="Animación de golpe" width="239"> |

</div>

### Valores que puedes ajustar

Están en [`inc/structs.h`](inc/structs.h). Recompila con `make` después de cambiarlos.

| Constante | Valor | Efecto |
|---|:-:|---|
| `MOVE_SPEED` / `RUN_SPEED` | 2.6 / 4.6 | Casillas por segundo al andar y al correr |
| `STAMINA_DRAIN` | 3.0 | Segundos de sprint con la barra llena |
| `STAMINA_DELAY` / `STAMINA_REGEN` | 0.8 / 2.5 | Segundos de espera y de recarga completa |
| `DOOR_REACH` | 1.6 | Alcance para abrir puertas, en casillas |
| `MAG_SIZE` | 17 | Balas por cargador |
| `FIRE_DELAY` | 0.15 | Segundos mínimos entre disparos |

---

## 📁 Estructura del proyecto

```text
cub3d/
├── main.c              Punto de entrada
├── Makefile
├── inc/                cub.h (prototipos) y structs.h (tipos y constantes)
├── maps/               Mapa de ejemplo
├── img/
│   ├── island/         Texturas de la isla y avisos de las puertas
│   ├── ui/             Fuentes del texto
│   └── weapon/         Sprites de la Glock, la recarga y los puños
├── src/
│   ├── play.c          Inicialización y ventana
│   ├── game_loop.c     Bucle principal y tiempo por fotograma
│   ├── parse/          Validación del archivo y del mapa
│   ├── process_map/    Colores, mapa, cielo y arena
│   ├── raycast/        Algoritmo DDA y proyección
│   ├── render/         Paredes, HUD y mira
│   ├── textures/       Carga de imágenes XPM
│   ├── movement/       Jugador, colisiones, puertas y estamina
│   ├── inputs/         Teclado y ratón
│   ├── minimap/        Minimapa y mapa completo
│   ├── weapon/         Armas, animaciones e inventario
│   ├── ui/             Menú de pausa, ajustes y texto
│   ├── aux/            Utilidades de memoria y archivos
│   ├── gnl/            get_next_line
│   └── Libft/          Librería propia de C
├── mlx/                MiniLibX para Linux
├── MDs/                Notas de desarrollo
└── docs/               Imágenes de este README
```

### Notas de desarrollo

- [Arreglo del renderizado y plano de cámara](MDs/rendering_fix.md)
- [Comparación de las funciones de raycasting](MDs/raycast_comparison.md)
- [Paredes dibujadas sobre el minimapa](MDs/minimap_overlap_fix.md)
- [Ocultar el cursor](MDs/hide_cursor.md)

---

## 🩺 Solución de problemas

| Síntoma | Causa y solución |
|---|---|
| `Invalid map file` | Falta el argumento o el archivo no termina en `.cub` |
| `Invalid characters in the map` | Hay un carácter no permitido, como un tabulador, o una clave de cabecera mal escrita |
| `exactly one player` | El mapa no tiene posición inicial o tiene más de una |
| Muestra `mal` y se cierra | El mapa no está cerrado por paredes (`bien` indica que es válido) |
| `Missing wall texture` | Falta alguna de las claves `NO`, `SO`, `WE` o `EA` |
| `Texture must be 64x64` | Una textura de pared tiene otro tamaño |
| `Could not load texture` | La ruta no existe o no lo ejecutas desde la raíz del repositorio |
| `X11/... No such file` al compilar MiniLibX | Faltan las librerías de desarrollo: repasa los [requisitos](#1-requisitos) |

### Limitaciones conocidas

- Los colores `F` y `C` no se validan: si faltan o están incompletos se usa negro, y los valores fuera de 0 a 255 no dan error.
- El tamaño de la ventana es fijo.

---

## 👥 Autores

Proyecto desarrollado en pareja para 42:

- **Rober Carpio** · [@robercarpio](https://github.com/robercarpio)
- **Manuel** · [@manupoons](https://github.com/Manupoons)

MiniLibX pertenece a 42 y se distribuye con su propia [licencia](mlx/LICENSE).

<div align="center">
<br>

**¿Te ha gustado? Deja una ⭐ en el repositorio.**

</div>
