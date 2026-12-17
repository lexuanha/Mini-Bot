# PLAN.md – ESP32-S3 OLED AI ROBOT

## 1. MỤC TIÊU DỰ ÁN

Xây dựng khuôn mặt robot AI trên màn hình OLED 1.3 inch sử dụng ESP32-S3.

Bắt đầu từ những kiến thức cơ bản như hiển thị chữ, thời gian, hình ảnh; sau đó phát triển thành robot có mắt chuyển động, biểu cảm cảm xúc và trạng thái hoạt động giống một trợ lý AI.

**Môi trường phát triển:**
- Phần cứng: ESP32-S3 + OLED 1.3".
- Giao tiếp: I2C.
- Framework: Arduino.
- IDE: VS Code + PlatformIO.
- Ngôn ngữ: C++.

## 2. CẤU HÌNH PHẦN CỨNG

### Kết nối OLED

| OLED | ESP32-S3 |
|---|---|
| VDD | 3V3 |
| GND | GND |
| SDA | GPIO17 |
| SCK (SCL) | GPIO18 |

GPIO15 và GPIO16 để dự phòng.

### Kiểm tra ban đầu

- Quét và xác định địa chỉ I2C (thường là 0x3C hoặc 0x3D).
- Xác định chip điều khiển SH1106 hoặc SSD1306.
- Xác định độ phân giải màn hình.
- Kiểm tra khả năng hiển thị trước khi phát triển.

Thư viện dự kiến:
- Adafruit GFX.
- Adafruit SH110X.
- Adafruit SSD1306 (nếu cần).

## 3. LỘ TRÌNH PHÁT TRIỂN

### Giai đoạn 1 – Làm quen OLED

**Mục tiêu:** Nắm được cách điều khiển màn hình.

Nội dung:
- Khởi tạo giao tiếp I2C.
- Quét địa chỉ OLED.
- Hiển thị chữ và số.
- Vẽ pixel, đường thẳng, hình tròn, hình chữ nhật.
- Xóa và cập nhật màn hình.
- Tìm hiểu tọa độ màn hình.

**Kết quả:** Hiển thị được nội dung và hình học cơ bản.

### Giai đoạn 2 – Hiển thị thông tin

**Mục tiêu:** Làm quen với dữ liệu thay đổi liên tục.

Nội dung:
- Hiển thị đồng hồ HH:MM:SS.
- Hiển thị ngày tháng.
- Đồng hồ đếm ngược.
- Stopwatch.
- Hiển thị thời gian ESP32 hoạt động.
- Hiển thị trạng thái Wi-Fi.

**Kết quả:** Xây dựng được màn hình thông tin động.

### Giai đoạn 3 – Hiệu ứng chuyển động

**Mục tiêu:** Hiểu cách tạo animation trên OLED.

Nội dung:
- Di chuyển đối tượng theo tọa độ.
- Tạo hiệu ứng nhấp nháy.
- Chuyển động ngang và dọc.
- Hiệu ứng cuộn chữ.
- Hiệu ứng Loading.
- Chuyển cảnh giữa các màn hình.
- Sử dụng millis() thay cho delay().

**Kết quả:** Tạo được các hiệu ứng chuyển động mượt mà, không làm treo chương trình.

### Giai đoạn 4 – Thiết kế mắt robot

**Mục tiêu:** Tạo đôi mắt có thể chuyển động.

Nội dung:
- Vẽ mắt tròn, mắt oval.
- Mở và nhắm mắt.
- Chớp mắt tự nhiên.
- Nhìn trái, phải, lên, xuống.
- Thay đổi kích thước mắt.
- Tạo mắt ngủ và mắt ngạc nhiên.

**Kết quả:** Robot có đôi mắt chuyển động linh hoạt.

### Giai đoạn 5 – Biểu cảm cảm xúc

**Mục tiêu:** Xây dựng thư viện biểu cảm cho robot.

Các biểu cảm:
- NEUTRAL – Bình thường.
- HAPPY – Vui vẻ.
- SAD – Buồn.
- ANGRY – Tức giận.
- SURPRISED – Ngạc nhiên.
- SLEEPY – Buồn ngủ.
- CURIOUS – Tò mò.
- LOVE – Yêu thích.
- CONFUSED – Bối rối.
- EXCITED – Phấn khích.

**Kết quả:** Có thể chuyển đổi biểu cảm bằng một lệnh đơn giản.

### Giai đoạn 6 – Hành vi robot

