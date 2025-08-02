#include <WiFi.h>
#include <HTTPClient.h>
#include <arduino_secrets.h>

const char* ssid = SECRET_SSID;
const char* password = SECRET_PASS;
const String webhook_url = SECRET_WEBHOOK;

void connectToWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(100);
    Serial.print(".");
  }
    Serial.println("[WiFi] Connected");
  // Now proceed to send the image
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }
}

void sendImage(const uint8_t* imageData, size_t imageSize) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }

  HTTPClient http;
  http.begin(webhook_url);

  String boundary = "----WebKitFormBoundary7MA4YWxkTrZu0gW";
  String startRequest =
    "--" + boundary + "\r\n" +
    "Content-Disposition: form-data; name=\"file\"; filename=\"image.jpg\"\r\n" +
    "Content-Type: image/jpeg\r\n\r\n";

  String endRequest = "\r\n--" + boundary + "--\r\n";

  // Calculate total length
  int totalLength = startRequest.length() + imageSize + endRequest.length();
  // Serial.printf("Total Length: %d\n", totalLength);

  // Set headers
  http.addHeader("Content-Type", "multipart/form-data; boundary=" + boundary);
  http.addHeader("Content-Length", String(totalLength));

  // Create a buffer to hold the entire payload
  String payload = startRequest;
  payload += String((const char*)imageData, imageSize); // Append image data
  payload += endRequest;

  // Send the POST request
  int code = http.POST(payload);

  Serial.printf("HTTP Response code: %d\n", code);
  http.end();
}

void sendMessage(String content) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(webhook_url);
    http.addHeader("Content-Type", "application/json");

    String payload = "{\"content\":\"" + content + "\"}";
    int httpResponseCode = http.POST(payload);

    Serial.print("Odpowiedź Discorda: ");
    Serial.println(httpResponseCode);

    http.end();
  } else {
    Serial.println("Brak połączenia z WiFi");
  }
}
