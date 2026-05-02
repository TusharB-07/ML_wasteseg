# AI-Based Dry/Wet Waste Segregation System

## 🚀 Setup Instructions

### 1. Backend Setup (Cloud)
1. Go to the `backend` directory.
2. Install dependencies: `npm install`.
3. Create a `.env` file from `.env.example` and add your `GROQ_API_KEY`.
4. Deploy to Render/Railway or run locally: `node index.js`.
   - Ensure the server is publicly accessible if using it with a real ESP32.

### 2. Firmware Setup (ESP32-CAM)
1. Open `firmware/esp32_cam_waste_segregation.ino` in Arduino IDE.
2. Install the following libraries:
   - `ESP32Servo`
3. Edit `firmware/config.h`:
   - Set your WiFi `ssid` and `password`.
   - Set the `serverName` to your deployed backend URL (e.g., `https://your-app.onrender.com/analyze`).
4. Select board: **AI Thinker ESP32-CAM**.
5. Upload the code to your ESP32-CAM.

### 3. Hardware Connections
- **Camera:** Built-in to ESP32-CAM.
- **Servo Motor:** 
  - VCC -> 5V
  - GND -> GND
  - Signal -> GPIO 13 (or as configured in `config.h`)

## 🛠️ How it Works
1. The ESP32-CAM captures an image.
2. It sends the image to the Node.js backend via a POST request.
3. The backend sends the image to the **Groq Vision API** (using `llama-3.2-11b-vision-preview`).
4. Groq classifies the waste as 'dry' or 'wet'.
5. The backend returns the result to the ESP32.
6. The ESP32 actuates the servo motor:
   - **Dry:** 180 degrees.
   - **Wet:** 0 degrees.
   - Returns to 90 degrees after 2 seconds.

## 📦 Requirements
- ESP32-CAM Module
- SG90 Servo Motor
- Groq Cloud API Key
- Node.js Environment
