#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <fcntl.h>

#define ON  1
#define OFF 0
#define DELAY_500MS 500000 

int main() {
    int fd_leds, fd_btns;
    char last_buttons[6] = {'0', '0', '0', '0', '0', '0'};
    char current_buttons[6];
    int i, count;

    // 1. Mở driver
    fd_leds = open("/dev/leds", 0);
    fd_btns = open("/dev/buttons", 0);

    if (fd_leds < 0 || fd_btns < 0) {
        perror("Lỗi mở thiết bị!");
        exit(1);
    }

    // Mặc định tắt hết 4 LED khi khởi động
    for (i = 0; i < 4; i++) ioctl(fd_leds, OFF, i);

    printf("--- CHUONG TRINH BAI 4 --- \n");
    printf("K3: Dem nhi phan 0-15\n");
    printf("K4: LED chay tu 3 -> 0 (Sang dan)\n");

    while (1) {
        if (read(fd_btns, current_buttons, 6) != 6) continue;

        // --- Nút K3 (Index 2): Đếm nhị phân ---
        if (last_buttons[2] == '0' && current_buttons[2] == '1') {
            printf("[K3] Dang dem nhi phan...\n");
            for (count = 0; count <= 15; count++) {
                for (i = 0; i < 4; i++) {
                    ioctl(fd_leds, (count >> i) & 1, i);
                }
                usleep(DELAY_500MS);
            }
            for (i = 0; i < 4; i++) ioctl(fd_leds, OFF, i);
            printf("Xong K3.\n");
        }

        // --- Nút K4 (Index 3): Sáng dần từ 3 xuống 0 ---
        if (last_buttons[3] == '0' && current_buttons[3] == '1') {
            printf("[K4] Dang chay LED tu 3 -> 0...\n");
            
            // Tắt hết trước khi bắt đầu
            for (i = 0; i < 4; i++) ioctl(fd_leds, OFF, i);
            
            // VÒNG LẶP CHẠY TỪ 3 VỀ 0
            for (i = 3; i >= 0; i--) {
                ioctl(fd_leds, ON, i);  // Bật LED tại vị trí i
                usleep(DELAY_500MS);     // Chờ 0.5 giây
            }
            
            // Sau khi sáng hết 4 bóng, đợi 0.5s rồi tắt hết
            usleep(DELAY_500MS);
            for (i = 0; i < 4; i++) ioctl(fd_leds, OFF, i);
            printf("Xong K4.\n");
        }

        // Cập nhật trạng thái nút
        for (i = 0; i < 6; i++) last_buttons[i] = current_buttons[i];
    }

    close(fd_leds);
    close(fd_btns);
    return 0;
}
