# Arduino: millis() en vez de delay() (dos LED y un pulsador sin bloqueos)

Ejemplo para Arduino Uno/Nano que hace **tres tareas a la vez**: dos LED que parpadean a ritmos distintos (500 ms y 1300 ms) y un pulsador que pausa o reanuda el parpadeo y responde al instante. No usa `delay()` para los tiempos, sino `millis()`.

![Conexión](conexion.svg)

## Materiales
- Arduino Uno o Nano
- 2 LED (cualquier color)
- 2 resistencias de 220 Ω
- 1 pulsador
- Protoboard y cables

## Conexión
| Componente | Pin Arduino |
|---|---|
| LED A (ánodo, por 220 Ω) | D12 |
| LED B (ánodo, por 220 Ω) | D13 |
| Cátodos de los LED | GND |
| Pulsador, una pata | D2 |
| Pulsador, otra pata | GND |

El pulsador usa la resistencia interna (`INPUT_PULLUP`): sin pulsar se lee HIGH y pulsado se lee LOW, así que no hace falta resistencia externa.

## Cómo funciona
Cada tarea guarda el momento de su último cambio y compara con `millis()`:

```cpp
if (ahora - anteriorA >= INTERVALO_A) {
  anteriorA = ahora;
  // cambiar el LED
}
```

La resta `ahora - anterior` con `unsigned long` sigue funcionando bien cuando `millis()` se desborda (a los ~49,7 días), por eso no se compara `ahora >= anterior + intervalo`.

## Archivos
- `millis_dos_led_pulsador/millis_dos_led_pulsador.ino`: el programa.

## Errores típicos
- Declarar los tiempos como `int`: a los 32,7 s se desbordan. Usa `unsigned long`.
- Poner un `delay()` largo en otra parte del `loop()`: vuelve a bloquear todo.
- Pulsador sin pull-up: lecturas al azar. Usa `INPUT_PULLUP` o una resistencia de 10 kΩ.

Explicación paso a paso en el blog: https://miscosasdeelectronica.blogspot.com/2026/12/arduino-millis-sin-delay.html
