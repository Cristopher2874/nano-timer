# 📋 Especificaciones de Software: Pomodoro Retro "Nano-Timer"

## 1. Requerimientos de Funcionalidad (User Stories)
* **Gestión de Ciclos:** El usuario podrá definir mediante un *input* numérico la duración de:
    * Tiempo de Concentración (Default: 25 min).
    * Tiempo de Descanso Corto (Default: 5 min).
    * Tiempo de Descanso Largo (Default: 15 min).
* **Control de Estado:** Botones de *Start*, *Pause* y *Reset*.
* **Alertas Acústicas:** Emisión de un tono de frecuencia (Beep) al finalizar cada ciclo para notificar el cambio de estado sin necesidad de mirar la pantalla.
* **Visualización:** Reloj en formato `MM:SS` con barra de progreso mínima.

---

## 2. Especificaciones del Sistema de Sonido (Zero-Footprint)
Para evitar el uso de archivos de audio externos, utilizaremos la **API nativa del sistema operativo**:

* **Windows:** Función `Beep(frecuencia, duración)` de `kernel32.dll`.
    * *Frecuencia:* 750 Hz para inicio / 1000 Hz para fin.
    * *Peso extra:* **0 bytes** (es una llamada al sistema).
* **Linux:** Carácter de control `\a` (ASCII Bell) o escritura en `/dev/beep`.
* **macOS:** Comando de sistema `NSBeep()`.

---

## 3. Tabla de Requerimientos Técnicos (Actualizada)

| Requerimiento | Descripción Técnica | Prioridad |
| :--- | :--- | :--- |
| **Precisión del Reloj** | Uso de `std::chrono::steady_clock` para evitar desfases si el sistema cambia la hora. | Crítica |
| **Persistencia Custom** | Almacenamiento de preferencias (tiempos custom) en un archivo `.ini` o binario de **< 1 KB**. | Alta |
| **Refresco de UI** | Renderizado condicional: Solo se actualiza la pantalla cuando el segundo cambia. | Alta |
| **Salida de Audio** | Generación de ondas cuadradas/senoidales por hardware (PC Speaker). | Media |

---

## 4. Modelado de Datos del Temporizador (RAM Optimization)
En lugar de usar objetos complejos, el estado del timer se manejará con una **Estructura de C de tamaño fijo**:

```cpp
struct TimerState {
    int total_seconds;    // Tiempo objetivo
    int elapsed_seconds;  // Tiempo transcurrido
    bool is_paused;       // Estado lógico (1 byte)
    uint8_t current_mode; // 0: Concentración, 1: Descanso
}; // Total: Aprox 12-16 bytes en memoria.
```



---

## 5. Requerimientos de Interfaz (Estética Retro)
* **Ventana:** Tamaño fijo (ej. 300x200 píxeles) para evitar cálculos de re-escalado de GPU.
* **Colores:** Paleta de 4 colores máximo (estilo GameBoy o Terminal ámbar) para reducir el uso de memoria de video.
* **Interacción:** Inputs deslizantes (*sliders*) o campos de texto validados para los tiempos custom.

## 6. Entorno de desarrollo
- Usar solo VS Code como motor y adapatar para reducir la necesidad de instalación y configuración de programas
- Windows 11