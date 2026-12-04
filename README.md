MEDIFY

AI-Assisted Smart Medicine Identification and Information Platform

Project Domain: Healthcare Technology / Digital Healthcare
Project Type: Web Application + Hardware-Integrated System
Phase: STRIVE HACKSPRINT – Phase III Upgrade

---

1. PROJECT OVERVIEW

Medify is an AI-assisted medicine information platform designed to help people identify medicines and access relevant medicine information through barcode/QR scanning and prescription image processing.

The platform consists of two main software modules:

1. Medicine QR Scanner
2. Prescription Scanner

For Phase III, Medify is proposed to be upgraded with a physical medicine scanning kiosk. This kiosk will allow people to scan medicine packages at pharmacies, hospitals and healthcare centres.

The system combines a web application, centralized medicine database, OCR-based text extraction and a hardware scanning device to provide two methods of accessing medicine information.

2. PROBLEM STATEMENT

People often find it difficult to identify medicines and understand the information printed on medicine packaging and prescriptions.

Existing information may be difficult to locate, interpret or access conveniently.

The major problems include:

- Difficulty identifying medicines from their packaging.
- Limited understanding of medicine-related information.
- Difficulty reading handwritten or printed prescriptions.
- Time-consuming manual searching for medicine details.
- Limited availability of accessible medicine information facilities.

Medify aims to address these problems through barcode identification, prescription text extraction and a shared hardware-based scanning kiosk.

3. PROJECT OBJECTIVES

- Provide easy access to medicine-related information.
- Identify medicines through QR codes and barcodes.
- Extract medicine names from prescription images using OCR.
- Retrieve structured medicine information from a centralized database.
- Present information in a simple and understandable format.
- Introduce a hardware-integrated scanning kiosk for public access.
- Connect hardware and software through APIs.

4. SYSTEM ARCHITECTURE

Medify follows a client-server architecture.

Software architecture

Frontend → Flask Backend → Processing Modules → SQLite Database → Results

Hardware architecture

Barcode Scanner → ESP32 Controller → Wi-Fi → Flask Backend → SQLite Database → Display

Overall architecture

The website and hardware kiosk communicate with the same backend and medicine database.

Users can access the system through:

- Personal smartphones or computers.
- A physical scanning kiosk installed at selected public locations.

5. TECHNOLOGY STACK

Component| Technology| Purpose
Frontend| HTML| Web page structure
Styling| CSS| User interface design
Client-side logic| JavaScript| Scanning and interactions
Backend| Python Flask| Server-side processing
Database| SQLite| Medicine record storage
QR scanning| html5-qrcode| QR code recognition
Image processing| OpenCV| Prescription image preprocessing
OCR| Tesseract OCR| Text extraction
Text processing| Python NLP| Medicine-name identification
Communication| REST API / JSON| Frontend-backend communication
Hardware controller| ESP32 (proposed)| Hardware communication
Hardware scanning| Compatible barcode/QR module| Physical scanning
Display| OLED/LCD (proposed)| Displaying scan results

An optional LLM component may be used to simplify retrieved medicine information, subject to reliable source verification.

6. CORE SOFTWARE MODULES

MODULE 1: MEDICINE BARCODE / QR IDENTIFICATION

Purpose

To identify medicines by scanning their barcode or QR code and retrieving the corresponding medicine information.

Workflow

1. User opens the Medify website.
2. User selects the Medicine Scanner.
3. The camera scans the QR code.
4. JavaScript library html5-qrcode extracts the encoded identifier.
5. The identifier is sent to the Flask backend.
6. Flask searches the SQLite medicine database.
7. Matching medicine information is retrieved.
8. Results are displayed on the website.

Information displayed

- Medicine name.
- Active ingredients.
- General purpose.
- Common side effects.
- Warnings and precautions.
- Storage instructions.
- Manufacturing and expiry details, when available.

Expected output: The user receives available medicine information after scanning the code.

