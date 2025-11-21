#include <Arduino.h>
#include "esp_camera.h"
#include <WiFi.h>
#include "app_httpd.h"
// ==========================================
// LƯU Ý QUAN TRỌNG:
// Không cần #define CAMERA_MODEL_... ở đây nữa
// vì đã cấu hình trong platformio.ini rồi.
// ==========================================

#include "camera_pins.h"

// ===========================
// Nhập thông tin WiFi của bạn
// ===========================
const char* ssid = "Ngoc Khue";
const char* password = "28102016";

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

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
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  
  // --- CẤU HÌNH CHO NHẬN DIỆN KHUÔN MẶT ---
  // Mặc định dùng FRAMESIZE_UXGA (1600x1200) sẽ rất dễ bị sập nguồn hoặc thiếu RAM khi bật Face ID.
  // Nếu có PSRAM, ta ưu tiên chạy ổn định trước.
  if(psramFound()){
    // config.frame_size = FRAMESIZE_UXGA; // Độ phân giải cao nhất
    config.frame_size = FRAMESIZE_CIF;     // Chọn CIF (400x296) để Face ID chạy mượt ngay khi khởi động
    config.jpeg_quality = 10;
    config.fb_count = 2;
    config.grab_mode = CAMERA_GRAB_LATEST; 
  } else {
    config.frame_size = FRAMESIZE_SVGA;
    config.fb_location = CAMERA_FB_IN_DRAM;
  }

  // Khởi tạo Camera
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  sensor_t * s = esp_camera_sensor_get();
  // Cảm biến ban đầu có thể bị ngược chiều, chỉnh lại ở đây
  if (s->id.PID == OV3660_PID) {
    s->set_vflip(s, 1); // Lật dọc
    s->set_brightness(s, 1); // Tăng độ sáng
    s->set_saturation(s, -2); // Giảm bão hòa màu
  }
  
  // Với board AI Thinker, thường không cần lật, nhưng nếu hình bị ngược bạn bỏ comment dòng dưới:
  // s->set_vflip(s, 1);
  // s->set_hmirror(s, 1);

  // Cấu hình đèn Flash (nếu có)
#if defined(LED_GPIO_NUM)
  setupLedFlash(LED_GPIO_NUM);
#endif

  // Kết nối WiFi
  WiFi.begin(ssid, password);
  WiFi.setSleep(false);

  Serial.print("WiFi connecting");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("");
  Serial.println("WiFi connected");

  // Khởi động Web Server
  startCameraServer();

  Serial.print("Camera Ready! Use 'http://");
  Serial.print(WiFi.localIP());
  Serial.println("' to connect");
}

void loop() {
  // Web server chạy trên task riêng, loop để trống
  delay(10000);
}