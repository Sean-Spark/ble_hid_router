#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/settings/settings.h>
#include <zephyr/logging/log.h>

#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <bluetooth/services/hids.h>
#include <bluetooth/services/hogp.h>

LOG_MODULE_REGISTER(hid_router, LOG_LEVEL_INF);

#define PC_MAX_COUNT 3
static uint8_t pc_ids[PC_MAX_COUNT];
static volatile uint8_t active_pc = 0;

/* 取得開發板預設按鍵 sw0 (例如 nRF52840 DK 的 Button 1) */
#define SW0_NODE DT_ALIAS(sw0)
#if DT_NODE_HAS_STATUS_OKAY(SW0_NODE)
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(SW0_NODE, gpios);
static struct gpio_callback button_cb_data;

static void button_pressed(const struct device *dev, struct gpio_callback *cb, uint32_t pins)
{
    active_pc = (active_pc + 1) % PC_MAX_COUNT;
    LOG_INF("Switched HID output route to PC[%d] (BT ID: %d)", active_pc, pc_ids[active_pc]);
}
#endif

static void init_pc_identities(void)
{
    char addr_str[BT_ADDR_LE_STR_LEN];
    bt_addr_le_t addrs[CONFIG_BT_ID_MAX];
    size_t count = CONFIG_BT_ID_MAX;

    bt_id_get(addrs, &count);

    /* 若 Flash 尚未儲存滿 4 組 ID（預設 ID 0 + 3 台 PC ID），則建立新的虛擬 MAC */
    while (count < (PC_MAX_COUNT + 1)) {
        int err = bt_id_create(NULL, NULL);
        if (err < 0) {
            LOG_ERR("Failed to create BT ID (err %d)", err);
            break;
        }
        count++;
    }

    bt_id_get(addrs, &count);
    for (int i = 0; i < PC_MAX_COUNT; i++) {
        pc_ids[i] = i + 1; /* ID 0 留給 Central 掃描鍵鼠，ID 1~3 分給 3 台 PC */
        bt_addr_le_to_str(&addrs[pc_ids[i]], addr_str, sizeof(addr_str));
        LOG_INF("PC[%d] Virtual MAC (ID %d): %s", i, pc_ids[i], addr_str);
    }
}

int main(void)
{
    int err;

    LOG_INF("Initializing nRF52840 Dual-Role BLE HID Router...");

#if DT_NODE_HAS_STATUS_OKAY(SW0_NODE)
    if (gpio_is_ready_dt(&button)) {
        gpio_pin_configure_dt(&button, GPIO_INPUT);
        gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);
        gpio_init_callback(&button_cb_data, button_pressed, BIT(button.pin));
        gpio_add_callback(button.port, &button_cb_data);
    }
#endif

    err = bt_enable(NULL);
    if (err) {
        LOG_ERR("Bluetooth init failed (err %d)", err);
        return 0;
    }

    if (IS_ENABLED(CONFIG_SETTINGS)) {
        settings_load();
    }

    init_pc_identities();
    LOG_INF("Initialization complete! Ready for HoGP & HIDS binding.");

    while (1) {
        k_sleep(K_SECONDS(5));
    }
    return 0;
}

