#include "BluetoothA2DPSink.h"
#include "driver/i2s.h"

// I2S引脚定义
//SCK-GND BCK-26  LCK-25  DIN-19  VIN 3.3
#define I2S_BCK_PIN  26
#define I2S_WS_PIN   25
#define I2S_DATA_PIN 19

// 创建带有I2S配置的蓝牙A2DP接收器对象
BluetoothA2DPSink a2dp_sink;

void setup() {
  Serial.begin(115200);
  
  // 1. 配置I2S
  i2s_config_t i2s_config = {
    .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX),
    .sample_rate = 44100,
    .bits_per_sample = I2S_BITS_PER_SAMPLE_32BIT,
    .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT,
    .communication_format = I2S_COMM_FORMAT_STAND_I2S,
    .intr_alloc_flags = ESP_INTR_FLAG_LEVEL1,
    .dma_buf_count = 8,
    .dma_buf_len = 256,
    .use_apll = true,
    .tx_desc_auto_clear = true,
    .fixed_mclk = 0
  };
  
  i2s_pin_config_t pin_config = {
    .bck_io_num = I2S_BCK_PIN,
    .ws_io_num = I2S_WS_PIN,
    .data_out_num = I2S_DATA_PIN,
    .data_in_num = I2S_PIN_NO_CHANGE
  };
  
  // 2. 安装I2S驱动
  i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
  i2s_set_pin(I2S_NUM_0, &pin_config);
  
  // 3. 关键修改：使用set_i2s_config()而不是set_output()
  a2dp_sink.set_i2s_config(i2s_config);
  a2dp_sink.set_pin_config(pin_config);
  
  // 4. 启动蓝牙
  a2dp_sink.start("Muelsyse Freebuds I");
  
  Serial.println("蓝牙音箱已启动");
}

void loop() {
  delay(10);
}