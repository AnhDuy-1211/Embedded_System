#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define ON 1
#define OFF 0

int main(int argc, char** argv)
{
    int fd_leds, fd_btns;
    // Mảng lưu trạng thái hiện tại của 4 LED (mặc định là OFF - 0)
    int led_status[4] = {OFF, OFF, OFF, OFF};
    // Mảng lưu trạng thái trước đó của nút bấm để so sánh
    char last_buttons[6] = {'0', '0', '0', '0', '0', '0'};
    char current_buttons[6];

    // 1. Mở các thiết bị
    fd_leds = open("/dev/leds", 0);
    if (fd_leds < 0) {
        perror("Khong the mo file leds");
        exit(1);
    }

    fd_btns = open("/dev/buttons", 0);
    if (fd_btns < 0) {
        perror("Khong the mo file buttons");
        exit(1);
    }

    // 2. Đảm bảo mặc định 4 LED đều tắt khi bắt đầu
    int i;
    for (i = 0; i < 4; i++) {
        ioctl(fd_leds, OFF, i);
    }

    printf("Chuong trinh Bai 2: Dao trang thai LED khi nhan nut.\n");

    while(1)
    {
        // Đọc trạng thái nút bấm (lệnh read này sẽ đợi cho đến khi có nút được bấm)
        if (read(fd_btns, current_buttons, sizeof(current_buttons)) != sizeof(current_buttons)) {
            continue;
        }

        // Kiểm tra 4 nút đầu tiên (K1 đến K4)
        for (i = 0; i < 4; i++) {
            // Kiểm tra sự kiện: nút từ nhả ('0') chuyển sang nhấn ('1')
            if (last_buttons[i] == '0' && current_buttons[i] == '1') {
                
                // Đảo trạng thái biến lưu trữ
                if (led_status[i] == OFF) {
                    led_status[i] = ON;
                } else {
                    led_status[i] = OFF;
                }

                // Xuất lệnh điều khiển LED thực tế
                ioctl(fd_leds, led_status[i], i);
                
                printf("K%d duoc nhan: LED %d bay gio la %s\n", 
                        i+1, i+1, led_status[i] == ON ? "SANG" : "TAT");
            }
            // Cập nhật trạng thái cũ để so sánh cho lần lặp sau
            last_buttons[i] = current_buttons[i];
        }
    }

    close(fd_leds);
    close(fd_btns);
    return 0;
}