Note: Barcode or QR identification retrieves associated records. It does not independently establish medicine authenticity or quality.

MODULE 2: AI-ASSISTED PRESCRIPTION SCANNER

Purpose

To extract medicine names and readable instructions from uploaded prescription images.

Technologies

- Python Flask
- OpenCV
- Tesseract OCR
- Python NLP

Workflow

1. User opens the Prescription Scanner.
2. User uploads a prescription image.
3. Flask receives the uploaded image.
4. OpenCV preprocesses the image.
5. Preprocessing may include:
   - Image resizing.
   - Grayscale conversion.
   - Noise reduction.
6. Tesseract OCR extracts readable text.
7. Python text-processing logic identifies possible medicine names.
8. The backend searches the SQLite database.
9. Matching medicine information is retrieved.
10. Results and uncertain matches are displayed.

Expected output

- Extracted prescription text.
- Possible medicine names.
- Matching medicine information.
- Uncertain text or matches flagged for professional verification.

The system does not independently approve prescriptions, diagnose conditions or recommend dosage changes.

7. PROPOSED HARDWARE INTEGRATION

MODULE 3: SMART MEDICINE SCANNING KIOSK

Purpose

To introduce a physical medicine scanning facility in pharmacies, hospitals and healthcare centres.

Instead of asking every customer to carry a separate scanning device, Medify will provide a shared scanning kiosk.

Hardware components

Component| Function
ESP32| Main controller and Wi-Fi communication
Barcode/QR scanner module| Reads medicine identifiers
OLED/LCD display| Displays basic medicine information
Power supply| Powers the device
Connecting wires| Hardware connections
Kiosk enclosure| Holds and protects the components

A scanner module compatible with the selected ESP32 interface will be used.

Hardware workflow

1. Customer visits a pharmacy or healthcare centre.
2. Customer scans the medicine package using the kiosk.
3. The barcode scanner reads the medicine identifier.
4. ESP32 receives the scanned data.
5. ESP32 sends the identifier to the Flask backend through Wi-Fi.
6. Flask searches the existing SQLite database.
7. The backend retrieves the corresponding medicine record.
8. The result is sent back to the kiosk.
9. The kiosk display shows the available medicine information.

Role of hardware

The hardware provides a physical scanning facility, while the software performs the actual medicine identification, database retrieval and information processing.

The hardware does not independently identify medicine ingredients or determine medical safety.

8. HARDWARE-SOFTWARE COMMUNICATION

The hardware and software will communicate through HTTP-based REST API requests.

Communication flow

ESP32 → Wi-Fi → Flask REST API → SQLite → Flask Response → ESP32 → Display

Example data transfer

The ESP32 can send a JSON request containing the scanned identifier.

Example:

{
"medicine_code": "MED12345",
"source": "kiosk"
}

The Flask backend receives the identifier and searches the medicine database.

The response can contain:

{
"medicine_name": "Sample Medicine",
"ingredients": "Example ingredient",
"purpose": "Information retrieved from database",
"status": "Record found"
}

These are illustrative examples, not actual medicine records.

9. DATABASE DESIGN AND DATA STRUCTURES

SQLite is used as the centralized database.

The database stores structured medicine records and supports information retrieval for both the website and kiosk.

Proposed database tables

A. Medicine Table

Field| Description
medicine_id| Unique medicine record ID
medicine_code| Barcode/QR identifier
medicine_name| Name of medicine
ingredients| Active ingredients
purpose| General purpose
side_effects| Available side-effect information
warnings| Safety warnings
storage| Storage instructions

B. Prescription Table

Field| Description
prescription_id| Unique prescription ID
image_path| Uploaded image reference
extracted_text| OCR output
identified_medicines| Possible medicine names
verification_status| Match or review status

C. Scan History Table (proposed)

Field| Description
scan_id| Unique scan identifier
medicine_code| Scanned identifier
scan_source| Website or kiosk
timestamp| Scan date and time
result_status| Lookup result

