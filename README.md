# CO3009 – Hệ Thống Đèn Giao Thông 2 Tuyến Đường (STM32F103RB) *(English Below)*

## 1. Giới thiệu

Repository này chứa mã nguồn và cấu hình STM32CubeIDE cho Bài tập lớn môn **Vi Xử Lý – Vi Điều Khiển (CO3009)** trên board **XNUCLEO-F103RB** (chip `STM32F103RB`) kèm mạch mở rộng **Grove**.

Hệ thống điều khiển đèn giao thông cho ngã tư 2 tuyến đường, vận hành trên **Cooperative Scheduler $O(1)$** (nhịp `TIM2` 10 ms), hỗ trợ 3 chế độ hoạt động (**Automatic**, **Manual**, **Tuning**), hiển thị trạng thái trực quan trên **LCD 16x2 I2C** và đọc nhiệt độ – độ ẩm từ cảm biến **DHT20**.

---

## 2. Kiến trúc phần mềm và các module

Mã nguồn trong `Core/Inc` và `Core/Src` được tổ chức theo hướng tách lớp phần cứng và phần mềm:

| Module | Mô tả |
|---|---|
| `main` | Khởi tạo ngoại vi (`GPIO`, `I2C1`, `TIM2`, `USART2`), chạy `I2C_Scan()`, đăng ký task cho scheduler, xử lý `DHT20_ReadTask` (chu kỳ 2 s) và `LCD_UpdateTask` (chu kỳ 200 ms). |
| `scheduler` | Bộ lập lịch tác vụ $O(1)$ (`SCH_Init`, `SCH_Add_Task`, `SCH_Delete_Task`, `SCH_Update`, `SCH_Dispatch_Tasks`). |
| `mode_manager` | Quản lý chuyển đổi giữa 3 chế độ `MODE_AUTOMATIC`, `MODE_MANUAL`, `MODE_TUNING` và cờ bật/tắt hiển thị cảm biến ở chế độ `AUTO`. |
| `traffic_fsm` | Máy trạng thái điều khiển đèn cho chế độ Tự động, Thủ công (có bước chuyển đèn Vàng an toàn), nháy đèn khi Tuning và cung cấp getter trạng thái/thời gian còn lại cho LCD. |
| `traffic_light` | Lớp trừu tượng phần cứng điều khiển 2 trụ đèn giao thông qua mã hóa 2 bit (4 trạng thái: `OFF`, `YELLOW`, `GREEN`, `RED`). |
| `tuning` | Chỉnh thời gian đèn Đỏ – Vàng – Xanh theo ràng buộc `RED = GREEN + YELLOW`, hỗ trợ xác nhận (`SET`) và chuyển tham số (`MODE`). |
| `button` | Quét và chống dội 4 nút nhấn (`BTN_MODE`, `BTN_SET`, `BTN_UP`, `BTN_DOWN`). |
| `lcd` | Driver giao tiếp LCD 16x2 qua I2C (chế độ 4-bit, `lcd_init`, `lcd_clear`, `lcd_goto_XY`, `lcd_send_string`). |
| `dht20` | Driver đọc nhiệt độ và độ ẩm từ cảm biến DHT20 qua I2C (địa chỉ `0x38`). |

---

## 3. Cấu trúc thư mục

```text
ASSIGNMENT-MCU-MPU/
├── Core/
│   ├── Inc/                 # Các file header (.h)
│   ├── Src/                 # Các file nguồn (.c)
│   └── Startup/             # Mã khởi động MCU
├── Drivers/
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/
├── .settings/
├── *.ioc                    # File cấu hình STM32CubeMX
├── STM32F103RBTX_FLASH.ld
├── .cproject
├── .project
├── .gitignore
└── README.md
```

---

## 4. Kết nối phần cứng (XNUCLEO-F103RB + Grove Shield)

> **Lưu ý quan trọng:** Trong STM32CubeMX (`SYS → Debug`), bắt buộc chọn **Serial Wire** để giải phóng chân `PB3`/`PB4` khỏi JTAG và tránh lỗi khóa nạp mạch.

| Khe Grove / Arduino | Chân STM32 | Chế độ GPIO | User Label | Thiết bị |
|---|---|---|---|---|
| **D3** | `PB3` | Output Push-Pull | `TL1_A` | Module đèn giao thông 1 |
| **D4** | `PB5` | Output Push-Pull | `TL1_B` | Module đèn giao thông 1 |
| **D5** | `PB4` | Output Push-Pull | `TL2_A` | Module đèn giao thông 2 |
| **D6** | `PB10` | Output Push-Pull | `TL2_B` | Module đèn giao thông 2 |
| **D7** | `PA8` | Input | `BTN_0` | Module nút nhấn 1 |
| **D8** | `PA9` | Input | `BTN_1` | Module nút nhấn 1 |
| **D9** | `PC7` | Input | `BTN_2` | Module nút nhấn 2 |
| **D10** | `PB6` | Input | `BTN_3` | Module nút nhấn 2 |
| **Khe I2C đỏ (D15/D14)** | `PB8` / `PB9` | `I2C1_SCL` / `I2C1_SDA` | – | LCD 16x2 I2C & DHT20 (`0x38`) |
| **UART Debug** | `PA2` / `PA3` | `USART2` (115200 baud) | – | In log khởi động & `I2C_Scan()` |

---

## 5. Hướng dẫn vận hành và hiển thị LCD

