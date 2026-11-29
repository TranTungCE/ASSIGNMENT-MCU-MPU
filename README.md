# MCU-MPU Assignment – STM32F103RB (ENGLISH BELOW)

## 1. Giới thiệu

Repository này chứa source code và cấu hình STM32CubeIDE cho bài tập MCU-MPU. Project được tổ chức theo hướng module hóa: xử lý nút nhấn, điều khiển đèn giao thông, các Finite State Machine (FSM), scheduler, software timer, LCD và cảm biến DHT20 được tách thành các module riêng.

Cách tổ chức này giúp chương trình dễ đọc, dễ kiểm thử và thuận tiện mở rộng. Chức năng thực tế cần được đối chiếu với đề bài và mạch phần cứng đang sử dụng.

## 2. Chức năng và module

| Module | Mô tả |
|---|---|
| `button` | Xử lý trạng thái và sự kiện nút nhấn. |
| `traffic_light` | Đóng gói thao tác điều khiển các đèn giao thông. |
| `fsm_automatic` | FSM cho chế độ hoạt động tự động. |
| `fsm_manual` | FSM cho chế độ điều khiển thủ công. |
| `fsm_tuning` | FSM cho chế độ điều chỉnh tham số. |
| `scheduler` | Quản lý và phân phối các tác vụ theo lịch. |
| `software_timer` | Cung cấp timer phần mềm dựa trên tick hệ thống. |
| `lcd` | Giao tiếp và hiển thị thông tin trên LCD. |
| `dht20` | Giao tiếp với cảm biến nhiệt độ/độ ẩm DHT20. |
| `global` | Chứa các khai báo hoặc trạng thái dùng chung. |

> **Lưu ý:** Bảng trên mô tả vai trò dựa trên tên source file. Hãy kiểm tra nội dung từng file `.c` trước khi xem đây là danh sách chức năng đã hoàn thiện.

## 3. Cấu trúc thư mục

```text
PROJECT MCU-MPU/
├── Core/
│   ├── Inc/                 # Header files
│   ├── Src/                 # Source files
│   └── Startup/
├── Drivers/
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/
├── .settings/
├── PROJECT MCU-MPU.ioc
├── STM32F103RBTX_FLASH.ld
├── .cproject
├── .project
└── .gitignore
```

## 4. Phần cứng và phần mềm

### Phần cứng
- MCU: **STM32F103RB** (kiểm tra lại mã MCU trên board thực tế).
- Các module ngoại vi được source code đề cập: LED đèn giao thông, push button, LCD và cảm biến DHT20.
- Nguồn cấp, mức logic và sơ đồ nối dây phải tuân theo datasheet và module thực tế.

### Công cụ
- STM32CubeIDE
- STM32CubeMX (tích hợp trong CubeIDE)
- STM32 HAL
- ARM Cortex-M3 C compiler toolchain
- ST-LINK debugger/programmer (nếu có)

## 5. Cách mở và build project

1. Clone repository:

   ```bash
   git clone https://github.com/TranTungCE/ASSIGNMENT-MCU-MPU.git
   ```

2. Mở **STM32CubeIDE**.
3. Chọn `File → Import → Existing Projects into Workspace`.
4. Chọn thư mục chứa các file `.project` và `.cproject`.
5. Chọn project và nhấn `Finish`.
6. Mở file `.ioc` để kiểm tra cấu hình MCU, clock, GPIO và peripheral.
7. Chọn `Project → Build Project` để biên dịch.
8. Kết nối board, cấu hình đúng ST-LINK và nhấn `Run` hoặc `Debug` để nạp/chạy firmware.

> Nếu CubeIDE báo thiếu source file, include path hoặc xung đột generated code, hãy xử lý trước khi demo. Không regenerate code từ file `.ioc` khi chưa kiểm tra việc đó có ghi đè các thay đổi thủ công hay không.

## 6. Cấu hình cần xác nhận

Trước khi chạy firmware, cần kiểm tra:
- Đúng loại MCU và board.
- GPIO mapping và mức active-high/active-low của LED, button.
- Clock source, system clock và timer prescaler/period.
- Cấu hình I2C và pin mapping cho LCD/DHT20, nếu sử dụng.
- Cấu hình UART, nếu đề bài yêu cầu serial output.
- Button debounce interval và software-timer tick period.
- Giá trị thời gian và state transition theo yêu cầu của từng FSM.

Không mặc định pin mapping theo project mẫu. File `.ioc`, source code, sơ đồ mạch và dây nối thực tế phải thống nhất.

## 7. Kiểm thử

Các kiểm tra nên thực hiện:
- Build hoàn tất không có lỗi.
- MCU khởi động và đi vào main application loop.
- Mỗi lần nhấn nút chỉ tạo đúng sự kiện mong muốn, không bị trigger lặp ngoài ý muốn.
- Automatic mode chạy đúng thứ tự và thời gian yêu cầu.
- Manual mode phản hồi đúng thao tác người dùng.
- Tuning mode chỉ thay đổi đúng tham số cần điều chỉnh.
- LCD hiển thị đúng thông tin.
- DHT20 trả về dữ liệu hợp lý và cập nhật đúng, nếu chức năng cảm biến thuộc yêu cầu.
- Không có reset bất thường, hard fault hoặc scheduler bị treo khi chạy liên tục.