These are proposed logical schemas; the final implementation should match the actual database.

Data structures used

- Relational tables: Store structured medicine records.
- Primary keys: Uniquely identify records.
- Foreign keys: Connect related records where required.
- Lists: Store collections of extracted medicine names.
- Dictionaries: Represent medicine information as key-value pairs.
- JSON objects: Transfer information between the frontend, backend and hardware.

10. API DESIGN

The Flask backend provides API endpoints for communication.

API Endpoint| Method| Purpose
/api/qr/scan| POST| Submit scanned QR identifier
/api/medicines/id| GET| Retrieve medicine information by ID
/api/prescription/upload| POST| Upload prescription image
/api/kiosk/scan| POST (proposed)| Receive hardware scanning data

All API responses are structured using JSON.

11. COMPLETE SYSTEM WORKFLOW

A. Website medicine scanning

User opens website
↓
Selects Medicine Scanner
↓
Scans QR code
↓
JavaScript extracts identifier
↓
Flask receives identifier
↓
SQLite database lookup
↓
Medicine information retrieved
↓
Results displayed

B. Prescription scanning

User uploads prescription
↓
Flask receives image
↓
OpenCV preprocesses image
↓
Tesseract OCR extracts text
↓
Python text processing identifies possible medicine names
↓
SQLite searches for matching records
↓
Results and uncertain matches displayed

C. Hardware kiosk scanning

Customer approaches kiosk
↓
Scans medicine barcode/QR code
↓
Scanner sends identifier to ESP32
↓
ESP32 communicates through Wi-Fi
↓
Flask backend receives identifier
↓
SQLite database lookup
↓
Information returned to hardware
↓
Kiosk display shows medicine details

12. SYSTEM VALIDATION AND ERROR HANDLING

The system should handle:

- Invalid or unsupported QR codes.
- Medicine records not found in the database.
- Unreadable prescription images.
- OCR extraction failures.
- Uncertain medicine-name matches.
- Network communication failures.
- Invalid uploaded file formats.
- Oversized image uploads.
- Hardware connection failures.

The system should flag uncertain results rather than presenting them as confirmed medical information.

13. SECURITY AND SAFETY

- Validate all uploaded files.
- Use parameterized SQL queries.
- Protect API credentials.
- Restrict access to prescription images.
- Avoid storing unnecessary personal information.
- Use secure communication between devices and backend.
- Display information from reliable, reviewed references.
- Direct uncertain prescription results to qualified healthcare professionals.

Medify is an informational platform and does not replace doctors or pharmacists.

14. EXPECTED OUTCOME

The expected outcome is a dual-access medicine information platform consisting of:

1. A responsive web application.
2. A QR/barcode-based medicine identification module.
3. An OCR-based prescription information extraction module.
4. A centralized SQLite medicine database.
5. A physical hardware-integrated scanning kiosk.
6. Communication between the kiosk and website through REST APIs.

The platform aims to improve access to medicine-related information through both personal devices and shared public scanning facilities.

15. FUTURE ENHANCEMENTS

- Integration with verified medicine information databases.
- Improved OCR accuracy for different prescription formats.
- Multilingual medicine information.
- Improved accessibility features.
- Kiosk deployment in pharmacies and healthcare centres.
- Better medicine record management.
- Secure user and administrator access.

16. PROJECT CONCLUSION

Medify combines software-based medicine identification, prescription image processing and proposed hardware integration into one platform.

By connecting a web application with a physical scanning kiosk, the project provides two convenient ways to retrieve medicine information.

Its primary goal is to make medicine-related information more accessible, understandable and convenient for the public.

---

Project Name: MEDIFY
Major Project Title: AI-Assisted Smart Medicine Identification and Information Platform
Primary Domain: Healthcare Technology / Digital Healthcare
Project Type: Software + Hardware Integration
