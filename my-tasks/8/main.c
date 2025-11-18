#include <stdio.h>
#include <string.h>

#include "xtimer.h"
#include "thread.h"
#include "msg.h"
#include "opt3001.h"
#include "cayenne_lpp.h"
#include "sx127x.h"
#include "sx127x_params.h"
#include "sx127x_netdev.h"
#include "semtech_loramac.h"

#define MEASURE_PERIOD (10U * US_PER_SEC)  // 10 секунд
#define MAX_WAIT      (5U * 60U)           // 5 минут
#define FACTOR_CHANGE 2.0f                  // изменение в 2 раза
#define APP_MSG_SEND 1

#define LPP_BUFFER_SIZE 42

typedef struct {
    uint8_t buffer[LPP_BUFFER_SIZE];
    size_t length;
} lora_data_t;

static const uint8_t deveui[LORAMAC_DEVEUI_LEN] = { 0xcd, 0x8b, 0x06, 0x7d, 0x0d, 0xb8, 0x63, 0xe2 };
static const uint8_t appeui[LORAMAC_APPEUI_LEN] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
static const uint8_t appkey[LORAMAC_APPKEY_LEN] = { 0x2a, 0xe6, 0x90, 0xc8, 0x70, 0xec, 0x2e, 0xbb, 0x6a, 0x8d, 0x93, 0x07, 0x91, 0x9f, 0xf7, 0x15 };

static sx127x_t sx127x;
static semtech_loramac_t loramac;
static msg_t send_queue[8];
static opt3001_t opt_dev;
static char sensor_stack[THREAD_STACKSIZE_DEFAULT];

static kernel_pid_t sender_pid;
static kernel_pid_t loramac_pid;

static float last_sent_lux = 0.0f;
static uint32_t last_sent_time = 0;

static lora_data_t data_static;  

static float raw_to_lux(uint32_t raw) {
    uint16_t exponent = (raw >> 12) & 0x0F;
    uint16_t mantissa = raw & 0x0FFF;
    return (float)(mantissa * (0.01f * (1 << exponent)));
}

static const opt3001_params_t opt3001_params = {
    .i2c_dev = I2C_DEV(1),
    .i2c_addr = 0x44,
};

static void *sensor_thread(void *arg) {
    (void)arg;

    if (opt3001_init(&opt_dev, &opt3001_params) != OPT3001_OK) {
        printf("[SENSOR] init failed\n");
        return NULL;
    }
    printf("[SENSOR] OPT3001 initialized\n");

    xtimer_ticks32_t last_wakeup = xtimer_now();

    while (true) {
        uint32_t raw_lux;
        opt3001_set_active(&opt_dev);

        if (opt3001_read_lux(&opt_dev, &raw_lux) == OPT3001_OK) {
            float lux = raw_to_lux(raw_lux);
            printf("[SENSOR] Lux: %lu\n", raw_lux);

            uint32_t now = xtimer_now_usec() / US_PER_SEC;

            int need_send = 0;
            if (now - last_sent_time >= MAX_WAIT) {
                need_send = 1;
            } else if (last_sent_lux > 0.0f) {
                float ratio = lux / last_sent_lux;
                if (ratio >= FACTOR_CHANGE || ratio <= (1.0f / FACTOR_CHANGE)) {
                    need_send = 1;
                }
            }

            if (need_send) {
                last_sent_lux = lux;
                last_sent_time = now;

                cayenne_lpp_t lpp;
                cayenne_lpp_reset(&lpp);
                cayenne_lpp_add_luminosity(&lpp, 1, (uint16_t)lux);

                for (size_t i = 0; i < lpp.cursor && i < LPP_BUFFER_SIZE; i++) {
                    data_static.buffer[i] = lpp.buffer[i];
                }
                data_static.length = lpp.cursor;

                msg_t msg;
                msg.type = APP_MSG_SEND;
                msg.content.ptr = &data_static;
                msg_send(&msg, sender_pid);
            }
        } else {
            printf("[SENSOR] Failed to read lux\n");
        }
        xtimer_periodic_wakeup(&last_wakeup, MEASURE_PERIOD);
    }

    return NULL;
}

int main(void) {
    int res;

    printf("[MAIN] Start\n");

    msg_init_queue(send_queue, 4);

    sx127x_setup(&sx127x, &sx127x_params[0], 0);
    loramac.netdev = &sx127x.netdev;
    loramac.netdev->driver = &sx127x_driver;
    loramac_pid = semtech_loramac_init(&loramac);
    sender_pid = thread_getpid();

    semtech_loramac_set_deveui(&loramac, deveui);
    semtech_loramac_set_appeui(&loramac, appeui);
    semtech_loramac_set_appkey(&loramac, appkey);

    semtech_loramac_set_tx_power(&loramac, -5);
    semtech_loramac_set_dr(&loramac, LORAMAC_DR_0);
    semtech_loramac_set_tx_mode(&loramac, LORAMAC_TX_UNCNF);
    semtech_loramac_set_tx_port(&loramac, 2);
    semtech_loramac_set_class(&loramac, LORAMAC_CLASS_C);

    printf("[LORAWAN] Joining network\n");
    do {
        res = semtech_loramac_join(&loramac, LORAMAC_JOIN_OTAA);

        switch (res) {
            case SEMTECH_LORAMAC_JOIN_SUCCEEDED:
                printf("[LoRa] successfully joined to the network\n");
                break;
            case SEMTECH_LORAMAC_ALREADY_JOINED:
                break;
            case SEMTECH_LORAMAC_BUSY:
            case SEMTECH_LORAMAC_NOT_JOINED:
            case SEMTECH_LORAMAC_JOIN_FAILED:
            case SEMTECH_LORAMAC_DUTYCYCLE_RESTRICTED:
                printf("[LoRa] LoRaMAC join failed: code %d\n", res);
                xtimer_sleep(10);
                break;
            default:
                printf("[LoRa] join request: unknown response %d\n", res);
                break;
        }
    } while (res != SEMTECH_LORAMAC_JOIN_SUCCEEDED);

    printf("[LORAWAN] Join OK!\n");

    thread_create(sensor_stack, sizeof(sensor_stack), THREAD_PRIORITY_MAIN - 1, 0, sensor_thread, NULL, "sensor");

    msg_t msg;
    while(true) {
        msg_receive(&msg);
        if (msg.type == APP_MSG_SEND) {
            lora_data_t *data = (lora_data_t *)msg.content.ptr;
            int status = semtech_loramac_send(&loramac, data->buffer, data->length);
            printf("[LORAWAN] Send status: %d\n", status);
        }
    }

    return 0;
}