**Mục tiêu:** Tạo hành vi tự nhiên, không chỉ hiển thị biểu cảm tĩnh.

Nội dung:
- Tạo trạng thái IDLE, ACTIVE, SLEEPING.
- Tự động chớp mắt.
- Tự động đảo mắt.
- Chuyển đổi trạng thái thức/ngủ.
- Tạo hiệu ứng chú ý.
- Kết hợp nhiều animation.
- Quản lý trạng thái bằng State Machine.

**Kết quả:** Robot có thể tự hoạt động và thay đổi hành vi.

### Giai đoạn 7 – Giao diện AI Robot

**Mục tiêu:** Chuẩn bị giao diện để kết nối AI.

Các trạng thái:
- LISTENING – Đang nghe.
- THINKING – Đang suy nghĩ.
- SPEAKING – Đang nói.
- PROCESSING – Đang xử lý.
- CONNECTED – Đã kết nối.
- ERROR – Lỗi.

Nội dung:
- Hiệu ứng nghe.
- Hiệu ứng suy nghĩ.
- Hiệu ứng nói chuyện.
- Hiển thị thông báo.
- Hiển thị trạng thái kết nối.
- Chuẩn bị giao tiếp Wi-Fi và API.

**Kết quả:** Robot có thể thể hiện trạng thái tương tác như một trợ lý AI.

### Giai đoạn 8 – Hoàn thiện dự án

**Mục tiêu:** Tích hợp thành một chương trình hoàn chỉnh.

Nội dung:
- Kết hợp màn hình, mắt và biểu cảm.
- Hoàn thiện hệ thống animation.
- Hoàn thiện quản lý trạng thái.
- Tối ưu bộ nhớ và hiệu năng.
- Kiểm tra hoạt động liên tục.
- Tổ chức code thành các module riêng.
- Viết tài liệu hướng dẫn sử dụng.

**Kết quả:** Hoàn thành OLED AI Robot có khả năng mở rộng và tích hợp AI trong tương lai.

## 4. CẤU TRÚC DỰ ÁN DỰ KIẾN

```text
OLED_AI_Robot/
├── PLAN.md
├── platformio.ini
├── src/
│   └── main.cpp
├── include/
├── lib/
└── README.md
```

Khi dự án phát triển, có thể tách thành các module:

- Display: Điều khiển OLED.
- Animation: Quản lý chuyển động.
- RobotEyes: Điều khiển mắt.
- RobotEmotion: Quản lý biểu cảm.
- RobotBehavior: Quản lý hành vi.
- RobotUI: Giao diện AI.

Không cần tạo tất cả module ngay từ đầu.

## 5. NGUYÊN TẮC THỰC HIỆN

AI Agent phải tuân thủ:

1. Chỉ triển khai từng giai đoạn, không viết toàn bộ dự án một lần.
2. Giải thích kiến thức và code bằng tiếng Việt.
3. Code phải rõ ràng, có chú thích.
4. Ưu tiên cách viết đơn giản, phù hợp người mới học.
5. Biên dịch và xử lý lỗi sau mỗi giai đoạn.
6. Hướng dẫn nạp chương trình và kiểm tra OLED thực tế.
7. Không sử dụng delay() cho các animation nâng cao.
8. Chỉ đánh dấu hoàn thành khi đã kiểm tra.
9. Không tự ý xóa hoặc thay thế code đang hoạt động.
10. Chờ người dùng xác nhận trước khi chuyển giai đoạn.

## 6. THEO DÕI TIẾN ĐỘ

- [x] Giai đoạn 1: Làm quen OLED.
- [x] Giai đoạn 2: Hiển thị thông tin (đã triển khai và người dùng xác nhận hiển thị thời gian; mã hiện chuyển sang khuôn mặt cảm xúc).
- [x] Giai đoạn 3: Hiệu ứng chuyển động (phạm vi prototype: tự đổi biểu cảm không chặn bằng millis(); các animation khác trong danh sách còn mở).
- [x] Giai đoạn 4: Thiết kế mắt robot (phạm vi prototype: mắt biểu cảm, nháy mắt và lườm trái/phải; chuyển động liên tục/tự nhiên còn mở).
- [x] Giai đoạn 5: Biểu cảm cảm xúc (người dùng đã xác nhận bộ 16 bitmap hiển thị đẹp trên OLED).
- [ ] Giai đoạn 6: Hành vi robot.
- [ ] Giai đoạn 7: Giao diện AI Robot.
- [ ] Giai đoạn 8: Hoàn thiện dự án.

