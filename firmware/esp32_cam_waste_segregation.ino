#include "esp_camera.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <ESP32Servo.h>
#include "config.h"

// ESP32-CAM AI-Thinker Pin Mapping
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

Servo myServo;

void setup() {
  Serial.begin(115200);
  
  // Camera configuration
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sscb_sda = SIOD_GPIO_NUM;
  config.pin_sscb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;

  // Frame size and quality
  if(psramFound()){
    config.frame_size = FRAMESIZE_QVGA; // 320x240
    config.jpeg_quality = 10;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  // Init Camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  // Connect to WiFi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");

  // Init Servo
  myServo.attach(servoPin);
  myServo.write(90); // Default middle position
}

void loop() {
  // Capture image and send to backend every 10 seconds (for testing)
  // In real implementation, you might use a proximity sensor to trigger this.
  
  captureAndSendImage();
  delay(10000); 
}

void captureAndSendImage() {
  camera_fb_t * fb = NULL;
  fb = esp_camera_fb_get();
  if(!fb) {
    Serial.println("Camera capture failed");
    return;
  }

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverName);
    
    // Setting up the multipart/form-data request
    String boundary = "---------------------------12345678901234567890";
    http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);

    // Build the body
    String head = "--" + boundary + "\r\nContent-Disposition: form-data; name=\"image\"; filename=\"image.jpg\"\r\nContent-Type: image/jpeg\r\n\r\n";
    String tail = "\r\n--" + boundary + "--\r\n";
    
    size_t totalLen = head.length() + fb->len + tail.length();
    
    Serial.println("Sending image...");
    int httpResponseCode = http.POST((uint8_t*)head.c_str(), head.length());
    // Note: Most HTTPClient implementations don't support multipart easily.
    // This is a simplified approach. For production, use a more robust multipart builder.
    // For this example, we'll send the raw image if the backend expects it, 
    // but our backend expects 'multer' (multipart).
    
    // Let's refine the POST to send as multipart:
    // ESP32 doesn't have a great native multipart builder. 
    // Alternatively, we can send raw binary and update the backend to handle raw body.
    
    // For simplicity, let's assume we use a library or manual construction.
    // Manual construction of multipart request body:
    uint8_t *buffer = (uint8_t *)malloc(totalLen);
    memcpy(buffer, head.c_str(), head.length());
    memcpy(buffer + head.length(), fb->buf, fb->len);
    memcpy(buffer + head.length() + fb->len, tail.c_str(), tail.length());

    httpResponseCode = http.POST(buffer, totalLen);
    free(buffer);

    if (httpResponseCode > 0) {
      String response = http.getString();
      Serial.println(httpResponseCode);
      Serial.println(response);
      
      handleResponse(response);
    } else {
      Serial.print("Error on sending POST: ");
      Serial.println(httpResponseCode);
    }
    http.end();
  }
  
  esp_camera_fb_return(fb);
}

void handleResponse(String jsonResponse) {
  // Simple JSON parsing (in production use ArduinoJson)
  if (jsonResponse.indexOf("\"result\":\"dry\"") != -1) {
    Serial.println("DRY waste detected. Moving servo to 180");
    myServo.write(180);
    delay(2000);
    myServo.write(90);
  } else if (jsonResponse.indexOf("\"result\":\"wet\"") != -1) {
    Serial.println("WET waste detected. Moving servo to 0");
    myServo.write(0);
    delay(2000);
    myServo.write(90);
  } else {
    Serial.println("Unknown or failed classification.");
  }
}
