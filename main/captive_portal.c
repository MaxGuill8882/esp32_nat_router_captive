#include "captive_portal.h"
#include <string.h>
#include "esp_log.h"

static const char *TAG = "captive_portal";
static captive_whitelist_entry_t whitelist[CAPTIVE_WHITELIST_MAX];

static bool mac_equal(const uint8_t *a, const uint8_t *b)
{
    return memcmp(a, b, 6) == 0;
}

bool captive_is_whitelisted(const uint8_t *mac)
{
    for (int i = 0; i < CAPTIVE_WHITELIST_MAX; ++i) {
        if (whitelist[i].valid && mac_equal(whitelist[i].mac, mac)) {
            return true;
        }
    }
    return false;
}

esp_err_t captive_whitelist_add(const uint8_t *mac)
{
    for (int i = 0; i < CAPTIVE_WHITELIST_MAX; ++i) {
        if (whitelist[i].valid && mac_equal(whitelist[i].mac, mac)) {
            return ESP_OK;
        }
    }

    for (int i = 0; i < CAPTIVE_WHITELIST_MAX; ++i) {
        if (!whitelist[i].valid) {
            memcpy(whitelist[i].mac, mac, 6);
            whitelist[i].valid = 1;
            ESP_LOGI(TAG, "Added captive whitelist MAC %02x:%02x:%02x:%02x:%02x:%02x",
                     mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
            return ESP_OK;
        }
    }

    ESP_LOGW(TAG, "Captive whitelist full, cannot add MAC %02x:%02x:%02x:%02x:%02x:%02x",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return ESP_ERR_NO_MEM;
}

esp_err_t captive_whitelist_remove(const uint8_t *mac)
{
    for (int i = 0; i < CAPTIVE_WHITELIST_MAX; ++i) {
        if (whitelist[i].valid && mac_equal(whitelist[i].mac, mac)) {
            whitelist[i].valid = 0;
            return ESP_OK;
        }
    }
    return ESP_ERR_NOT_FOUND;
}

void captive_whitelist_clear(void)
{
    memset(whitelist, 0, sizeof(whitelist));
}
