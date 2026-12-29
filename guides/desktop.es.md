# Guía de escritorio de NovaDesk

[Conectar dos equipos](#conectar-dos-equipos) · [ID y contraseña](#conectar-con-id-permanente-y-contraseña) · [Encender un equipo](#encender-un-equipo-a-distancia) · [Archivos](#enviar-y-recibir-archivos) · [Problemas](#no-se-conecta-o-algo-no-funciona) · [English guide](desktop.md)

NovaDesk es una versión modificada de FluxDesk, creado por TLK Industries (https://github.com/Fluxdeskk/FluxDesk).

Con NovaDesk usas un equipo desde otro, en la misma red o por internet, sin crear una cuenta. Esta guía explica el uso diario en Windows. La [guía en inglés](desktop.md) es más extensa e incluye Mac, Linux, los detalles técnicos y la compilación. La [guía de Teams](teams.md) también está en inglés.

En esta guía, **anfitrión** es el equipo que se comparte o al que quieres entrar, y **visitante** es el equipo desde el que lo usas.

## Conectar dos equipos

Instala la misma versión en los dos. En Windows, extrae el ZIP completo y deja los archivos y carpetas junto a **NovaDesk.exe**.

1. En el equipo que quieres usar, abre **Inicio**. En **Compartir este equipo**, elige qué puede hacer la otra persona y luego **Mostrar código**. Aparece un código de 12 dígitos.
2. En el otro equipo, abre **Inicio**, escribe el código en **Conectarse a un equipo** y elige **Conectar**.
3. Las dos pantallas muestran los mismos seis dígitos. Compáralos en el equipo que quieres usar y elige **Permitir**. Si son distintos, elige **Rechazar**.

**Usar este equipo** permite ver la pantalla, usar el mouse y el teclado, oír el sonido y copiar archivos en ambos sentidos. **Solo mirar** solo deja ver la pantalla. NovaDesk recuerda tu última elección.

**Si la otra persona está lejos**, léele el código o elige **Copiar enlace** y envíale el enlace en privado. Debe pegarlo en el mismo campo donde se escribe el código.

### Cómo funciona un código

- Cada código es nuevo y sirve mientras está en pantalla, 10 minutos como máximo. **Cancelar** lo anula al instante.
- El último dígito comprueba los demás, así que NovaDesk avisa si lo escribiste mal.
- El código solo lleva a tu equipo: la primera persona siempre necesita que elijas **Permitir**.
- Durante esa visita, hasta tres personas más pueden entrar con el mismo código sin otra pregunta. Dáselo solo a gente de confianza.
- Ningún servidor guarda la lista de códigos, y la conexión va cifrada de extremo a extremo.

### Red local o internet

En **Compartir → Cómo se conecta** eliges el camino:

| Opción | Cuándo usarla |
|---|---|
| **Cualquier red (recomendado)** | Desde casa, el trabajo u otra red. Busca un camino directo y, si no lo hay, usa un servicio de conexión. |
| **Solo la misma red** | Los dos equipos están en la misma red local. Funciona sin internet. |
| **Solo por Internet** | Para que la invitación no incluya las direcciones de tu red local. |

**Ajustes → Conexión → Conectar por Internet** está activado al principio. Si lo desactivas, solo se conectan equipos de tu misma red.

## Entrar siempre sin que nadie apruebe

Hay dos formas de entrar a tu propio equipo sin que alguien elija Permitir allí:

| Forma | Para qué conviene |
|---|---|
| Equipo permitido | Entras siempre desde los mismos equipos, sin contraseña. También sirve antes de iniciar sesión en Windows. |
| ID permanente y contraseña | Entras desde cualquier equipo con NovaDesk, como en AnyDesk. |

### Permitir un equipo para siempre

1. En el equipo al que quieres entrar, elige **Mostrar código** y escribe el código en el otro. Cuando pregunte, compara los seis dígitos, marca **Permitir siempre este equipo** y elige **Permitir**.
2. Deja NovaDesk abierto. Si cierras la ventana, sigue en segundo plano, junto al reloj de Windows. Para detenerlo del todo, sal de NovaDesk desde su icono en la bandeja.
3. Desde el otro equipo, elige **Conectar** en la tarjeta de ese equipo.

Para quitar el acceso, abre **Ajustes → Acceso → Equipos que pueden conectarse en cualquier momento** en el anfitrión y usa **Cambiar** junto al equipo. Ahí también decides si puede copiar archivos, cambiar la resolución o reiniciar el equipo sin preguntar.

El equipo permitido ve las mismas pantallas que cuando lo aprobaste. Si una pantalla ya no está o cambió, hace falta un código nuevo.

## Conectar con ID permanente y contraseña

Sirve para entrar a un equipo desde cualquier otro, sin código en pantalla y sin que nadie elija Permitir. Está desactivado hasta que tú lo activas.

1. En el equipo al que quieres entrar, abre **Ajustes → Acceso → Conectar con ID y contraseña** y elige **Configurar…**. Anota el ID de 12 dígitos, que no cambia. Escribe una contraseña dos veces, elige **Usar este equipo** o **Solo mirar**, y elige **Activar**.
2. En el otro equipo, escribe el ID en el campo del código en **Inicio**, elige **Conectar** y escribe la contraseña. Marca **Recordarla en este equipo** para entrar después con un clic desde su tarjeta.

- El equipo debe tener NovaDesk abierto, aunque sea en segundo plano, con una sesión de Windows iniciada y la pantalla desbloqueada.
- Solo entra una visita a la vez. Si hay otra sesión o una pregunta abierta, el visitante lee que el equipo está ocupado.
- La contraseña necesita al menos 8 caracteres y no puede ser solo números. Usa una larga que no uses en otro sitio: es lo único que protege tu equipo de quien conozca el ID.
- Para cambiar la contraseña, abre la misma ventana. La anterior deja de servir de inmediato, también donde estaba recordada, pero una visita en curso no se corta.
- Si olvidaste la contraseña, no se puede recuperar: pon una nueva en el equipo al que quieres entrar. El ID sigue siendo el mismo.
- **Desactivar** en esa ventana cierra este acceso.
- La contraseña no se guarda en ningún equipo. Se guarda una clave derivada de ella, protegida por tu cuenta de Windows.
- Una contraseña incorrecta no llega a nadie. Por eso el anfitrión no puede avisarte de intentos fallidos, y el visitante ve el mismo mensaje que si el equipo estuviera apagado.

## Encender un equipo a distancia

Si un equipo guardado está apagado o suspendido, su tarjeta dice **Sin conexión** y muestra **Encender**. NovaDesk envía una señal Wake-on-LAN, espera hasta tres minutos y te avisa cuando ya puedes conectarte. En los equipos a los que entras con ID, el botón aparece siempre y no hay aviso: espera un minuto y elige **Conectar**.

- Conéctate una vez mientras el equipo esté encendido, con esta versión en los dos. Así el tuyo aprende la dirección MAC que lo enciende.
- Los dos equipos deben estar en la misma red local. No funciona por internet.
- El equipo que quieres prender debe permitirlo: activa Wake-on-LAN en su BIOS o UEFI y en las propiedades de su adaptador de red en Windows.
- Si no enciende después de apagarlo, prueba a desactivar el inicio rápido de Windows. Por cable funciona mucho mejor que por Wi-Fi.
- Si estaba apagado, NovaDesk responde cuando alguien inicia sesión en Windows, salvo que configures el [acceso antes de iniciar sesión](#acceso-antes-de-iniciar-sesión-en-windows). Si estaba suspendido, responde solo.

Para un equipo sin NovaDesk, abre **Equipos → Avanzado: equipos sin NovaDesk**, guarda su dirección MAC, selecciónalo y elige **Encender**.

## Saber si un equipo está disponible

Cada tarjeta tiene una marca y una palabra debajo del nombre:

| Estado | Qué significa |
|---|---|
| **En línea** | NovaDesk está abierto allí y aceptará tu equipo. |
| **Conectado** | Ya tienes una sesión abierta. **Mostrar** trae su ventana al frente. |
| **Sin conexión** | No responde. NovaDesk está cerrado u ocupado, o el equipo está apagado, suspendido o en otra red. |
| **Sin acceso** | Ese equipo ya no permite el tuyo. Pide un código nuevo. |
| **Se necesita un código nuevo** | Ese equipo te deja entrar una vez por cada código. |
| **ID y contraseña** | Se entra con su ID y su contraseña. Solo al conectarte sabrás si está encendido. |

Debajo del estado, la tarjeta dice cuándo usaste ese equipo por última vez. Si está sin conexión, **¿Por qué?** muestra las causas más probables, en orden, y lo que puedes hacer desde aquí.

El menú **⋯** de la tarjeta permite elegir [preferencias para ese equipo](#preferencias-para-cada-equipo), cambiar el nombre, crear un acceso directo en el escritorio, encender el equipo o quitarlo de la lista.

**Mantener este equipo activo para ellos**, en **Ajustes → Acceso**, evita que el anfitrión se suspenda mientras está enchufado. La pantalla sí puede apagarse. Muchas laptops se suspenden al cerrar la tapa; eso se cambia en las opciones de energía de Windows.

## Inicio con Windows

NovaDesk se abre solo cuando inicias sesión en Windows y espera en segundo plano. Para evitarlo, desactiva **Ajustes → General → Abrir al iniciar sesión**. Si lo desactivaste desde el Administrador de tareas, NovaDesk respeta esa decisión.

Un equipo que se apaga sigue apagado hasta que alguien lo encienda. BitLocker con PIN y la contraseña de Windows también esperan a una persona.

### Acceso antes de iniciar sesión en Windows

Permite que tus equipos permitidos entren después de un reinicio, en la pantalla de inicio de sesión y con el equipo bloqueado. No funciona con el ID y la contraseña de NovaDesk, solo con equipos permitidos.

1. Permite al menos un equipo, como se explica en [Permitir un equipo para siempre](#permitir-un-equipo-para-siempre).
2. En **Ajustes → Acceso → Arranque e inicio de sesión**, elige **Configurar…** y luego **Configurar el acceso antes de iniciar sesión**. Windows pide un administrador.
3. Conéctate como siempre y escribe tu contraseña o PIN de Windows. **Enviar Ctrl+Alt+Del**, en el menú de la sesión, abre la pantalla de seguridad.

- Instala un servicio de Windows, una copia protegida de NovaDesk y una regla de firewall. **Desactivar**, en el mismo lugar, lo quita todo.
- Si después permites otro equipo o actualizas NovaDesk, elige **Actualizar el acceso antes de iniciar sesión**.
- Estas visitas también pueden usar programas que se ejecutan como administrador.

## Usar una sesión

El botón de NovaDesk en la ventana remota, o **Ctrl+Alt+M**, abre el menú de la sesión.

| Atajo | Qué hace |
|---|---|
| **Ctrl+Alt+M** | Abre el menú de la sesión |
| **F11** | Entra a pantalla completa y sale de ella |
| **Ctrl+Alt+F** | Envía un archivo o muestra su progreso |
| **Ctrl+Alt+1** a **9** | Va a una pantalla |
| **Ctrl+Alt+0** | Muestra todas las pantallas en mosaico |
| **Ctrl+Alt+S** | Muestra el rendimiento de la conexión |
| **Ctrl+Alt+G** | Retiene o suelta el mouse en los juegos |
| **Ctrl+K** | Busca herramientas, ajustes y equipos en la ventana principal |

En el anfitrión, **Cambiar a solo mirar** quita el mouse y el teclado al visitante, y **Dejar de compartir** termina la visita. En el visitante, usa **Desconectar**.

Dar permiso de mouse y teclado permite controlar todo el escritorio, aunque compartas una sola pantalla. No lo des a quien no conoces.

### Teclado y atajos

La tecla de Windows y Alt+Tab van al equipo remoto en pantalla completa, y se quedan en el tuyo cuando la sesión está en una ventana. Se cambia en **Sesiones → Teclado**. Ctrl+Alt+Supr y Windows+L siempre actúan en tu propio equipo; para enviarlos al otro, usa **Enviar Ctrl+Alt+Del**.

NovaDesk adapta las letras, los acentos y la ñ aunque los dos teclados tengan distribuciones distintas. Si algo no se escribe bien, activa **Usar la distribución de teclado local para el texto** en el menú de la sesión.

### Varias pantallas

El menú **Pantallas** permite elegir una pantalla, mostrarlas todas en mosaico o repartirlas entre tus monitores. Al minimizar una pantalla, su video se detiene y ahorra internet.

**Agregar pantalla virtual** crea una pantalla adicional en el equipo remoto, hasta cuatro, aunque no tenga otro monitor. La primera vez, Windows pide un administrador en el anfitrión. Al desconectarte desaparecen y sus ventanas pasan a la pantalla principal.

**Organizar pantallas…** cambia la posición de las pantallas del anfitrión, y **Resolución** cambia su resolución. La persona en el anfitrión debe aceptar el cambio de resolución, que vuelve al valor original al terminar la sesión.

### Trabajar con varios equipos a la vez

Usa **Sesiones → Nueva conexión** para conectarte a otro equipo sin cerrar el primero. No hay un límite fijo. **Replicar teclado y mouse** envía lo que escribes y los clics a todos a la vez; revisa bien las ventanas antes de usarlo.

Mientras compartes tu equipo, **Participantes** permite invitar a más personas y quitarles el control o la visita una por una.

## Enviar y recibir archivos

El anfitrión debe tener activado **Copiar archivos en ambos sentidos** en **Compartir**. **Usar este equipo** ya lo incluye.

- **Arrastrar y soltar:** arrastra archivos o carpetas a la ventana remota y suéltalos donde los quieras, en el escritorio o en una carpeta abierta. También puedes arrastrarlos desde la ventana remota hacia tu equipo.
- **Copiar y pegar:** copia archivos en tu equipo y pégalos con Ctrl+V en la ventana remota. Los archivos que copias en el anfitrión no se pegan en tu equipo: arrástralos o envíalos.
- **Con el menú:** elige **Enviar archivo…** o presiona Ctrl+Alt+F. Se guardan en Descargas, dentro de la carpeta NovaDesk.

NovaDesk nunca reemplaza un archivo existente ni abre los que recibe. Con esta versión en los dos equipos, un archivo puede tener hasta 1 TB. Si la conexión se interrumpe un momento, la transferencia continúa.

Para elegir la carpeta cada vez, activa **Preguntar dónde guardar cada archivo** en **Herramientas de sesión → Archivos** del equipo que recibe.

### Compartir una carpeta como unidad

En el visitante, elige **Herramientas de sesión → Archivos → Compartir una carpeta como unidad…**. Cuando el anfitrión acepta, tu carpeta aparece allí como una unidad de red y sus programas abren y guardan archivos directamente en ella mientras dura la sesión.

### Copiar y pegar texto e imágenes

El portapapeles se comparte solo: copia texto o una imagen en un equipo y pégalo en el otro. Lo que un administrador de contraseñas marca como privado solo se envía cuando lo pegas. Para dejar de compartirlo, desmarca **Sincronizar texto nuevo en ambos sentidos** en **Herramientas de sesión**. Quien solo mira no comparte el portapapeles.

### Imprimir en tu impresora

En el visitante, elige **Herramientas de sesión → Archivos → Ofrecer mis impresoras…**. El anfitrión acepta y agrega una impresora de NovaDesk. Lo que se imprime allí llega a tu equipo como PDF, con una vista previa para elegir tu impresora local. En Windows, agregar la impresora pide un administrador. El límite es de 12 páginas y 20 MB por documento.

### Dispositivos USB

El visitante puede prestar un dispositivo USB, como un lector de tarjetas o una llave de licencia. Activa **Dispositivos USB** en **Compartir → Más** antes de mostrar el código. Hace falta instalar aparte programas USB/IP para Windows: usbipd-win en el visitante y usbip-win2 en el anfitrión.

## Sonido, micrófono, chat y grabación

- **Sonido:** el anfitrión lo comparte con **Sonido de este equipo**. En el visitante, **Silenciar audio** lo silencia.
- **Micrófono:** está apagado al principio. Elige en **Compartir → Micrófonos apagados** qué sentidos permites antes de mostrar el código, y luego usa **Micrófono** en el menú de la sesión. **Cancelar eco** evita que la otra persona se oiga a sí misma.
- **Chat, pizarra y cámara:** están en **Herramientas de sesión**.
- **Grabación:** **Grabar video con sonido**, en las herramientas de la sesión, graba una pantalla durante 10 minutos como máximo. Las grabaciones aparecen en **Grabaciones** si activas su índice. Pide permiso antes de grabar.

## Imagen y velocidad

En **Ajustes → Imagen** del anfitrión eliges qué importa más. Se aplica en la siguiente sesión.

| Modo | Para qué sirve |
|---|---|
| **Equilibrado** | Trabajo diario y texto nítido con cualquier conexión. Es el modo inicial. |
| **Fluido** | Video, juegos y movimiento rápido. Usa la tarjeta gráfica. |
| **Detalle fino** | Diseño y texto fino con movimiento. Necesita una tarjeta gráfica compatible. |
| **Colores exactos** | Cada píxel exacto, en redes rápidas. |

**Si va lento**, baja **Tamaño de imagen** a 720p o 1080p y **Imágenes por segundo** a 30. Usa cable en lugar de Wi-Fi, minimiza las pantallas que no uses y deja el modo equilibrado.

El menú de la sesión muestra el camino. **Directo** es lo más rápido. **Via server** significa que los datos cifrados pasan por un servidor intermedio y puede ir más lento.

### Preferencias para cada equipo

En el menú **⋯** de una tarjeta, elige **Preferencias…** para que ese equipo se abra a su manera: en qué pantalla, en pantalla completa, sin sonido, y con un máximo de tamaño de imagen, de imágenes por segundo y de velocidad. Se aplican la próxima vez que te conectes. Sirve, por ejemplo, para bajar la calidad solo en una laptop con Wi-Fi lento.

- Los límites del otro equipo siempre se respetan: puedes pedir menos de lo que permite, no más.
- El tamaño máximo y el límite de velocidad necesitan esta versión en los dos equipos. Una versión anterior los ignora y la sesión funciona igual.
- El modo de imagen, como **Equilibrado** o **Fluido**, se sigue eligiendo en el anfitrión.

### Juegos y mandos

Para jugar, elige el modo fluido. El mouse queda retenido en la ventana cuando el juego lo oculta. Para usar mandos de juego, activa **Controles de juego** en **Compartir → Más** antes de mostrar el código. Windows pide un administrador la primera vez.

## Privacidad y permisos de administrador

### Modo de privacidad

Oscurece las pantallas del anfitrión y bloquea su teclado y mouse mientras trabajas. Actívalo en el anfitrión con **Compartir → Más → Modo de privacidad** y luego en el visitante con **Sesiones → Modo de privacidad**. Si alguien allí mantiene presionado Esc tres segundos, la sesión termina y el equipo se bloquea. Si la conexión se pierde, el equipo se bloquea antes de que las pantallas vuelvan.

### Programas que se ejecutan como administrador

Windows no deja que una visita normal controle programas de administrador, como los instaladores. En el visitante, elige **Sesiones → Pedir acceso de administrador…**. En el anfitrión, alguien elige **Permitir** y aprueba la pregunta de Windows. Dura solo esa sesión.

### Reiniciar o apagar el anfitrión

En el visitante, abre **Sesiones → Energía** y elige **Reiniciar** o **Apagar**. La persona en el anfitrión debe permitirlo. Para que un equipo guardado no pregunte, activa **Permitir controles de energía** en **Ajustes → Acceso → Cambiar** del anfitrión. Un equipo guardado vuelve a conectarse solo después del reinicio, durante 15 minutos.

## Apariencia, idioma y lectura

- **Tema:** en **Ajustes → General** puedes elegir claro, oscuro, medianoche, grafito, sepia o apto para daltonismo.
- **Idioma:** se cambia en **Ajustes → General → Idioma**. NovaDesk se abre de nuevo en el idioma elegido.
- **Letra más grande:** usa **Ajustes → Accesibilidad → Tamaño del texto**. **Más contraste** oscurece el texto y marca los bordes.
- **Buscar:** Ctrl+K encuentra cualquier herramienta, ajuste o equipo. F1 abre la ayuda.

### Opciones del menú

El menú de la izquierda muestra solo lo que usas. **Grabaciones**, **SSH** y **Teams** aparecen cuando tienen algo, y puedes mostrar u ocultar cada opción en **Ajustes → General → Opciones del menú**. Lo oculto sigue disponible con Ctrl+K.

## Copia de seguridad de los ajustes

En **Ajustes → General → Copia de seguridad de los ajustes**, elige **Guardar…** para crear un archivo y **Restaurar…** para volver a usarlo, en este equipo o en otro.

- **Incluye** la apariencia, el idioma, la imagen, la conexión, el teclado, el menú, las conexiones SSH, los equipos sin NovaDesk, y los nombres y preferencias que diste a tus equipos.
- **No incluye** contraseñas, claves, tu ID permanente, los equipos guardados ni quién puede conectarse. En un equipo nuevo tendrás que volver a conectarte una vez a cada uno con un código o con su ID. Tampoco guarda las variables de entorno de SSH, porque pueden contener contraseñas.
- Al restaurar, los ajustes vuelven a como estaban en el archivo y NovaDesk se reinicia. De las listas solo se agrega lo que falta. Primero termina las sesiones abiertas.

## Conectar equipos sin NovaDesk

- **SSH:** abre **SSH** en la barra lateral o búscalo con Ctrl+K para abrir terminales, archivos y túneles en un servidor. También funciona con tus equipos guardados que tengan un servidor SSH.
- **VNC y Escritorio remoto:** en **Equipos → Avanzado: equipos sin NovaDesk**, elige **Agregar equipo**, guarda su nombre o dirección, selecciónalo y elige **Abrir con**. Una conexión VNC sin cifrar muestra una advertencia: úsala solo en una red privada o una VPN.

## Actualizar NovaDesk

NovaDesk busca versiones nuevas en su página de GitHub. Cuando hay una, aparece **Actualización disponible** arriba. Elige **Actualizar ahora** y NovaDesk la descarga, comprueba el archivo y se reinicia al final, cuando no haya sesiones abiertas. Tus ajustes y equipos guardados se conservan. Si la versión nueva no arranca, vuelve la anterior.

Para buscarla tú, abre **Ajustes → Actualizaciones**. Para que no busque sola, desactiva **Buscar automáticamente** en esa ventana.

## No se conecta o algo no funciona

| NovaDesk dice | Qué hacer |
|---|---|
| **Este código tiene un error** | Compara el código con el de la otra pantalla. |
| **Ningún equipo muestra ese código** | Revisa que el código siga en la pantalla del otro equipo o muestra uno nuevo. |
| **Nada en esta red muestra ese código.** | La conexión por internet está desactivada, así que los dos equipos deben estar en la misma red. |
| No responde ningún equipo a este ID y contraseña | Revisa los dos datos, que NovaDesk esté abierto allí y que el equipo esté encendido y sin suspender. |
| La contraseña es correcta, pero el equipo está ocupado | Hay otra visita o una pregunta abierta en ese equipo. Espera o pide que la cierren. |

- **No se conecta:** revisa la conexión. Elige **Ayuda → Comprobar mi conexión** en los dos equipos. NovaDesk dice si otros equipos pueden llegar al tuyo y qué lo impide.
- **La red pide iniciar sesión:** en hoteles o aeropuertos, abre el navegador, inicia sesión en la red y vuelve a revisar.
- **Se cortó la conexión:** un equipo guardado sigue intentándolo 15 minutos. Una visita con código puede volver durante 2 minutos; el plazo se cambia en **Ajustes → Conexión → Tras perderse la conexión**.
- **La sesión termina al bloquear Windows:** es normal en una visita común. Para seguir con la pantalla bloqueada, configura el [acceso antes de iniciar sesión](#acceso-antes-de-iniciar-sesión-en-windows).
- **Pantalla negra o partes en negro:** comprueba que el monitor del anfitrión no esté apagado o bloqueado. Además, algunas aplicaciones protegen su contenido y Windows no permite capturarlo.
- **Registros:** **Ayuda → Mostrar archivos de registro** abre la carpeta con el registro de diagnóstico. No guarda contraseñas, códigos ni lo que escribes, pero sí nombres de equipos y direcciones IP. Revísalo antes de compartirlo.
