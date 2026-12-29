/* Host-side tests of the actual F401 transmitter and F750 receive modules. */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "ats522.h"
#include "openmv.h"
#include "qrcode.h"
#include "trackboard.h"
#include "usart_task.h"

UART_HandleTypeDef huart2, huart4, huart7, huart8;
static uint8_t tx[64];
static uint16_t tx_size;
static uint32_t tx_timeout;
static uint16_t elapsed;

void HAL_Delay(uint32_t ms)
{
    (void)ms;
}
void delay_ms(uint16_t ms)
{
    elapsed += ms;
}

void HAL_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef *port, uint8_t *buffer, uint16_t capacity)
{
    if (port->buffer) {
        assert(port->capacity == capacity);
        assert(buffer + capacity == port->buffer || port->buffer + capacity == buffer);
    }
    port->buffer = buffer;
    port->capacity = capacity;
    memset(buffer, 0, capacity);
}

uint8_t HAL_UART_Transmit(UART_HandleTypeDef *port, uint8_t *buffer, uint16_t size,
                          uint32_t timeout)
{
    assert(size <= sizeof tx);
    memcpy(tx, buffer, size);
    tx_size = size;
    tx_timeout = timeout;
    if (port == &huart2) {
        memcpy(port->buffer, tx, size);
        receive_trackboard_IRQ(&front_bar, size);
    }
    return 0;
}

static void test_tracking(void)
{
    receive_trackboard_Init(&front_bar);
    bool front[9], back[9], side[9];
    for (int bits = 0; bits < 256; ++bits) {
        for (int i = 1; i <= 8; ++i) {
            front[i] = bits & (0x80 >> (i - 1));
            back[i] = !front[i];
            side[i] = bits & (1 << (i - 1));
        }
        pack_bar_message(front, back, side);
        send_tracking_message();
        assert(tx_size == 6 && tx[0] == 0x55 && tx[1] == 0x55 && tx[5] == 0x88);
        assert(tx[2] == bits && tx[3] == 255 - bits);
        for (int i = 1; i <= 8; ++i) {
            assert(front_bar.ttl_msg[i] == front[i]);
            assert(back_bar.ttl_msg[i] == back[i]);
            assert(side_bar.ttl_msg[i] == side[i]);
        }
    }
    tx[2] = 0;
    memcpy(huart2.buffer, tx, 6);
    receive_trackboard_IRQ(&front_bar, 5);
    assert(front_bar.ttl_msg[1]);
    memcpy(huart2.buffer, tx, 6);
    huart2.buffer[5] = 0;
    receive_trackboard_IRQ(&front_bar, 6);
    assert(front_bar.ttl_msg[1]);
}

static void test_vision(void)
{
    receive_openmv_Init(&openmv);
    void (*commands[])(void) = {
        tell_openmv_to_transfer_red,
        tell_openmv_to_distinguish_Strip,
        tell_openmv_to_loosen,
        tell_openmv_to_distinguish_Stepped,
        tell_claw_to_catch,
        distinguish_red,
        distinguish_blue,
        tell_openmv_to_transfer,
        tell_openmv_to_catch_stake,
        tell_openmv_to_transfer_blue,
        tell_openmv_to_catch_red_disc,
    };
    for (unsigned i = 0; i < sizeof commands / sizeof *commands; ++i) {
        commands[i]();
        const uint8_t expected[] = {0x2C, 0x12, 0x01, i, 0x5B};
        assert(tx_size == sizeof expected && !memcmp(tx, expected, sizeof expected));
        assert(tx_timeout == (i == 2 ? 200u : 1000u));
    }
    assert(elapsed == 100);
    const uint8_t frame[] = {0x2C, 0x12, 0x02, 0x01, 0x5B};
    memcpy(huart7.buffer, frame, 5);
    receive_openmv_IRQ(&openmv, 5);
    assert(openmv.message == 1);
    memcpy(huart7.buffer, frame, 5);
    huart7.buffer[3] = 2;
    receive_openmv_IRQ(&openmv, 4);
    assert(openmv.message == 1);

    receive_qrcode_Init(&qrcode);
    memcpy(huart4.buffer, "HEAD3TAIL", 9);
    receive_qrcode_IRQ(&qrcode, 9);
    assert(qrcode.message == '3');
    memcpy(huart4.buffer, "HEAD2TAIL", 9);
    receive_qrcode_IRQ(&qrcode, 8);
    assert(qrcode.message == '3');
}

static void test_reader(void)
{
    receive_ats522_Init(&ats522);
    send_Read();
    uint8_t frame[22] = {22, 2, 0, 16, 0x32};
    frame[20] = 0xff;
    for (int i = 0; i < 20; ++i)
        frame[20] ^= frame[i];
    frame[21] = ETX;
    memcpy(huart8.buffer, frame, sizeof frame);
    receive_ats522_IRQ(&ats522, sizeof frame);
    Get_ats522(&ats522);
    assert(ats522.blockdata[0] == 0x32);
    frame[4] = 0x33; // Bad checksum and all possible length bytes.
    for (int len = 0; len <= 255; ++len) {
        frame[0] = len;
        memcpy(huart8.buffer, frame, sizeof frame);
        receive_ats522_IRQ(&ats522, sizeof frame);
        Get_ats522(&ats522);
        assert(ats522.blockdata[0] == 0x32);
    }
    assert(get_ball_id() == 0); // No response should not reuse the previous ball.
}

int main(void)
{
    test_tracking();
    test_vision();
    test_reader();
    puts("Tracking, OpenMV, QR and ATS522 serial checks passed.");
    return 0;
}
