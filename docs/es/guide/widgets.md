# Widgets integrados

DeskMonitor incluye seis widgets integrados, cada uno compatible con la creación de múltiples instancias para que puedas colocar varias tarjetas simultáneamente y vincularlas al equipo local o a distintos servidores remotos. De forma predeterminada, los widgets muestran su nombre de instancia (como `Status_1`, `Traffic_1`, `Disk_1`, `Table_1`), o tu `"Name"` personalizado si los renombras.

---

## 1. Widget de estado (`Status`)

Ideal como barra de estado compacta junto al borde del escritorio o la barra de tareas, vinculado a un **único conjunto de datos**.

### Tres estilos visuales

Cambia de estilo en cualquier momento desde el menú contextual **Style**:

- **Default (HUD Bar)**: Píldora horizontal adaptativa que usa tríos `[Label] + [Value] + [Subscript Unit]`. Muestra `GPU / FPS / CPU / RAM / Disk I/O / Net` cuando se admiten métricas de GPU dedicada, o `Name | CPU % | RAM Used/Total | Disk Used/Total | Disk I/O | Net` en Linux SSH o fuentes sin GPU.
- **Tech**: HUD compacto minimalista de una sola línea diseñado para las esquinas de la pantalla o la barra de tareas.
- **Card**: Panel multifila con barras de progreso horizontales para vigilar las tendencias de carga del sistema.

### Filtrado de métricas y subdimensiones bajo demanda

En el submenú **Display** puedes activar o desactivar categorías de forma independiente (deshabilitar un grupo completo o todas sus subdimensiones detiene automáticamente su recolección en segundo plano):

- **Title / Labels**: Activa o desactiva de forma independiente la insignia de título del widget y las etiquetas de métricas en negrita (`GPU`/`CPU`/`RAM`/`DISK`). El título permanece visible cuando no está vinculado o al informar un error.
- **GPU** (HUD predeterminado + fuentes con GPU dedicada): Activa o desactiva de forma independiente **Load (%)**, **Clock (MHz)**, **Temperature (°C)** y **Power (W)**.
- **FPS**: Se recolecta bajo demanda únicamente cuando un juego en pantalla completa o escritorio está en primer plano y la opción FPS está habilitada.
- **CPU**: El HUD predeterminado admite **Load (%)**, **Clock (MHz)**, **Temperature (°C)** y **Power (W)**; Tech/Card y las fuentes remotas sin sensores exponen un único interruptor.
- **RAM / Disk** (formato mutuamente excluyente): Alterna la visibilidad y elige entre el formato **Percentage** o **Used / Total**.
- **Disk I/O** (estilo Card) y **Network** (casillas independientes de **Upload** / **Download**).

---

## 2. Widget de tráfico (`Traffic`)

Se centra en el tráfico de red acumulado de la sesión y el ancho de banda en vivo por proceso, vinculado a un **único conjunto de datos**. Los contadores multiinstancia y los reinicios de sesión están completamente aislados por instancia.

### Filtrado de secciones y cambio de vista

- El submenú **Display** alterna dos secciones de forma independiente:
  - **Summary**: Muestra la duración de la sesión, el volumen total, la subida/bajada acumulada, las velocidades en vivo y la barra de proporción subida/bajada. Hacer clic en el botón de actualizar en la esquina superior derecha reinicia únicamente la línea base de sesión de esta instancia.
  - **Processes**: Muestra los 5 procesos con mayor consumo de ancho de banda. Deshabilitar **Processes** detiene automáticamente el seguimiento en segundo plano de `ProcessNet`.
- Haz clic en el encabezado de la tabla para alternar entre las vistas **Process (Live Speed)** y **Total (Session Volume)**, y haz clic en los encabezados **Down / Up** para ordenar.

---

## 3. Widget de disco (`Disk`)

Se centra en el rendimiento físico de lectura/escritura del disco, la E/S acumulada de la sesión y el **Top 5 de procesos por tasa de lectura/escritura en disco o total de sesión**, vinculado a un **único conjunto de datos** y completamente aislado de `Traffic`.

### Filtrado de secciones y modos interactivos

