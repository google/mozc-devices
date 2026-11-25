// Copyright 2026 Google Inc.
// Use of this source code is governed by an Apache License that can be found
// in the LICENSE file.

#ifndef MOZC_LOG_H_
#define MOZC_LOG_H_

#include <Arduino.h>

#define ESP_LOGI(tag, fmt, ...) Serial.printf("I (%lu) %s: " fmt "\n", millis(), tag, ##__VA_ARGS__)
#define ESP_LOGW(tag, fmt, ...) Serial.printf("W (%lu) %s: " fmt "\n", millis(), tag, ##__VA_ARGS__)
#define ESP_LOGE(tag, fmt, ...) Serial.printf("E (%lu) %s: " fmt "\n", millis(), tag, ##__VA_ARGS__)
#define ESP_LOGD(tag, fmt, ...) Serial.printf("D (%lu) %s: " fmt "\n", millis(), tag, ##__VA_ARGS__)

#endif  // MOZC_LOG_H_
