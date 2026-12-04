# Smart Interactive Feedback Kiosk

Hệ thống Trạm thu thập đánh giá dịch vụ khách hàng thông minh sử dụng vi điều khiển **ESP32**, màn hình **LCD 16x2 I2C**, cụm **3 nút nhấn vật lý** (Tốt / Khá / Tệ) và **còi phản hồi Buzzer**, tích hợp **Web Dashboard nội bộ (Wi-Fi SoftAP)** và **Hardware Watchdog Timer**.

## 1. Tính năng hệ thống

- **Chống dội phím bằng phần mềm (Software Debounce):** Lọc nhiễu cơ học (50ms) cho 3 nút bấm kết nối `INPUT_PULLUP`, nhận diện sự kiện khi nhả phím và khóa xung đột khi bấm nhiều nút cùng lúc.
- **Khóa chống spam bất đồng bộ (Non-blocking Cooldown):** Khóa nhận đánh giá trong 3 giây sau mỗi lượt bấm và điều khiển còi Buzzer hoàn toàn bằng `millis()`, không dùng `delay()` gây treo hệ thống.
- **Bảo toàn dữ liệu chống mất điện:** Lưu trữ cộng dồn số liệu trực tiếp vào bộ nhớ Flash NVS của ESP32 qua thư viện `Preferences.h`, giữ nguyên số liệu khi cúp điện hoặc Reset mạch.
- **Chế độ Admin ẩn trên LCD:** Giữ đồng thời 2 nút **TỐT + TỆ trong 3 giây** để xem thống kê trực tiếp trên LCD; giữ nút **TỆ trong 3 giây** để xóa dữ liệu; nhấn **TỐT/KHÁ** hoặc chờ 15 giây để tự thoát.
- **Web Dashboard nội bộ (ESP32 SoftAP):** Tự phát Wi-Fi riêng không phụ thuộc mạng ngoài, cung cấp biểu đồ tỷ lệ % cập nhật real-time mỗi 2 giây, tải báo cáo `feedback_report.csv` và Reset dữ liệu từ xa.
- **Cơ chế chịu lỗi Hardware Watchdog Timer (WDT):** Giám sát luồng chính với ngưỡng **5 giây**, tự động khởi động lại vi điều khiển nếu firmware bị treo.
- **Tự động dò địa chỉ LCD I2C:** Tự quét địa chỉ `0x27` và `0x3F` khi khởi động, hạn chế lỗi trắng màn hình khi lắp module I2C thực tế.

## 2. Cấu trúc mã nguồn

```text
smart-feedback-kiosk/
├── diagram.json                 # Sơ đồ mạch mô phỏng Wokwi
├── libraries.txt                # Danh sách thư viện phụ thuộc
└── smart_feedback_kiosk/
    ├── smart_feedback_kiosk.ino # Máy trạng thái chính (FSM: IDLE, COOLDOWN, ADMIN)
    ├── config.h                 # Khai báo chân GPIO, thông số Wi-Fi AP và ngưỡng WDT
    ├── button_logic.h / .cpp    # Thuật toán Debounce và nhận diện tổ hợp phím
    ├── timer_logic.h / .cpp     # Bộ đếm Non-blocking và Hardware Watchdog Timer
    ├── storage.h / .cpp         # Đọc/ghi dữ liệu bền vững vào Flash NVS
    ├── lcd_menu.h / .cpp        # Tự dò I2C và hiển thị giao diện LCD
    └── web_dashboard.h / .cpp   # Wi-Fi SoftAP, HTTP WebServer, API JSON và xuất CSV
```

## 3. Sơ đồ nối dây phần cứng (ESP32 DevKit V1)

| Linh kiện | Chân linh kiện | Chân ESP32 | Ghi chú |
| :--- | :--- | :--- | :--- |
| **LCD 16x2 I2C** | VCC / GND | **VIN (5V)** / GND | Bắt buộc cấp 5V để chữ hiển thị rõ |
| **LCD 16x2 I2C** | SDA / SCL | **GPIO 21** / **GPIO 22** | Bus I2C mặc định của ESP32 |
| **Nút TỐT** | Chân 1 / Chân 2 | **GPIO 25** / GND | Dùng trở kéo lên nội `INPUT_PULLUP` |
| **Nút KHÁ** | Chân 1 / Chân 2 | **GPIO 26** / GND | Dùng trở kéo lên nội `INPUT_PULLUP` |
| **Nút TỆ** | Chân 1 / Chân 2 | **GPIO 27** / GND | Dùng trở kéo lên nội `INPUT_PULLUP` |
| **Active Buzzer** | Chân `+` / Chân `-` | **GPIO 14** / GND | Đặt `USE_ACTIVE_BUZZER true` trong `config.h` khi nạp mạch thật |

## 4. Truy cập Web Dashboard nội bộ

- **Tên Wi-Fi (SSID):** `Kiosk_Admin`
- **Mật khẩu:** `12345678`
- **Địa chỉ truy cập:** `http://192.168.4.1`
- **API tích hợp:** `/` (Giao diện Dashboard), `/api/stats` (JSON real-time), `/export` (Tải file CSV), `/api/reset` (`POST` xóa dữ liệu từ xa).

## 5. Hướng dẫn biên dịch & nạp code nhanh

1. Cài **Arduino IDE 2.x**, thêm gói board **`esp32` by Espressif Systems** và cài thư viện **`LiquidCrystal I2C` by Frank de Brabander**.
2. Mở file `smart_feedback_kiosk/smart_feedback_kiosk.ino`.
3. Mở tab `config.h`, đổi `#define USE_ACTIVE_BUZZER false` thành `true` nếu mạch thật dùng còi chủ động 5V.
4. Chọn board **ESP32 Dev Module**, chọn đúng cổng **COM** và bấm **Upload** (nhấn giữ nút `BOOT` khi thấy `Connecting...`).

## 6. Thao tác vận hành & Kiểm thử nhanh

- **Khách hàng đánh giá:** Nhấn 1 trong 3 nút TỐT / KHÁ / TỆ (hệ thống tự khóa chống spam 3 giây).
- **Vào chế độ Admin trên LCD:** Nhấn giữ đồng thời 2 nút **TỐT + TỆ trong 3 giây**.
- **Xóa dữ liệu trên LCD:** Đang ở Admin, nhấn giữ riêng nút **TỆ trong 3 giây**.
- **Kiểm tra Watchdog qua Serial Monitor (`115200 baud`):** Gõ `f` + Enter để giả lập treo mạch (tự reboot sau 5 giây); gõ `r` + Enter để khởi động lại chủ động.