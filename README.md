# Nano-Timer

Pomodoro retro para Windows 11 con interfaz Win32, temporizador basado en `steady_clock`, alertas con `Beep` y persistencia ligera en `config.ini`.

## Requisitos

- Windows 11
- VS Code
- `g++` compatible con C++17

## Compilación

Desde VS Code ejecuta la tarea `build nano-timer` con `Ctrl+Shift+B`.

Si prefieres compilar desde terminal, usa este comando:

```powershell
g++ -O2 -std=c++17 -mwindows -municode src/config.cpp src/input.cpp src/main.cpp src/render.cpp src/sound.cpp src/timer.cpp src/winmain.cpp -Iinclude -o build/nano-timer.exe
```

## Uso

1. Abre `build/nano-timer.exe` después de compilar.
2. Ajusta los minutos de foco, descanso corto y descanso largo en los campos de texto (de izquierda a derecha: Focus, Short, Long).
3. Pulsa `Start` para guardar la configuración y comenzar un ciclo nuevo desde Focus.
4. `Pause` congela el tiempo actual.
5. `Resume` continua el conteo pausado sin reiniciar.
6. `Reset` reinicia la cuenta del ciclo actual.

## Flujo Recomendado De Prueba

Cuando tengas una instancia abierta de `build/nano-timer.exe`, cierrala antes de recompilar para evitar que el enlazador no pueda sobrescribir el `.exe`.

1. Cierra la ventana del timer.
2. Compila de nuevo:
	- Opcion VS Code: `Ctrl+Shift+B` y elige `build nano-timer`.
	- Opcion terminal: usa el comando de compilacion de la seccion anterior.
3. Ejecuta la app otra vez:

```powershell
.\build\nano-timer.exe
```

4. Valida lo basico: `Start`, `Pause`, `Reset`, cambio de fase automatico y beep al terminar fase.

## Solucion Rapida De Errores Comunes

Si aparece este error durante build:

`cannot open output file build/nano-timer.exe: Permission denied`

Haz lo siguiente:

1. Cierra la app `nano-timer.exe`.
2. Repite la compilacion.
3. Ejecuta de nuevo `./build/nano-timer.exe` (en PowerShell usa `.\build\nano-timer.exe`).

## Release Portable (Doble Clic)

Para generar una version lista para compartir, con enfoque de tamano y autonomia, usa:

- VS Code: tarea `release nano-timer`
- Terminal (PowerShell):

```powershell
powershell -ExecutionPolicy Bypass -File scripts/make-release.ps1
```

Salida generada:

- `release/nano-timer/nano-timer.exe`
- `release/nano-timer/config.ini`
- `release/nano-timer/README.txt`
- `release/nano-timer-windows-x64.zip`

Este paquete es portable: el usuario solo descomprime y hace doble clic en `nano-timer.exe`.
El script tambien copia automaticamente DLLs del runtime de MinGW solo si existen, para maximizar compatibilidad sin inflar innecesariamente el tamano.

## Checklist De Producto Final

1. Ejecuta `release nano-timer`.
2. Prueba `release/nano-timer/nano-timer.exe` en tu PC.
3. Prueba el zip en otra PC limpia de Windows 11.
4. Verifica Start, Pause, Reset, cambio de fases y guardado de config.
5. Si todo pasa, comparte `release/nano-timer-windows-x64.zip`.

## Persistencia

Los valores se guardan en `config.ini` en la carpeta raíz del proyecto. Si existe un archivo heredado llamado `confg.ini`, la app también lo puede leer para no perder ajustes anteriores.

## Estado Actual

- Usa `std::chrono::steady_clock` para medir el tiempo.
- Tiene ventana fija y estilo retro verde.
- Actualiza la vista solo cuando cambia el segundo visible.
- Emite beep al iniciar y al terminar cada fase.
- Permite definir tiempos custom para los tres ciclos.

‎martes, ‎7‎ de ‎abril‎ de ‎2026, ‏‎13:49:50

Terminado en 14:31 del mismo día