Ghi nhận kết quả thực tế và so sánh với yêu cầu của đề bài.

## 8. Tác giả

**Tran Dang Thanh Tung - 2413883**  
GitHub: [@TranTungCE](https://github.com/TranTungCE)
**Ho Anh Thu - 2413410**  
**Ha Huy Toan - 2413525**  

## 9. License

Repository hiện chưa khai báo license. Khi chưa bổ sung license, việc sử dụng và phân phối lại source code tuân theo các quy định bản quyền hiện hành.

---

# ENGLISH VERSION

## 1. Overview

This repository contains the source code and STM32CubeIDE configuration for the MCU-MPU assignment. The firmware is organized into separate modules for button handling, traffic-light control, Finite State Machines (FSMs), a scheduler, software timers, an LCD interface, and the DHT20 sensor.

The modular structure is intended to improve readability, testing, and maintainability. The actual behavior should be verified against the assignment specification and the physical hardware.

## 2. Features and Modules

| Module | Description |
|---|---|
| `button` | Handles button states and input events. |
| `traffic_light` | Encapsulates traffic-light output control. |
| `fsm_automatic` | FSM for automatic operation. |
| `fsm_manual` | FSM for manual operation. |
| `fsm_tuning` | FSM for parameter-tuning operation. |
| `scheduler` | Schedules and dispatches application tasks. |
| `software_timer` | Provides software timers based on system ticks. |
| `lcd` | Handles LCD communication and display. |
| `dht20` | Interfaces with the DHT20 temperature/humidity sensor. |
| `global` | Contains shared declarations or application state. |

> **Note:** This table describes the roles suggested by the source-file names. Verify each `.c` file before treating this as a final feature checklist.

## 3. Repository Structure

```text
PROJECT MCU-MPU/
├── Core/
│   ├── Inc/                 # Header files
│   ├── Src/                 # Source files
│   └── Startup/             # MCU startup code
├── Drivers/
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/
├── .settings/
├── PROJECT MCU-MPU.ioc
├── STM32F103RBTX_FLASH.ld
├── .cproject
├── .project
└── .gitignore
```

## 4. Hardware and Software

### Hardware
- MCU: **STM32F103RB** (verify the exact MCU marking on the physical board).
- Peripherals referenced by the source code: traffic-light LEDs, push buttons, an LCD, and a DHT20 sensor.
- Power supply, logic levels, and wiring must follow the relevant datasheets and actual module specifications.

### Tools
- STM32CubeIDE
- STM32CubeMX (integrated into CubeIDE)
- STM32 HAL
- ARM Cortex-M3 C compiler toolchain
- ST-LINK debugger/programmer (if available)

## 5. Open and Build the Project

1. Clone the repository:

   ```bash
   git clone https://github.com/TranTungCE/ASSIGNMENT-MCU-MPU.git
   ```

2. Launch **STM32CubeIDE**.
3. Select `File → Import → Existing Projects into Workspace`.
4. Browse to the directory containing `.project` and `.cproject`.
5. Select the project and click `Finish`.
6. Open the `.ioc` file and verify the MCU, clock, GPIO, and peripheral configuration.
7. Select `Project → Build Project`.
8. Connect the board, configure the ST-LINK target, then use `Run` or `Debug` to flash and execute the firmware.

> Resolve missing source files, include paths, or generated-code conflicts before the demo. Do not regenerate code from the `.ioc` file without checking whether it could overwrite manual changes.

## 6. Configuration to Verify

Before running the firmware, verify:
- The exact MCU and board variant.
- GPIO mapping and active-high/active-low polarity for LEDs and buttons.
- Clock source, system clock, timer prescaler, and period.
- I2C configuration and pin mapping for the LCD/DHT20, if used.
- UART configuration, if serial output is required.
- Button debounce interval and software-timer tick period.
- Required timing values and state transitions for each FSM mode.

Do not assume a pin mapping from a sample project. The `.ioc` file, source code, board schematic, and physical wiring must agree.

## 7. Testing

Suggested checks:
- The project builds without errors.
- The MCU starts and reaches the main application loop.
- Each button press produces the intended event without unwanted repeated triggers.
- Automatic mode follows the required sequence and timing.
- Manual mode responds correctly to user input.
- Tuning mode changes only the intended parameters.
- The LCD displays the expected information.
- DHT20 readings are plausible and update as expected, if sensor functionality is required.
- No unexpected reset, hard fault, or frozen scheduler occurs during continuous operation.

Record actual observations and compare them with the assignment requirements.

## 8. Author

**TranTungCE**  
GitHub: [@TranTungCE](https://github.com/TranTungCE)

## 9. License

No license has been specified yet. Unless a license is added to this repository, reuse and redistribution are subject to applicable copyright rules.
