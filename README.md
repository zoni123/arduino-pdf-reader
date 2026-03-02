# arduino-pdf-streamer
Arduino + ST7735 PDF Streamer

## Required Libraries

Ensure the following are installed in your environment before running the `make` command:

### Linux System Dependencies
Install these via your package manager (e.g., `apt`):
* `socat`
* `poppler-utils`
* `arduino-cli`
* `gcc`

```bash
sudo apt install socat poppler-utils gcc arduino-cli
```

### Arduino Libraries
Install these via `arduino-cli lib install` or the Library Manager:
* `Adafruit ST7735 Library`
* `Adafruit GFX Library`

## Usage

### 1. Hardware Wiring
Connect your ST7735 display and button to the Arduino as defined in `main.cpp`:

### 2. Compilation & Initialization
Run the default `make` command. This will clean the environment, flash the Arduino, and start the `socat` bridge in the background:
```bash
make
```

### 3. Streaming a PDF

Once the Arduino is flashed and the bridge is active, you can stream any PDF file from your host machine.
```bash
make run FILE=path/to/your_file.pdf
```
