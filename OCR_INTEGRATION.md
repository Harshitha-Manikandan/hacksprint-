# OCR integration for Medify

## Existing circuit in the uploaded project
The Wokwi project currently contains an ESP32 DevKit and an SSD1306 OLED:
- ESP32 3V3 → OLED VCC
- ESP32 GND → OLED GND
- ESP32 GPIO 21 → OLED SDA
- ESP32 GPIO 22 → OLED SCL
- OLED I²C address: `0x3C`

The sketch receives an ID through the Serial Monitor. This represents simulated barcode-scanner input. The original ZIP does not contain a camera, OCR engine, Flask backend, or database connection.

## Recommended OCR extension
OCR is software that converts an image into text; it is not an extra wire or a pin-level ESP32 component. Recommended flow:

1. Capture a medicine-label or prescription image using a phone, USB camera, or supported camera module.
2. Send the image over Wi-Fi/HTTP to a Flask OCR endpoint.
3. Run an OCR engine on the server, such as Tesseract through `pytesseract`.
4. Return extracted text and an uncertainty/validation status.
5. Parse the needed fields and perform a medicine-record lookup.
6. Send a short result to the ESP32 so the OLED can display it.

## Safety and scope
- This OCR flow is an integration design, not an implemented feature in the supplied sketch.
- Wokwi's current simulation still tests ID lookup via Serial Monitor; it does not simulate camera capture or OCR.
- OCR text can be misread. Treat extracted medicine names, strengths, and instructions as unverified and require human review when uncertain.
- Demo medicine records are placeholders. This prototype must not diagnose, determine clinical suitability, verify authenticity, or recommend treatment.

See `wokwi/medify_circuit_ocr.svg` for the wiring and proposed OCR flow.