| Chế độ | Thao tác nút nhấn | Nội dung hiển thị LCD (16x2) |
|---|---|---|
| **AUTO** | - `MODE`: Chuyển sang `MANUAL`<br>- `SET`: Bật/tắt hiển thị nhiệt độ & độ ẩm | Bình thường:<br>`MODE: AUTO`<br>`F1:G03   F2:R05`<br>Khi bật DHT20:<br>`MODE: AUTO [DHT]`<br>`T:28.5C H:65.2%` |
| **MANUAL** | - `UP`: Chuyển luồng đèn (qua pha Vàng an toàn)<br>- `MODE`: Chuyển sang `TUNING` | `MANUAL F1:G F2:R`<br>`T:28.5C H:65.2%` |
| **TUNING** | - `UP` / `DOWN`: Tăng/giảm thời gian (tự giữ `R = G + Y`)<br>- `SET`: Xác nhận tham số hiện tại (hiện `OK`)<br>- `MODE`: Chuyển `RED → YEL → GRN → AUTO` | `TUNING [RED] OK`<br>`R:05  Y:03  G:02` |

*(Ký hiệu màu đèn: `R` = Đỏ, `Y` = Vàng, `G` = Xanh).*

---

## 6. Thành viên thực hiện

- **Tran Dang Thanh Tung** – `2413883`
- **Ho Anh Thu** – `2413410`
- **Ha Huy Toan** – `2413525`

---

# ENGLISH VERSION

## 1. Overview

This repository contains the STM32CubeIDE project and firmware for the **Microprocessors – Microcontrollers (CO3009)** assignment on the **XNUCLEO-F103RB** (`STM32F103RB`) board with a **Grove Expansion Shield**.

The system implements a 2-way intersection traffic light controller running on an **$O(1)$ Cooperative Scheduler** (`TIM2` 10 ms tick), supporting **Automatic**, **Manual**, and **Tuning** modes, real-time status display on an **I2C 16x2 LCD**, and environmental monitoring via a **DHT20** sensor.

## 2. Software Architecture & Modules

| Module | Description |
|---|---|
| `main` | Peripheral initialization (`GPIO`, `I2C1`, `TIM2`, `USART2`), `I2C_Scan()`, scheduler setup, `DHT20_ReadTask` (2 s), and `LCD_UpdateTask` (200 ms). |
| `scheduler` | $O(1)$ cooperative task scheduler (`SCH_Init`, `SCH_Add_Task`, `SCH_Delete_Task`, `SCH_Update`, `SCH_Dispatch_Tasks`). |
| `mode_manager` | Manages transitions between `MODE_AUTOMATIC`, `MODE_MANUAL`, `MODE_TUNING`, and the `AUTO` sensor display toggle. |
| `traffic_fsm` | Traffic light FSM for Automatic/Manual modes (with safe Yellow transition), Tuning LED blinking, and state/countdown getters for the LCD. |
| `traffic_light` | Hardware abstraction layer for 2 traffic light modules using 2-bit encoding (`OFF`, `YELLOW`, `GREEN`, `RED`). |
| `tuning` | Duration tuning for RED, YELLOW, and GREEN lights enforcing `RED = GREEN + YELLOW`, with commit (`SET`) and step (`MODE`) controls. |
| `button` | Button scanning and debouncing (`BTN_MODE`, `BTN_SET`, `BTN_UP`, `BTN_DOWN`). |
| `lcd` | I2C 16x2 LCD driver in 4-bit mode (`lcd_init`, `lcd_clear`, `lcd_goto_XY`, `lcd_send_string`). |
| `dht20` | I2C driver for the DHT20 temperature & humidity sensor (`0x38`). |

## 3. Hardware Pinout (XNUCLEO-F103RB + Grove Shield)

> **Important:** Set `SYS → Debug` to **Serial Wire** in STM32CubeMX so `PB3` and `PB4` are released from JTAG and ST-LINK flashing remains available.

| Grove / Arduino Pin | STM32 Pin | Mode | User Label | Peripheral |
|---|---|---|---|---|
| **D3 / D4** | `PB3` / `PB5` | Output Push-Pull | `TL1_A` / `TL1_B` | Traffic Light Module 1 |
| **D5 / D6** | `PB4` / `PB10` | Output Push-Pull | `TL2_A` / `TL2_B` | Traffic Light Module 2 |
| **D7 / D8** | `PA8` / `PA9` | Input | `BTN_0` / `BTN_1` | Button Module 1 |
| **D9 / D10** | `PC7` / `PB6` | Input | `BTN_2` / `BTN_3` | Button Module 2 |
| **Red I2C Ports (D15/D14)** | `PB8` / `PB9` | `I2C1_SCL` / `I2C1_SDA` | – | I2C LCD 16x2 & DHT20 (`0x38`) |
| **UART Debug** | `PA2` / `PA3` | `USART2` (115200 baud) | – | Startup logs & `I2C_Scan()` |

## 4. Operation & LCD Display

- **AUTO**: Alternates traffic lights with countdown (`F1:G03   F2:R05`). Press `SET` to toggle DHT20 temperature/humidity display (`MODE: AUTO [DHT]`). Press `MODE` to enter `MANUAL`.
- **MANUAL**: Press `UP` to switch active direction safely through Yellow. Displays active lights on line 0 and DHT20 data on line 1. Press `MODE` to enter `TUNING`.
- **TUNING**: Press `UP`/`DOWN` to adjust durations (automatically keeping `RED = GREEN + YELLOW`), press `SET` to confirm (`OK`), and press `MODE` to advance `RED → YEL → GRN → AUTO`.

## 5. Authors

- **Tran Dang Thanh Tung** – `2413883`
- **Ho Anh Thu** – `2413410`
- **Ha Huy Toan** – `2413525`