### Cấu hình OTA (đang triển khai, độc lập với tiến độ giai đoạn)

- Board đã được người dùng xác nhận là ESP32-S3 N16R8 (16 MB flash, 8 MB PSRAM OPI).
- Đã tạo board definition PlatformIO cục bộ `boards/esp32-s3-n16r8.json` và chọn partition `default_16MB.csv`; bảng này có `otadata`, app0/app1 OTA, mỗi slot 0x640000 bytes.
- Đã thêm môi trường `usb` và `ota`, module `OTAManager`, cùng script `build_upload.bat usb COMx` / `build_upload.bat ota <IP>`; IP OTA mặc định hiện tại là `192.168.31.63`.
- Credentials Wi-Fi cục bộ đã được người dùng cấu hình; nội dung bí mật không lưu trong Git.
- Người dùng xác nhận nạp OTA thành công và Serial báo Wi-Fi connected, IP `192.168.31.63`, OTA ready. Số lần OTA đã xác minh: chưa ghi nhận đủ hai lần.

### Điều khiển động cơ (đang triển khai)

- Hai motor N20 được điều khiển qua MX1508; chân GPIO4–7 được dành cho PWM: Left dùng GPIO4/5, Right dùng GPIO6/7. OLED vẫn dùng GPIO17/18.
- Mã di chuyển được đóng gói trong `lib/RobotMovement`; module điều khiển web/Serial nằm trong `lib/RobotControl`. `src/main.cpp` khởi tạo và gọi hai module độc lập.
- Giao diện web được phục vụ trên cổng 80 qua AP trực tiếp `Mini-Bot` (IP `192.168.4.1`) và đồng thời qua Wi-Fi STA khi router kết nối thành công. Mật khẩu AP cố định là `minibot@`. Các nút hỗ trợ tiến/lùi, quay và rẽ khi đang tiến/lùi; nhấn giữ để chạy, nhả để dừng. Thanh trượt đặt PWM trong khoảng 40–255; ma trận icon 4×4 cho phép chọn mặt cố định hoặc bật lại chế độ tự luân phiên.
- Lệnh web được gửi lại mỗi 200 ms khi giữ nút; watchdog trong module di chuyển dừng motor nếu mất lệnh quá 1 giây. Serial Monitor nhận W/S/A/D/X để điều khiển motor và T để phát âm báo kiểm tra loa.
- Trục ra hộp số vuông góc không đổi logic MX1508; chiều thực tế phụ thuộc cách lắp và dây motor. Có thể đặt `LEFT_MOTOR_REVERSED` hoặc `RIGHT_MOTOR_REVERSED` trong `lib/RobotMovement/RobotMovement.cpp` thành `true` nếu một bên quay ngược.
- Cần kiểm tra chiều quay thực tế, khả năng cấp dòng và nhiệt độ driver/motor trên phần cứng trước khi đánh dấu hoàn thành.

### Âm thanh MAX98357A (đã triển khai và người dùng xác nhận hoạt động)

- ESP32-S3 phát I2S qua GPIO12 (BCLK), GPIO13 (LRCLK/WS), GPIO14 (DIN); không trùng GPIO4–7 của motor hoặc GPIO17/18 của OLED. Kiểm tra board có đưa GPIO12–14 ra chân cắm trước khi đấu.
- Nối MAX98357A VIN tới nguồn 5 V, GND chung với ESP32, BCLK/LRC/DIN theo các GPIO trên và SD/EN lên VIN. Để GAIN hở ở mức mặc định. Nối loa 4–8 Ω giữa OUT+ và OUT−; đây là ngõ ra cầu, không nối một đầu loa xuống GND. Khuyến nghị nguồn 5 V riêng đủ dòng (ít nhất 1 A).
- Module `lib/RobotAudio` cung cấp I2S 16-bit stereo, phát âm thanh và điều khiển âm lượng. Serial Monitor: gõ `T` để phát âm báo 500 Hz trong 0,5 giây.
- Giao diện web có thanh âm lượng 0–100%, mặc định 60%; mức âm lượng áp dụng cho âm báo, câu thoại biểu cảm và MP3. Người dùng đã xác nhận thay đổi âm lượng thành công.
- 16 câu thoại tiếng Anh gắn với 16 biểu cảm được tạo offline qua Windows SAPI (cần có giọng đọc en-US) bởi `scripts/generate_voice_assets.ps1`; `scripts/embed_voice_assets.py` chuyển PCM thành asset nhúng trong firmware. Câu chỉ phát khi bấm icon; tự luân phiên biểu cảm không phát tiếng.
- Nút `♫ Until You` phát và nút `■ Dừng nhạc` dừng bài MP3; nhạc được giải mã từng frame bằng Helix MP3 trên task riêng, và dừng ở frame hiện tại để không vô hiệu hóa kênh I2S. `scripts/embed_music_assets.py` nhúng `resource/until-you.mp3` vào firmware tại bước build.
- File MP3 3.990.957 byte là tài sản người dùng cung cấp, giữ cục bộ và không đưa vào Git. Để build trên máy khác, người dùng cần tự cung cấp file được phép sử dụng ở đúng đường dẫn `resource/until-you.mp3`. Firmware USB/OTA đã build thành công, chiếm khoảng 5,36 MB trong OTA slot 6,4 MB.
- Người dùng xác nhận âm báo, âm lượng và phát/dừng bài hát đều hoạt động tốt. Không còn lỗi âm thanh đã biết.

