#pragma once
// Each language has its own dates and attributions. Links are in Historia.md and History.md.
struct ArticleText { const wchar_t *when, *heading, *first, *second, *source; };
struct Reading { ArticleText en, es; };
struct Chapter { const wchar_t *en, *es; };
static constexpr Chapter chapters[]={
    {L"The game and its creators",L"El juego y sus autores"},
    {L"Inside the Nokia 3410",L"Los secretos del 3410"},
    {L"The search for the game",L"La búsqueda del juego"},
    {L"Credits and known issues",L"Créditos y fallos conocidos"}
};
static constexpr int perChapter=3;
static constexpr Reading readings[]={
    {
        {L"2002",
         L"A maze in your pocket",
         L"In 2002, Nokia published Munkiki’s Castles for the 3410. The goal sounds easy enough. Collect every musical note in the castle. Sometimes, though, there’s a chasm between Munkiki and that last note.",
         L"Try switching to first person. The block in your way might be just what you need to bridge the gap.",
         L"MobyGames and the tutorial in version 1.06"},
        {L"2002",
         L"Un laberinto en el bolsillo",
         L"Nokia publicó Munkiki’s Castles para el 3410 en 2002. A primera vista, basta con recoger todas las notas musicales de cada castillo. El problema es que, a veces, entre Munkiki y la última nota hay un abismo.",
         L"Prueba a mirar en primera persona. Quizá descubras que el bloque que te corta el paso también puede servirte de puente.",
         L"MobyGames y el tutorial de la versión 1.06"}
    },
    {
        {L"2002",
         L"Nokia’s commission",
         L"Nokia asked the studio IOMO to make a game for the 3410. The archive catalogue credits two programmers, Nick Reed and Nick Slaven.",
         L"Reed recalls spending about a week in Copenhagen with his colleague, whom he calls Slick. Together with Nokia’s handset engineers, they worked out how to make the game run faster.",
         L"Nick Reed’s account and the Internet Archive catalogue"},
        {L"2002",
         L"El encargo de Nokia",
         L"Nokia encargó el juego al estudio IOMO. El catálogo de las copias conservadas atribuye la programación a Nick Reed y Nick Slaven.",
         L"Reed recuerda que pasó cerca de una semana en Copenhague con su compañero, a quien llama «Slick». Allí trabajaron con los ingenieros de Nokia para que el juego se moviera con más fluidez.",
         L"Testimonio de Nick Reed y catálogo de Internet Archive"}
    },
    {
        {L"2002",
         L"Fitting a world into 32 KB",
         L"Reed remembers a limit of about 32 KB for the whole game. The handset could draw only a few hundred polygons at a time.",
         L"Even on the walk back to their hotel, the programmers were still debating which parts of the scene they could leave out without the player noticing.",
         L"Nick Reed on his time at IOMO"},
        {L"2002",
         L"¿Qué cabe en 32 KB?",
         L"Nick Reed cuenta que el juego entero debía caber en unos 32 KB. Además, el teléfono apenas podía dibujar unos cientos de polígonos a la vez.",
         L"Hasta de camino al hotel seguían pensando en qué partes de la escena podían ahorrarse. Basta imaginar un cubo. Si el jugador solo ve tres caras, ¿para qué dibujar las otras tres?",
         L"Nick Reed, recuerdos del desarrollo en IOMO"}
    },
    {
        {L"2002",
         L"The Nokia 3410",
         L"The successor to the 3310 went by the code name Dragonfly. Its screen measured just 96 × 65 pixels. Patterns of light and dark dots gave the game a sense of depth using only two colours.",
         L"The 3410 could run Java applications. One way to get the game was to visit Club Nokia using the phone’s WAP browser.",
         L"Mobile Phone Museum and GSMArena"},
        {L"2002",
         L"El Nokia 3410",
         L"El sucesor del 3310 tenía un nombre en clave, Dragonfly, y una pantalla de 96 × 65 píxeles. Con solo dos colores, el juego alternaba puntos claros y oscuros para dar sensación de profundidad.",
         L"El 3410 podía ejecutar aplicaciones Java. Quien quisiera conseguir el juego podía entrar en Club Nokia desde el navegador WAP del teléfono.",
         L"Mobile Phone Museum y GSMArena"}
    },
    {
        {L"2002",
         L"Drawing a castle",
         L"Turn a corner and the blocks shift in perspective. To draw them, the game told the phone where to place triangles and which textures to apply.",
         L"Nokia’s M3D library did that work. It was built into the handset. When someone copied the Java archive, the graphics library stayed behind.",
         L"Game code and recompileorg’s notes on FreeJ2ME"},
        {L"2002",
         L"Cómo se dibujaba un castillo",
         L"Al girar una esquina, los bloques cambian de perspectiva. Para dibujarlos, el juego le indicaba al teléfono dónde colocar los triángulos y qué textura aplicarles.",
         L"De ese trabajo se encargaba M3D, una biblioteca que Nokia había instalado en el móvil. Al copiar el archivo JAR, esa parte del juego se quedaba en el teléfono.",
         L"Código del juego y notas de recompileorg sobre FreeJ2ME"}
    },
    {
        {L"2017",
         L"A surviving copy",
         L"Some 3410s shipped with the game installed. A factory reset could wipe it out. Owners could also delete it to make room for something else.",
         L"According to dark_timur, Qwerty36078 shared a surviving copy in 2017. People could finally study the file, but they still needed a way to run it on a computer.",
         L"dark_timur on r/emulation and shy’s account"},
        {L"2017",
         L"La copia que sobrevivió",
         L"Algunos 3410 salían de fábrica con el juego instalado. Bastaba con restablecer el teléfono o borrar la aplicación para hacer sitio y la copia se perdía.",
         L"Según cuenta dark_timur, en 2017 Qwerty36078 compartió una de las copias que se habían salvado. Por fin se podía estudiar el archivo, aunque todavía faltaba una forma de jugar en el ordenador.",
         L"Relato de dark_timur en r/emulation y crónica de shy"}
    },
    {
        {L"2018",
         L"Following the error messages",
         L"Each time the game asked FreeJ2ME for a function it lacked, the emulator reported the error. For the people trying to get the game running again, each message was a clue.",
         L"The reports pointed to M3D and Texture. As recompileorg explained, implementing the missing functions brought the castles back to life outside the original phone.",
         L"recompileorg and dark_timur on r/emulation"},
        {L"2018",
         L"El rastro de los errores",
         L"Al intentar arrancar el juego en FreeJ2ME, el emulador avisaba cada vez que le faltaba una función del teléfono. Para quienes trataban de recuperar el juego, cada error era una pista.",
         L"Así localizaron las llamadas a M3D y Texture. Según explicó recompileorg, al reproducir esas funciones en el emulador volvieron a verse los castillos en tres dimensiones.",
         L"Conversación entre recompileorg y dark_timur en r/emulation"}
    },
    {
        {L"8 May 2023",
         L"Two versions resurface",
         L"According to shy’s account, a bug kept players from finishing the first copy shared online. Years later, Vanessa Summers (@VSummersNTPS) announced the recovery of versions 1.03 and 1.06.",
         L"Dates inside the files go back to 2002 and 2003. The 2023 announcement concerned releases Nokia had prepared two decades earlier.",
         L"Vanessa Summers’ announcement and shy’s account"},
        {L"8 de mayo de 2023",
         L"Dos versiones recuperadas",
         L"Según la crónica de shy, un fallo impedía terminar la partida en la primera copia que circuló por internet. Años después, Vanessa Summers (@VSummersNTPS) anunció la recuperación de las versiones 1.03 y 1.06.",
         L"Las fechas de los archivos se remontan a 2002 y 2003. En 2023 se recuperaron ediciones que Nokia ya había preparado dos décadas antes.",
         L"Anuncio de Vanessa Summers y crónica de shy"}
    },
    {
        {L"June 2023",
         L"Fifteen builds",
         L"Bs0Dd found more copies in WinTesla, a tool used to service Nokia phones. The catalogue lists eleven builds of version 1.06 and four of 1.08.",
         L"Why so many? Nokia bundled different languages together. This Windows edition uses version 1.06 pack N, which includes English, Hungarian, Polish and Romanian.",
         L"Internet Archive catalogues by Bs0Dd and Tim A."},
        {L"Junio de 2023",
         L"Quince variantes del juego",
         L"Bs0Dd encontró más copias en WinTesla, un programa de servicio técnico de Nokia. El catálogo reúne once variantes de la versión 1.06 y cuatro de la 1.08.",
         L"¿Por qué tantas? Nokia agrupaba los idiomas en paquetes. El paquete N de la 1.06, que utiliza esta edición para Windows, incluye inglés, húngaro, polaco y rumano.",
         L"Catálogos de Bs0Dd y Tim A. en Internet Archive"}
    },
    {
        {L"July and August 2023",
         L"Preservation credits",
         L"Razvan copied the full flash memory of two Nokia 3410 phones. In July, rno1 uploaded both dumps to the Internet Archive. In August, Tim A. published the JARs extracted from those copies.",
         L"Thank you to all three for preserving versions 1.03 and 1.06, and to Vanessa Summers (@VSummersNTPS) for announcing the recovery.",
         L"Internet Archive records for the flash dumps and extracted JARs"},
        {L"Julio y agosto de 2023",
         L"Quiénes conservaron el juego",
         L"Razvan hizo una copia completa de la memoria de dos Nokia 3410. En julio, rno1 depositó ambos volcados en Internet Archive. En agosto, Tim A. publicó los archivos JAR que había extraído de esas copias.",
         L"Gracias a los tres por conservar las versiones 1.03 y 1.06, y a Vanessa Summers (@VSummersNTPS) por dar a conocer su recuperación.",
         L"Fichas de los volcados y de los JAR en Internet Archive"}
    },
    {
        {L"October 2003 and February 2004",
         L"When the game stopped opening",
         L"On 24 October 2003, a Nokia 3410 owner called autogiro told the Hungarian forum Telefonguru that Munkiki had stopped opening. The phone displayed “java.io.IOException:cant get jar entry” instead of the title screen.",
         L"Four months later, Joccy also saw error messages instead of the game. Neither post identifies the version or explains what triggered the fault. We don’t know whether either player got the game working again.",
         L"Telefonguru · Nokia 3410 forum · autogiro and Joccy"},
        {L"Octubre de 2003 y febrero de 2004",
         L"El juego ya no se abría",
         L"El 24 de octubre de 2003, autogiro contó en el foro húngaro Telefonguru que Munkiki había dejado de abrirse en su Nokia 3410. En vez de la portada aparecía el mensaje «java.io.IOException:cant get jar entry».",
         L"Java no podía leer un archivo del JAR. En febrero, Joccy también contó que el juego ya no arrancaba, aunque no anotó el mensaje. Se desconoce la causa y si alguno de los dos pudo volver a jugar.",
         L"Foro del Nokia 3410 en Telefonguru · autogiro y Joccy"}
    },
    {
        {L"Reports from 2023  ·  A separate issue",
         L"The castle 15 softlock",
         L"3DJuegos reported that players could get past castle 15 in version 1.06 but were stuck there in 1.03. In a separate account, shy describes a bug that made version 1.0 impossible to finish.",
         L"In our Java tests, both 1.03 and 1.06 failed after we took the secret key. Both reopened and loaded our earlier save. The same route led to castle 16 on Windows.",
         L"3DJuegos, shy and the tests in History.md"},
        {L"Testimonios de 2023  ·  Otro problema",
         L"El bloqueo del castillo 15",
         L"Según 3DJuegos, la versión 1.03 impedía pasar del castillo 15 y la 1.06 permitía seguir. Por su parte, shy cuenta que un fallo impedía terminar la 1.0, sin precisar en qué nivel.",
         L"En nuestras pruebas con Java, la 1.03 y la 1.06 fallaron al recoger la llave secreta. Ambas volvieron a abrirse y cargaron la partida anterior. En Windows, por la misma ruta, llegamos al castillo 16.",
         L"3DJuegos, shy y las pruebas descritas en Historia.md"}
    }
};
static_assert(std::size(chapters)*perChapter==std::size(readings));
