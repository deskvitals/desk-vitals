# Widgets integrados

DeskVitals incluye seis widgets nativos integrados, todos compatibles con la creación de múltiples instancias (puedes colocarlos simultáneamente en distintas posiciones y vincularlos al equipo local o a diferentes servidores remotos). En la bandeja del sistema y en el título del widget se muestra por defecto el nombre del archivo de instancia (como `Status_1`, `Traffic_1`, `Disk_1`, `Table_1`); si defines un `"Name"` mediante «Renombrar» en el menú contextual o en el archivo de configuración, tendrá prioridad el nombre personalizado.

---

## 1. Widget de estado (`Status`)

Ideal como barra de estado permanente en el escritorio o junto a la barra de tareas, vinculado a un **único conjunto de datos**.

### Tres estilos visuales

Puedes alternar entre ellos desde el menú contextual **Estilo**:

- **Predeterminado (Barra HUD)**: Cápsula horizontal adaptativa que utiliza de forma uniforme tríos `[Etiqueta] + [Valor principal] + [Unidad pequeña inferior derecha]`. Cuando la fuente local dispone de métricas de GPU dedicada, agrupa `GPU / FPS / CPU / Memoria / Lectura-Escritura de disco / Red`; al vincular fuentes sin GPU como Linux SSH, muestra `Nombre | CPU % | Memoria usada/total | Disco usado/total | Lectura-Escritura de disco | Red`.
- **Tech**: Cápsula compacta minimalista de una sola línea, ideal para los bordes de la pantalla o la barra de tareas.
- **Tarjeta (Card)**: Panel multifila con barras de progreso horizontales, idóneo para observar tendencias de carga en un lateral del escritorio.

### Filtrado bajo demanda de métricas y subdimensiones

En el menú contextual **Mostrar** se despliegan configuraciones independientes por categoría de hardware de primer nivel (**los tres estilos —Predeterminado, Tech y Tarjeta— comparten exactamente las mismas opciones configurables y conservan automáticamente tus casillas al cambiar de estilo**; ocultar un grupo completo o desmarcar todas sus subdimensiones detiene automáticamente la recolección correspondiente en segundo plano):

- **Título / Etiquetas**: Controlan por separado la visibilidad del nombre del widget y de las etiquetas prefijo de métricas (`GPU`/`CPU`/`RAM`/`DISK`, etc., en negrita por defecto). Si el widget no está vinculado o informa un error, el título permanece visible para facilitar su identificación.
- **FPS**: Compatible con todos los estilos (Predeterminado, Tech y Tarjeta); solo despierta la recolección bajo demanda cuando se detecta un juego en primer plano y la casilla FPS está marcada. Si no se captura una tasa real de fotogramas, muestra `-` (nunca falsifica 60 FPS).
- **GPU** (GPU dedicada / fuentes locales compatibles con GPU): Casillas independientes para **Carga (%)**, **Frecuencia (MHz)**, **Temperatura (°C)** y **Potencia (W)**. En tarjetas NVIDIA la potencia viene desmarcada por defecto para mantener la estrategia ultraligera `NvAPI`; únicamente al marcar explícitamente la potencia se cambia de forma mutuamente excluyente a `NVML` bajo demanda.
- **CPU**: En fuentes de hardware local se despliegan las casillas **Carga (%)**, **Frecuencia (MHz)**, **Temperatura (°C)** y **Potencia (W)**; en fuentes remotas sin sensores se simplifica automáticamente a un único interruptor.
  - **Deshabilitación automática en gris e indicación de causa para sensores no disponibles**: Cuando no es posible leer los sensores locales de temperatura o potencia de CPU, la interfaz oculta automáticamente el hueco vacío (sin mostrar un molesto `-°C`), mientras que la opción correspondiente del menú contextual se atenúa en gris y muestra la causa exacta (en la versión de descarga directa sin controlador PawnIO muestra `Temperatura (°C) (Requiere controlador PawnIO)` junto con el acceso directo `Instalar controlador PawnIO...`; si está instalado pero sin elevación muestra `Requiere permisos de administrador`; en la versión de tienda o plataformas sin sensores muestra `Sin sensores disponibles`). Cuando el sensor vuelva a estar disponible, la opción se reactivará automáticamente.
