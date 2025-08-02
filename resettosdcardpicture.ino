#include "esp_camera.h"
#include "Arduino.h"
#include <EEPROM.h>            // read and write from flash memory
#include "discord_handler.h"
#include "soc/soc.h"           // Disable brownour problems
#include "soc/rtc_cntl_reg.h"  // Disable brownour problems
#include "driver/rtc_io.h"
// Define the number of bytes you want to access
#define EEPROM_SIZE 1

// Pin definition for CAMERA_MODEL_AI_THINKER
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

#define WAKEUP_PIN     GPIO_NUM_13
#define FLASH_PIN     GPIO_NUM_4
#define BATTERY_INPUT_PIN     GPIO_NUM_14

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); // Disable brownout detector
  pinMode(FLASH_PIN, OUTPUT);
  pinMode(BATTERY_INPUT_PIN, INPUT); 
  
  Serial.begin(115200);
  // Check wakeup reason
  esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_cause();
    switch (wakeup_reason) {
      case ESP_SLEEP_WAKEUP_EXT0:
        Serial.println("Wakeup caused by external signal using EXT0");
        break;
      case ESP_SLEEP_WAKEUP_EXT1:
        Serial.println("Wakeup caused by external signal using EXT1");
        break;
      case ESP_SLEEP_WAKEUP_TIMER:
        Serial.println("Wakeup caused by timer");
        break;
      case ESP_SLEEP_WAKEUP_TOUCHPAD:
        Serial.println("Wakeup caused by touchpad");
        break;
      case ESP_SLEEP_WAKEUP_ULP:
        Serial.println("Wakeup caused by ULP program");
        break;
      case ESP_SLEEP_WAKEUP_UNDEFINED:
      default:
        Serial.println("Wakeup was not caused by deep sleep");
        break;
    }
  // Measure the battery voltage
  int raw = analogRead(BATTERY_INPUT_PIN);
  float voltage = (raw / 4095.0) * 3.3 * 2.26;

  connectToWiFi();
  if (voltage > 3.0 && voltage < 4.3) {
    sendMessage("Battery voltage: " + String(voltage));
  }
  else {
    sendMessage("Invalid battery voltage: "+ String(voltage) + ". Maybe the battery is unplugged?");
  }
  

  // If the wakeup reason is anything but door bell don't take a photo
  if (wakeup_reason != ESP_SLEEP_WAKEUP_EXT0) {
    Serial.println("Wakeup was not by ext0, probably boot. Going to sleep.");
    sendMessage("Booted sucessfully. Going to sleep.");
    pinMode(WAKEUP_PIN, INPUT_PULLDOWN);
    esp_sleep_enable_ext0_wakeup(WAKEUP_PIN, 1);
    delay(500);
    esp_deep_sleep_start();
    Serial.println("Sleep failed!");
  }

  Serial.setDebugOutput(true);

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

  config.frame_size = FRAMESIZE_SVGA; // QVGA|CIF|VGA|SVGA|XGA|SXGA|UXGA
  config.jpeg_quality = 4;
  config.fb_count = 2;

  // Init Camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  camera_fb_t *fb = NULL;

    sensor_t *s = esp_camera_sensor_get();
  if (s != NULL) {
    s->set_framesize(s, FRAMESIZE_SVGA);  
    s->set_quality(s, 4);                 

    s->set_brightness(s, 1);             // -2 do +2
    s->set_contrast(s, -1);               // -2 do +2
    s->set_saturation(s, 0);             // -2 do +2

    s->set_special_effect(s, 0);          // 0 = brak efektu
    s->set_whitebal(s, 1);                // AWB ON
    s->set_awb_gain(s, 1);                // AWB gain ON
    s->set_wb_mode(s, 1);                 // WB Mode = Auto

    s->set_exposure_ctrl(s, 1);           // Auto exposure ON
    s->set_aec2(s, 0);                    // AEC DSP off
    s->set_ae_level(s, -2);               // AE Level
    s->set_gain_ctrl(s, 0);               // AGC ON
    s->set_agc_gain(s, 0);                // AGC Gain (0 zostawia domyślny)
    s->set_gainceiling(s, (gainceiling_t)0); // Gain ceiling (0 = 2x)

    s->set_bpc(s, 0);                     // Black Pixel Correction OFF
    s->set_wpc(s, 1);                     // White Pixel Correction ON
    s->set_raw_gma(s, 1);                 // Gamma correction ON
    s->set_lenc(s, 1);                    // Lens Correction ON
    s->set_hmirror(s, 0);                 // Horizontal mirror OFF
    s->set_vflip(s, 0);                   // Vertical flip OFF
    s->set_dcw(s, 1);                     // Downsize enable ON
    s->set_colorbar(s, 0);                // Colorbar OFF
  }
  // Take Picture with Camera
  digitalWrite(FLASH_PIN, HIGH);
  fb = esp_camera_fb_get();
  delay(1000); // This is key to avoid an issue with the image being very dark and green. If needed adjust total delay time.
  fb = esp_camera_fb_get();
  //Turn off the onboard light KURWA
  digitalWrite(FLASH_PIN, LOW);

  if (!fb) {
    Serial.println("Camera capture failed");
    return;
  }

  // Send the image to Discord
  Serial.println("Sending Image to Discord.");
  sendImage(fb->buf, fb->len);
  Serial.println("Finish");
  
  esp_camera_fb_return(fb);
  delay(1000);

  // Turns off the ESP32-CAM white on-board LED (flash) connected to GPIO 4

  
  pinMode(WAKEUP_PIN, INPUT_PULLDOWN);

  esp_sleep_enable_ext0_wakeup(WAKEUP_PIN, 1);
  
  delay(500);
  esp_deep_sleep_start();

  Serial.println("This will never be printed");
}

void loop() {
}
