# UC1609 192x64 SPI Display Demo

Demo para una pantalla monocromatica UC1609 de 192 x 64 pixeles usando Arduino, U8g2 y SPI por software.

El sketch dibuja una interfaz de prueba con pantalla de arranque, diagnostico de pines, tarjetas de sensores simulados, grafica animada, indicador circular, bateria, barras de senal y mensajes por puerto serial.

## Caracteristicas

- Controlador de pantalla: UC1609.
- Resolucion: 192 x 64 pixeles.
- Comunicacion: SPI de 4 hilos por software.
- Libreria grafica: U8g2.
- Demo animada con refresco aproximado cada 80 ms.
- Salida serial a 115200 baudios para seguimiento de estado.

## Hardware

Este proyecto fue verificado compilando para una placa ESP32-S3 generica. Tambien puede adaptarse a otras placas Arduino compatibles con U8g2, siempre que los pines elegidos esten disponibles.

### Conexion de pines

| Pantalla UC1609 | Pin del microcontrolador |
| --- | --- |
| CLK | GPIO12 |
| DATA / MOSI | GPIO11 |
| CS | GPIO8 |
| DC | GPIO9 |
| RESET | GPIO10 |
| VCC | Segun el modulo de pantalla |
| GND | GND |

> Revisa el voltaje de alimentacion y los niveles logicos del modulo UC1609 antes de conectarlo. Algunos modulos trabajan a 3.3 V.

## Dependencias

- Arduino IDE o Arduino CLI.
- Core de la placa que vayas a usar, por ejemplo `esp32:esp32`.
- Libreria `U8g2`.

Instalacion con Arduino CLI:

```bash
arduino-cli lib install U8g2
arduino-cli core install esp32:esp32
```

## Estructura del proyecto

```text
.
+-- README.md
`-- UC1609_192_64_SPI_OLED/
    `-- UC1609_192_64_SPI_OLED.ino
```

## Uso con Arduino IDE

1. Abre `UC1609_192_64_SPI_OLED/UC1609_192_64_SPI_OLED.ino`.
2. Instala la libreria `U8g2` desde el Library Manager.
3. Selecciona tu placa y puerto serial.
4. Compila y carga el sketch.
5. Abre el monitor serial a `115200` baudios.

## Uso con Arduino CLI

Compilar para ESP32-S3:

```bash
arduino-cli compile --fqbn esp32:esp32:esp32s3 ./UC1609_192_64_SPI_OLED
```

Cargar a la placa, cambiando `COMx` por el puerto correspondiente:

```bash
arduino-cli upload -p COMx --fqbn esp32:esp32:esp32s3 ./UC1609_192_64_SPI_OLED
```

Abrir el monitor serial:

```bash
arduino-cli monitor -p COMx -c baudrate=115200
```

## Configuracion de la pantalla

La pantalla se inicializa con este constructor de U8g2:

```cpp
U8G2_UC1609_SLG19264_F_4W_SW_SPI u8g2(
  U8G2_R0,
  /* clock=*/ 12,
  /* data=*/ 11,
  /* cs=*/ 8,
  /* dc=*/ 9,
  /* reset=*/ 10
);
```

Para cambiar los pines, modifica los valores del constructor y manten el cableado sincronizado con esa configuracion.

Si la orientacion de la pantalla no coincide con tu montaje, cambia `U8G2_R0` por otra rotacion soportada por U8g2, como `U8G2_R1`, `U8G2_R2` o `U8G2_R3`.

## Flujo del programa

1. `setup()` inicia el puerto serial y la pantalla.
2. `drawBootScreen()` muestra una pantalla de arranque con barra de progreso.
3. `drawDiagnosticsScreen()` dibuja una grilla de diagnostico y muestra los pines SPI.
4. `loop()` actualiza la pantalla principal cada 80 ms.

## Verificacion

Compilacion probada con:

```bash
arduino-cli compile --fqbn esp32:esp32:esp32s3 ./UC1609_192_64_SPI_OLED
```

Resultado local:

- Plataforma: `esp32:esp32` version `2.0.17`.
- Libreria: `U8g2` version `2.34.22`.
- Memoria de programa: 301617 bytes.
- Memoria dinamica global: 20896 bytes.

## Notas

- El nombre de la carpeta incluye `OLED`, pero el controlador UC1609 se usa normalmente en pantallas LCD monocromaticas.
- Los valores de temperatura, PM2.5, CO2, bateria, senal y grafica son datos simulados para demostrar el renderizado.
- El sketch usa SPI por software, por lo que puede moverse facilmente a otros pines. Si necesitas mayor velocidad, puedes adaptar el constructor a SPI por hardware.


## Licenciamiento propuesto — en revisión

El esquema descrito en
[`LICENCIAMIENTO_PROPUESTO.md`](LICENCIAMIENTO_PROPUESTO.md) es una **propuesta
en revisión**. Todavía no constituye una política institucional aprobada ni una
concesión definitiva de licencia. Debe ser validado por las unidades jurídica
y de transferencia tecnológica de la Universidad del Desarrollo antes de su
adopción.

Mientras esa revisión no termine, no debe asumirse que los logos, marcas,
código, documentación o datos de este repositorio pueden reutilizarse bajo las
licencias propuestas.

**Aviso de uso:** los diseños, prototipos, software y firmware de este proyecto
se proporcionan tal como están y sin garantía, conforme a la licencia
aplicable. Su publicación no constituye certificación de seguridad,
rendimiento ni idoneidad para un uso particular. Quien fabrique, modifique,
integre u opere estos materiales fuera de una actividad expresamente
supervisada por C+/UDD debe realizar su propia evaluación técnica, de
seguridad y regulatoria. Este aviso no agrega restricciones a los derechos
concedidos por la licencia abierta.