- **Memoria / Disco** (formato de capacidad único para evitar duplicados): Permite activar/desactivar su visibilidad y elegir de forma excluyente entre **Porcentaje** y **Uso / Total**; el submenú de disco integra además interruptores independientes para **Capacidad** y **Lectura/Escritura**.
- **Red**: Casillas independientes para velocidad de **Subida** / **Bajada**; cuando solo está activa una dirección, el estilo Predeterminado pasa automáticamente al formato estándar de trío para alinearse con el resto de las métricas.

---

## 2. Widget de tráfico (`Traffic`)

Enfocado en el tráfico acumulado de la sesión de red y la distribución de velocidad en tiempo real, vinculado a un **único conjunto de datos**. El instante inicial de acumulación y los reinicios de múltiples instancias sobre la misma fuente están completamente aislados entre sí.

### Filtrado de secciones y cambio de vista

- El submenú **Mostrar** controla dos áreas de forma independiente:
  - **Resumen**: Muestra la duración de la sesión, el tráfico total, la subida/bajada acumulada, las velocidades en vivo y una barra de proporción subida/bajada; hacer clic en el botón de actualizar arriba a la derecha reinicia solo la línea base de la instancia actual sin afectar a otras instancias de la misma fuente.
  - **Procesos**: Muestra el detalle de los 5 procesos que más ancho de banda consumen. Al desmarcar **Procesos**, se detiene automáticamente en segundo plano el seguimiento por proceso `ProcessNet`.
- Hacer clic en el encabezado de la tabla de procesos alterna entre las vistas **Procesos (velocidad en vivo) / Acumulado (tráfico total de sesión)**, y permite ordenar por descarga/subida.

---

## 3. Widget de disco (`Disk`)

Enfocado en el rendimiento físico de lectura/escritura en tiempo real, la E/S acumulada de la sesión y el **Top 5 de procesos por velocidad o acumulado de lectura/escritura en disco**, vinculado a un **único conjunto de datos** y completamente aislado del widget `Traffic` en muestreadores, estadísticas de sesión y comandos de reinicio.

### Filtrado de secciones y modos interactivos

- El submenú **Mostrar** controla dos áreas de forma independiente:
  - **Resumen**: Muestra la duración de la sesión, las velocidades de lectura/escritura en vivo, los totales acumulados de la sesión, una barra bicolor de proporción lectura/escritura y los bytes totales; hacer clic en el botón de actualizar arriba a la derecha reinicia solo los acumulados de disco y la línea base de procesos de esta instancia, sin afectar al tráfico de red.
  - **Procesos**: Muestra los 5 procesos más activos en lectura/escritura de disco (en local usa los contadores no intrusivos del núcleo `GetProcessIoCounters` alineados con el rendimiento físico del disco; en Linux / NAS escanea `/proc/[pid]/io` en una sola pasada por SSH —en cuentas NAS sin privilegios `root` es necesario configurar `sudo` sin contraseña o iniciar sesión con clave `root` para leer la E/S de servicios del sistema); desmarcar **Procesos** detiene automáticamente el sondeo de `ProcessDisk`.
- Hacer clic en el encabezado «Procesos / Acumulado» alterna entre las vistas **Velocidad de lectura/escritura en vivo** y **Lectura/escritura acumulada de la sesión**; hacer clic en **Lectura / Escritura** ordena de forma ascendente o descendente.

---

## 4. Tabla general (`Table`)

Panel de comparación horizontal multihost que permite marcar y vincular simultáneamente **cualquier cantidad de conjuntos de datos locales y Linux SSH**.

- Permite seleccionar múltiples equipos para comparar desde el submenú contextual **Conjuntos de datos**.
- Permite recortar columnas de métricas en el submenú **Mostrar**: `CPU`, `Memoria`, `Descarga`, `Subida`, `Disco`, `Lectura`, `Escritura` (la columna del nombre del host permanece siempre visible).
- Haz clic en el encabezado de cualquier columna para ordenar de forma ascendente o descendente; cuando solo existe una instancia, el título predeterminado es «Resumen» localizado, y si existen instancias con el mismo nombre se distinguen automáticamente mediante el identificador de instancia o la fuente vinculada.