Sau mỗi giai đoạn, cập nhật:
- Nội dung đã thực hiện.
- Các file đã tạo hoặc chỉnh sửa.
- Kết quả biên dịch.
- Kết quả kiểm tra phần cứng.
- Lỗi còn tồn tại.

### Kết quả Giai đoạn 1

- Đã cấu hình I2C với SDA GPIO17, SCL GPIO18 và quét tìm thấy OLED tại địa chỉ 0x3C.
- Đã thêm thư viện Adafruit GFX và Adafruit SH110X; chương trình demo có chữ, số, pixel, đường thẳng, hình tròn và hình chữ nhật.
- Biên dịch thành công và người dùng xác nhận OLED đã hiển thị nội dung.
- Driver SH1106 được chọn để thử nghiệm; loại chip OLED chưa được xác nhận độc lập bằng thông tin phần cứng.

### Giai đoạn 2 – Kết quả đã xác nhận

- Người dùng xác nhận đã hoàn thành các phần hiển thị thời gian. Màn hình thông tin trước đó gồm uptime, stopwatch, countdown, Wi-Fi và giờ/ngày NTP UTC+7.
- Màn hình thông tin đã được thay bằng prototype khuôn mặt; các dữ liệu thời gian hiện không còn được vẽ trên màn hình chính.

### Prototype khuôn mặt cảm xúc / thư viện dùng lại

- Thư viện `lib/RobotExpressions` cung cấp `RobotExpressions::draw(display, expression, foreground, background)` để tái sử dụng với màn hình tương thích Adafruit_GFX.
- Bộ biểu cảm cũ được thay bằng 16 biểu cảm: ANGRY_CENSOR, KISS, RELAXED, HEART_TONGUE, LAUGHING, SAD, HEART_EYES, BANDAGED, DROOLING, WAVING, GRINNING, COOL, SMILING, SURPRISED, TEARFUL_LAUGH và FROWNING. `faces.png` được chia thành lưới 4×4, chuyển từng ô thành bitmap 1-bit 90×64 và hiển thị ở giữa OLED 128×64.
- Bitmap được tạo lại bằng `python scripts/generate_face_bitmaps.py`; cần có Pillow trong môi trường Python. `main.cpp` luân phiên toàn bộ 16 ảnh mỗi 2 giây bằng `millis()`. Wi-Fi/OTA và I2C GPIO17/18 được giữ nguyên. Người dùng đã xác nhận hiển thị đẹp trên OLED; Giai đoạn 5 hoàn tất.

## 7. YÊU CẦU ĐỐI VỚI VS CODE AI AGENT

Bạn đóng vai trò là người hướng dẫn lập trình và trợ lý phát triển dự án.

Hãy giúp người dùng hiểu cách hoạt động của OLED và ESP32-S3, không chỉ đơn thuần tạo code.

**Bắt đầu thực hiện:**

1. Đọc toàn bộ PLAN.md.
2. Kiểm tra workspace hiện tại.
3. Kiểm tra cấu hình ESP32-S3.
4. Xác nhận GPIO17 (SDA), GPIO18 (SCL).
5. Tạo chương trình quét I2C.
6. Xác định địa chỉ và chip điều khiển OLED.
7. Tạo chương trình hiển thị OLED đầu tiên.
8. Hướng dẫn người dùng kiểm tra kết quả thực tế.

**CHỈ thực hiện Giai đoạn 1.**

Không tự động chuyển sang Giai đoạn 2 khi chưa có xác nhận của người dùng.

---

END OF PLAN