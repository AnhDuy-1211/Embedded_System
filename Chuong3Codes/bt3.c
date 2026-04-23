#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <fcntl.h>

#define ON 1
#define OFF 0

int main()
{
    int fd_leds, fd_btns;
    // Mảng lưu trạng thái của 4 LED (K1-K2 điều khiển cặp 0,1 và 2,3)
    int led_states[4] = {OFF, OFF, OFF, OFF};
    char last_buttons[6] = {'0', '0', '0', '0', '0', '0'};
    char current_buttons[6];
    int i;

    // 1. Mở các thiết bị
    fd_leds = open("/dev/leds", 0);
    fd_btns = open("/dev/buttons", 0);
    if (fd_leds < 0 || fd_btns < 0) {
        perror("Loi khong the mo thiet bi LED hoac Button");
        exit(1);
    }

    // 2. Mặc định 4 LED đều tắt ban đầu
    for (i = 0; i < 4; i++) {
        ioctl(fd_leds, OFF, i);
    }

    printf("--- Bat dau Chuong trinh Bai 3 ---\n");
    printf("K1 controls LEDs 1&2, K2 controls LEDs 3&4.\n");

    while(1)
    {
        if (read(fd_btns, current_buttons, 6) != 6) { continue; }

        // --- Logic cho Nút K1 (Index 0) - Điều khiển LED 1 & LED 2 (Index 0,1) ---
        if (last_buttons[0] == '0' && current_buttons[0] == '1') { // Sư kiện nhấn K1
            printf(">>> Nhan nut K1: Dao trang thai LED 1 va LED 2\n");
            // Đảo biến trạng thái cặp 0,1
            led_states[0] = (led_states[0] == OFF) ? ON : OFF;
            led_states[1] = (led_states[1] == OFF) ? ON : OFF;
            // Thực hiện ioctl điều khiển
            ioctl(fd_leds, led_states[0], 0);
            ioctl(fd_leds, led_states[1], 1);
        }

        // --- Logic cho Nút K2 (Index 1) - Điều khiển LED 3 & LED 4 (Index 2,3) ---
        if (last_buttons[1] == '0' && current_buttons[1] == '1') { // Sự kiện nhấn K2
            printf(">>> Nhan nut K2: Dao trang thai LED 3 va LED 4\n");
            // Đảo biến trạng thái cặp 2,3
            led_states[2] = (led_states[2] == OFF) ? ON : OFF;
            led_states[3] = (led_states[3] == OFF) ? ON : OFF;
            // Thực hiện ioctl điều khiển
            ioctl(fd_leds, led_states[2], 2);
            ioctl(fd_leds, led_states[3], 3);
        }

        // Cập nhật trạng thái cũ
        for(i = 0; i < 6; i++) last_buttons[i] = current_buttons[i];
    }

    close(fd_leds); close(fd_btns);
    return 0;
}
