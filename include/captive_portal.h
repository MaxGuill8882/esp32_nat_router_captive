#pragma once

#include <stdbool.h>
#include <stdint.h>
#include "esp_err.h"

#define CAPTIVE_WHITELIST_MAX 12

typedef struct {
    uint8_t mac[6];
    uint8_t valid;
} captive_whitelist_entry_t;

bool captive_is_whitelisted(const uint8_t *mac);
esp_err_t captive_whitelist_add(const uint8_t *mac);
esp_err_t captive_whitelist_remove(const uint8_t *mac);
void captive_whitelist_clear(void);
