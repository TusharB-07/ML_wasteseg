# 🧠 AI-Based Dry/Wet Waste Segregation System

An intelligent waste classification and sorting solution using ESP32-CAM, Groq Cloud AI, and a Node.js backend.

## 📁 Project Structure
- `/backend`: Node.js Express server handling image uploads and Groq API inference.
- `/firmware`: Arduino sketch for ESP32-CAM to capture images and control the servo motor.
- `/docs`: Setup guides and system documentation.

## 🏗️ Architecture
1. **Edge:** ESP32-CAM captures image.
2. **Cloud:** Node.js server receives image.
3. **AI:** Groq Vision API classifies image as 'dry' or 'wet'.
4. **Action:** Servo motor rotates to sort waste based on AI decision.

## 🚀 Quick Start
Refer to [docs/README.md](./docs/README.md) for detailed setup instructions.
