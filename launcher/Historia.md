# Munkiki’s Castles · Historia y fuentes

Abre **Historia del juego** en el menú principal o en **Opciones**. También puedes pulsar **H**. Muévete por el índice con la cruceta o las flechas y abre un artículo con **A** o **Intro**. Para pasar de página, pulsa izquierda o derecha. **B** o **Esc** te devuelve al índice. Puedes cambiar de idioma con **Y** o **C** sin perder la página.

## Un castillo en 96 × 65 píxeles

En 2002, Nokia publicó para el 3410 un juego en el que un pequeño mono debía recoger notas musicales en castillos de tres dimensiones. La dificultad se entiende al ver la primera nota fuera de alcance. Un bloque puede cerrar el paso, servir de escalón o convertirse en un puente. Girar la cámara ayuda a decidir qué hacer con él. [Ficha de MobyGames](https://www.mobygames.com/game/157894/munkikis-castles/)

Nokia encargó el desarrollo a IOMO. El [catálogo de los paquetes de fábrica](https://archive.org/details/Munkiki) atribuye la programación a Nick Reed y Nick Slaven. Reed recuerda una semana de trabajo en Copenhague junto a un compañero al que llama «Slick» y los ingenieros del teléfono. Incluso de camino al hotel seguían dándole vueltas a qué polígonos podían ahorrarse. Apenas disponían de 32 KB para el juego y solo podían dibujar unos cientos de polígonos a la vez. [Recuerdos de Nick Reed](http://www.radivarl.com/work/2002.php) y [trayectoria profesional](http://www.radivarl.com/work/index.php)

El Nokia 3410, conocido internamente como Dragonfly, tenía una pantalla monocroma de 96 × 65 píxeles. Admitía aplicaciones Java y permitía descargar juegos desde Club Nokia mediante WAP. La fotografía del marco opcional procede de la [colección del Mobile Phone Museum](https://www.mobilephonemuseum.com/phone-detail/nokia-3410).

## Cómo se recuperó el juego

- **2017.** Según dark_timur, Qwerty36078 compartió una de las copias que aún se conservaban. El archivo JAR dependía de las funciones gráficas del propio móvil. [Ficha de la primera copia](https://archive.org/details/munkiki-castles)
- **2018.** En FreeJ2ME, los avisos del emulador permitieron identificar qué funciones de M3D y Texture faltaban para dibujar los castillos. [Conversación entre dark_timur y recompileorg](https://www.reddit.com/r/emulation/comments/8iqq5k/comment/dzxdoqw/)
- **Mayo de 2023.** Vanessa Summers ([@VSummersNTPS](https://twitter.com/VSummersNTPS/status/1655636765896499225)) anunció la recuperación de las versiones 1.03 y 1.06. [Crónica de shy](https://www.shy.center/p/munkikis-castles-review)
- **Junio de 2023.** Bs0Dd encontró en WinTesla, el programa de servicio técnico de Nokia, paquetes con distintas combinaciones de idiomas. Se catalogaron once de la 1.06 y cuatro de la 1.08. [Catálogo de fábrica](https://archive.org/details/Munkiki) y [lista de las quince variantes](https://archive.org/details/munkikis-castles-15-builds-v1.06-v1.08)
- **Julio y agosto de 2023.** Razvan hizo dos volcados completos de memoria con kNok-Phoenix, una herramienta de Lead. En julio, rno1 archivó los volcados. En agosto, Tim A. publicó los JAR extraídos. [Créditos de los volcados](https://archive.org/details/munkikiscastles_1.03_1.06_fullflash) y [registro de la extracción](https://archive.org/details/munkikis-castles-v-1.03-v-1.06)

Gracias a quienes conservaron los teléfonos, compartieron sus copias y documentaron cada paso. Las fechas de 2023 corresponden a la recuperación de versiones que Nokia ya había preparado dos décadas antes.

## El juego ya no se abría

El problema aparecía al elegir **Abrir** en el teléfono. En lugar de la portada de Munkiki aparecía un mensaje de error. Dos usuarios del foro húngaro Telefonguru dejaron constancia de lo que veían en sus Nokia 3410.

- **24 de octubre de 2003.** [autogiro](https://www.telefonguru.hu/keszulekek/keszulek-guru_nokia_3410.asp#:~:text=Sajna%20elszarodott%20a%20Munkikim) explicó que Munkiki había dejado de funcionar. Al intentar abrirlo se encontraba con `java.io.IOException:cant get jar entry`. También mencionó problemas con otro juego descargado.
- **23 de febrero de 2004.** [Joccy](https://www.telefonguru.hu/keszulekek/keszulek-guru_nokia_3410.asp#:~:text=nem%20akar%20rajta%20ind%C3%BAlni%20a%20Munkiki) contó que al intentar abrir Munkiki en su 3410 aparecían varios mensajes en pantalla. No transcribió los mensajes, así que no sabemos si veía el mismo error.

El primer aviso indica que Java no pudo leer un elemento del JAR. Ninguno de los dos mensajes identifica la versión del juego ni aporta una explicación del fallo. Tampoco sabemos si los afectados lograron recuperarlo. **No hay pruebas de que una partida dañada, un nivel concreto o una acción del jugador lo desencadenaran.**

Los mensajes están en el [hilo del Nokia 3410](https://www.telefonguru.hu/keszulekek/keszulek-guru_nokia_3410.asp). Si el navegador no salta al comentario, busca los alias «autogiro» y «Joccy» y comprueba la fecha.

## Otro problema distinto en el castillo 15

Un *softlock* deja el juego en marcha, pero impide avanzar. En el caso de Munkiki hay dos relatos que conviene leer por separado.

- El 15 de mayo de 2023, [Abelardo González en 3DJuegos](https://www.3djuegos.com/moviles/noticias/tu-le-dabas-al-snake-tu-nokia-unos-pocos-privilegiados-tenian-este-juego-casi-perdido-ahora-tu-tambien-puedes-jugarlo-gratis) situó el bloqueo en el nivel 15 de la versión **1.03**. Según el artículo, con la **1.06** se podía pasar de nivel.
- El 26 de agosto, [shy](https://www.shy.center/p/munkikis-castles-review) escribió que era imposible terminar la **1.0** que circulaba antes del hallazgo. No precisó el nivel ni describió cómo provocar el fallo.

### Qué cambió en el mapa

Comparamos las copias locales etiquetadas como 1.00, 1.03 y 1.06. La primera se identifica como «1» en el manifiesto. Las tres contienen 30 castillos y seis escenas de demostración. **Solo cambia el castillo 15.** Su registro pasa de 54 a 56 bytes al contar el identificador. Desde la 1.03, el bloque situado bajo la llave secreta, en la casilla (4, 0, 9), tiene activado el movimiento.

La 1.03 y la 1.06 del paquete N comparten los ocho archivos de datos que comparamos, incluidos los mapas. El código Java sí cambia. La comparación de mapas por sí sola no permite explicar el bloqueo.

### La ruta de la llave · Contiene pistas

En **Opciones → Partida → Elegir nivel**, elige el 15 para empezar una partida en ese castillo. Al apartar los bloques que hay sobre el ascensor, Munkiki puede subir hasta la llave secreta.

En las pruebas con los JAR originales sobre el entorno Java de este proyecto, Munkiki recogió la llave y el juego intentó consultar una casilla por encima del mapa. Tanto la **1.03** como la **1.06** lanzaron la misma excepción al leer la posición 2196 de una tabla de 2048 elementos. En la edición nativa para Windows, el motor toleró la excepción y Munkiki llegó al **castillo 16** con la llave.

Antes de subir al ascensor guardamos la partida al principio del nivel. Tras el error, abrimos de nuevo cada JAR en un proceso independiente, sin borrar datos. **Ambos arrancaron y permitieron continuar la partida guardada.** Esta ruta no reprodujo el fallo de apertura descrito en Telefonguru. Tampoco demuestra que la excepción sea la causa del bloqueo del que hablaba 3DJuegos. Queda por comprobar qué ocurría en el hardware original.

En el proyecto fuente, `test/compare_maps.py` compara los mapas, `test/check_castle15.py` reproduce la ruta en Java y `test/pad.py` la recorre en Windows con un mando simulado. Las pruebas usan perfiles independientes y requieren los archivos del juego correspondientes.