---

## 5. Optimizador de memoria (`Booster`)

Widget interactivo ligero en forma de esfera basado en la diferenciación universal de toque/arrastre de `BaseWidget` (`SupportsInteractiveClick`) y el gancho de animación a 60 fps (`OnAnimationFrame`).

- Se suscribe bajo demanda únicamente a `MetricField::Ram` local (porcentaje de memoria física ocupada); el arco exterior de progreso cambia de color en tiempo real según la carga.
- Mantén pulsada cualquier parte de la esfera para arrastrarla libremente; un toque en el sitio o **«Acelerar ahora»** en el menú contextual lanza la animación del cohete y limpia en segundo plano los conjuntos de trabajo inactivos de los procesos accesibles en la sesión actual, mostrando al terminar la memoria liberada.
- **Acoplamiento automático en bordes y carga por pulsación prolongada**: Al arrastrarla cerca del borde izquierdo, derecho o superior de la pantalla y soltarla, se acopla automáticamente y en reposo se contrae a una minicápsula que muestra solo el `%` de memoria en vivo y una banda de nivel; al pasar el cursor se despliega la esfera completa y mantener pulsado activa la carga presurizada con doble onda expansiva.

---

## 6. Widget de reloj (`Clock`)

Reloj de escritorio ligero y panel multizona horaria con soporte multiinstancia independiente (permite colocar y comparar a la vez la hora de varios países o ciudades).

- **Cambio de estilo**: Permite alternar entre **Reloj digital** y **Esfera analógica**.
- **Zonas horarias globales**: El menú contextual **Zona horaria** ofrece «Seguir al sistema» y 15 ciudades/regiones populares del mundo (utiliza las interfaces dinámicas de zona horaria de Windows para gestionar automáticamente el horario de verano), además de admitir desplazamientos fijos `"UTC±H(:MM)"` en la configuración.
- **Control de elementos visibles**: El submenú **Mostrar** permite activar o desactivar independientemente **Segundos**, **Día de la semana** (centrado en la mitad inferior de la esfera en modo analógico y en la línea secundaria en modo digital), **Título**, **Formato 24 horas** y **Fecha**.

---

## 7. Apariencia común y comportamiento de capas

Todos los widgets heredan un conjunto unificado de opciones de apariencia:

| Elemento de menú | Descripción |
| :--- | :--- |
| **Activar** | Alterna la visibilidad de la instancia actual; al ocultarla libera las cachés de renderizado y cancela la suscripción a los campos exclusivos de esa instancia |
| **Renombrar** | Abre un cuadro emergente ligero de una línea para personalizar el nombre visible (`Enter` confirma, `Esc` cancela; dejarlo vacío restaura el nombre de archivo como `Disk_1`) |
| **Clic transparente** | Al activarlo, los clics del ratón atraviesan directamente el widget hacia las ventanas inferiores; puede desactivarse desde el menú de la bandeja del sistema |
| **Posición (Capa)** | **Superior (`0`)**: Por encima de las ventanas normales y la barra de tareas (se oculta automáticamente ante aplicaciones a pantalla completa que no sean juegos, y permanece visible sobre juegos a pantalla completa para mostrar la superposición de FPS)<br>**Escritorio (`1`)**: Adherido a la capa del escritorio (sobre los iconos, debajo de las ventanas normales)<br>**Fondo de pantalla (`2`)**: Incrustado en la capa del fondo de escritorio (debajo de los iconos; mediante DirectComposition en Windows y `kCGDesktopWindowLevel` en macOS) |
| **Transparencia** | Ajuste de transparencia de fondo en diez niveles de `0% ~ 100%` |
| **Más -> Configuración** | Abre directamente el archivo JSON de configuración de la instancia actual; tras editarlo y guardarlo manualmente, haz clic en **Actualizar** para recargar de inmediato |
| **Más -> Exportar** | Compatible con **Exportar como PNG** (tarjeta transparente redondeada en alta definición) y **Copiar al portapapeles** (composición WYSIWYG con el fondo del escritorio, lista para pegar en chats o documentos sin tonos grises ni bordes negros) |
