#include <Arduino.h>
#include "esp_system.h"
#include "esp_heap_caps.h"
#include "esp_psram.h"
#include "esp_flash.h"

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Get Flash size
  Serial.println("=== FLASH Information (ROM) ===");
  esp_flash_t* flash_chip = esp_flash_default_chip;
  uint32_t flash_size = 0;
  esp_flash_get_size(flash_chip, &flash_size);
  Serial.printf("Flash Chip Size       : %u bytes (%.2f MB)\n", flash_size, flash_size / (1024.0 * 1024));

  // RAM heap info
  Serial.println("\n=== RAM Information ===");
  multi_heap_info_t heap_info;
  heap_caps_get_info(&heap_info, MALLOC_CAP_DEFAULT);
  size_t total_heap = heap_info.total_allocated_bytes + heap_info.total_free_bytes;
  Serial.printf("Total heap size       : %u bytes (%.2f MB)\n", total_heap, total_heap / (1024.0 * 1024));
  Serial.printf("Free heap size        : %u bytes (%.2f MB)\n", heap_info.total_free_bytes, heap_info.total_free_bytes / (1024.0 * 1024));
  Serial.printf("Allocated heap size   : %u bytes (%.2f MB)\n", heap_info.total_allocated_bytes, heap_info.total_allocated_bytes / (1024.0 * 1024));


  // PSRAM (external RAM)
  Serial.println("\n=== PSRAM Information ===");
  if (psramInit()) {
    Serial.printf("PSRAM Size            : %u bytes (%.2f MB)\n", esp_psram_get_size(), esp_psram_get_size() / (1024.0 * 1024));
    Serial.printf("Free PSRAM            : %u bytes\n", heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
  } else {
    Serial.println("PSRAM not available.");
  }
}

void loop() {
  // Nothing to do here
}