- El submenú **Display** alterna dos secciones de forma independiente:
  - **Summary**: Muestra la duración de la sesión, el rendimiento de lectura/escritura en vivo, los totales acumulados de lectura/escritura, la barra de proporción dual y los bytes totales. Hacer clic en actualizar arriba a la derecha reinicia únicamente la línea base de sesión de esta tarjeta de disco.
  - **Processes**: Lista los 5 procesos más activos en disco (usa `GetProcessIoCounters` alineado con el rendimiento físico de disco en Windows; lee `/proc/[pid]/io` por SSH en Linux / NAS — las cuentas NAS sin privilegios root pueden requerir `sudo` sin contraseña o autenticación con clave root para inspeccionar la E/S de demonios del sistema). Deshabilitar **Processes** detiene automáticamente el sondeo de `ProcessDisk`.
- Haz clic en el encabezado izquierdo para alternar las vistas **Process / Total**, y haz clic en los encabezados **Read / Write** para ordenar de forma ascendente o descendente.

---

## 4. Tabla general (`Table`)

Panel multihost lado a lado que puede vincular **cualquier cantidad de conjuntos de datos locales y Linux SSH** simultáneamente.

- Selecciona múltiples conjuntos de datos para monitorear dentro del menú contextual **Datasets**.
- Muestra u oculta columnas en **Display**: `CPU`, `RAM`, `Down`, `Up`, `Disk`, `Read`, `Write` (la columna del nombre del host siempre permanece visible).
- Haz clic en cualquier encabezado de columna de métrica para ordenar de forma ascendente o descendente.

---

## 5. Optimizador de memoria (`Booster`)

Esfera flotante interactiva de memoria construida con diferenciación de clic/arrastre de `BaseWidget` (`SupportsInteractiveClick`) y un gancho de animación a 60 fps (`OnAnimationFrame`).

- Se suscribe únicamente al `MetricField::Ram` local, actualizando dinámicamente el color de su arco de progreso exterior según la presión de memoria.
- Arrastra cualquier parte de la esfera para moverla; haz un solo clic o elige **Boost Now** para lanzar la animación del cohete y recortar los conjuntos de trabajo inactivos de los procesos accesibles en la sesión del usuario.

- **Acoplamiento en bordes y carga prolongada**: Arrastra la esfera cerca del borde izquierdo, derecho o superior para acoplarla automáticamente; en reposo se pliega en una minicápsula con el `%` de RAM y barra de carga. Se despliega al pasar el cursor y al mantener pulsado carga un lanzamiento con doble onda expansiva.

---

## 6. Widget de reloj (`Clock`)

Reloj de escritorio ligero con soporte multiinstancia para comparar horarios de distintas ciudades.

- **Cambio de estilo**: Alterna entre modo **Digital** y **Esfera analógica**.
- **Zonas horarias globales**: El submenú **Zona horaria** incluye **Seguir al sistema** y 15 ciudades populares con horario de verano automático, además de desplazamientos fijos `"UTC±H(:MM)"` en JSON.
- **Opciones de visualización**: Activa o desactiva de forma independiente **Segundos**, **Día de la semana**, **Título**, **Formato 24 h** y **Fecha**.

---

## 7. Apariencia común y capas de ventana

Todos los widgets comparten un conjunto coherente de controles de apariencia:

| Elemento de menú | Descripción |
| :--- | :--- |
| **Enable** | Muestra u oculta esta instancia de widget (ocultarla libera los búferes de renderizado y limpia las suscripciones exclusivas) |
| **Rename** | Abre una ventana emergente de renombrado en línea (`Enter` confirma, `Esc` cancela, vacío restaura el nombre predeterminado de instancia como `Disk_1`) |
| **Click-Through** | Permite que los clics del ratón atraviesen el widget hacia las ventanas subyacentes; desactívalo desde el menú de la bandeja del sistema |
| **Position (Layer)** | **Topmost (`0`)**: Por encima de las ventanas normales y la barra de tareas (se oculta automáticamente en pantalla completa)<br>**Desktop (`1`)**: Adjunto a la capa del escritorio (por encima de los iconos, debajo de las ventanas normales)<br>**Wallpaper (`2`)**: Incrustado debajo de los iconos del escritorio mediante DirectComposition |
| **Opacity** | Preajustes de opacidad de fondo de `0% ~ 100%` |
| **Scale** | Escalado de interfaz `100%`, `125%`, `150%` sincronizado con el DPI del monitor |
| **Config / Refresh** | Abre el archivo de configuración JSON de esta instancia; haz clic en **Refresh** para recargar los cambios de inmediato |
