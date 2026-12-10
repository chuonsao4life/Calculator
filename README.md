# Đóng gói & Chạy Ứng dụng Qt6 C++ trên Windows Không Cần Cài Đặt Môi Trường (qua GitHub Actions)

Tài liệu này mô tả các bước đã thực hiện để tự động biên dịch và đóng gói ứng dụng máy tính Qt6 C++ thành **duy nhất 1 file cài đặt Windows (`Calculator-Setup.exe`)** bằng **GitHub Actions + Inno Setup**, đồng thời chứng minh rằng ứng dụng có thể chạy trực tiếp trên máy Windows sạch **mà không cần cài đặt bất kỳ môi trường phát triển hay thư viện phụ thuộc nào** (không cần Qt, không cần trình biên dịch C++, không cần Visual C++ Redistributable).

---

## 1. Các bước đã thực hiện

### Bước 1: Thiết lập script đóng gói 1 file `.exe` duy nhất (`installer/setup.iss`)
Cấu hình **Inno Setup** để gom toàn bộ file thực thi và các thư viện phụ thuộc thành duy nhất một file cài đặt `Calculator-Setup.exe`:
- Nén toàn bộ thư mục phát hành (`dist/`) để giảm dung lượng.
- Thiết lập `PrivilegesRequired=lowest` để cài đặt vào thư mục người dùng (`%LocalAppData%\Programs\Calculator`) mà **không yêu cầu quyền Administrator**.
- Tự động tạo shortcut trong **Start Menu**, tùy chọn biểu tượng ngoài **Desktop**, tùy chọn mở ứng dụng ngay sau khi cài và đăng ký trình gỡ cài đặt chuẩn trong *Windows Settings → Apps*.

### Bước 2: Thiết lập quy trình build tự động trên GitHub Actions (`.github/workflows/build-windows.yml`)
Tạo workflow chạy trực tiếp trên máy ảo cloud **`windows-latest`** của GitHub (tự kích hoạt khi `push` lên nhánh chính, tạo tag `v*` hoặc bấm chạy tay `workflow_dispatch`) với các công đoạn:
1. **Thiết lập môi trường build trên cloud:** Kích hoạt MSVC x64 (`ilammy/msvc-dev-cmd@v1`) và cài Qt `6.8.1` bản `win64_msvc2022_64` (`jurplel/install-qt-action@v4`).
2. **Biên dịch & kiểm thử tự động:** Build bản **Release** và chạy kiểm thử tự động (`ctest` ở chế độ offscreen) ngay trên runner Windows.
3. **Đóng gói toàn bộ thư viện phụ thuộc vào thư mục `dist/`:**
   - Chạy `windeployqt --release --no-compiler-runtime --no-translations --no-opengl-sw dist\calculator.exe` để tự động gom toàn bộ DLL của Qt (`Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, ...) và plugin giao diện Windows (`platforms/qwindows.dll`, `styles/`, `imageformats/`).
   - Copy trực tiếp các file **MSVC C++ Runtime DLL** (`Microsoft.VC14*.CRT\*.dll` như `vcruntime140.dll`, `msvcp140.dll`, ...) vào cạnh `calculator.exe` theo cơ chế *app-local deployment*.
4. **Tạo file cài đặt duy nhất:** Gọi trình biên dịch Inno Setup (`ISCC.exe` có sẵn trên `windows-latest`) để xuất ra **`Output/Calculator-Setup.exe`**.
5. **Xuất bản file `.exe`:** Upload `Calculator-Setup.exe` lên mục **Actions Artifacts** (`Calculator-Setup-Windows`) và tự động tạo **GitHub Release** khi gắn tag phiên bản (`v*`).

### Bước 3: Đẩy cấu hình lên GitHub và chạy workflow
- Sử dụng `.gitignore` để giữ kho lưu trữ sạch sẽ, sau đó đẩy lên GitHub (`git push`).
- GitHub Actions tự động thực thi toàn bộ quy trình build, test, đóng gói và tạo thành công file **`Calculator-Setup.exe`**.

### Bước 4: Tải và kiểm chứng thực tế trên máy Windows sạch
- Tải `Calculator-Setup.exe` từ **GitHub Actions (Artifacts)** hoặc **Releases**.
- Cài đặt và chạy trực tiếp trên môi trường Windows không cài sẵn Qt, không cài trình biên dịch C++ và không cài thêm runtime nào khác.

---

## 2. Chứng minh không cần cài đặt môi trường vẫn chạy được ứng dụng

### Cơ sở kỹ thuật (Vì sao máy Windows đích không cần cài gì?)

| Thành phần ứng dụng cần để chạy | Cách thông thường (phải tự cài) | Cách đã xử lý trong GitHub Actions |
| :--- | :--- | :--- |
| **Trình biên dịch C++ & CMake/Ninja** | Phải cài Visual Studio / MinGW và tự build trên máy | Biên dịch hoàn toàn trên runner cloud `windows-latest` của GitHub Actions |
| **Thư viện Qt 6 & Windows QPA Plugin** | Phải cài Qt SDK trên máy đích | `windeployqt` tự động gom đầy đủ `Qt6*.dll` và `platforms/qwindows.dll` vào gói phát hành |
| **C++ Runtime (`vcruntime140.dll`, `msvcp140.dll`, ...)** | Phải tải & cài thêm *Visual C++ Redistributable* | Copy trực tiếp bộ DLL runtime (`Microsoft.VC14*.CRT\*.dll`) đặt cạnh `calculator.exe` |
| **Quyền cài đặt hệ thống (Admin)** | Cần quyền Administrator để cài vào `Program Files` | Inno Setup dùng `PrivilegesRequired=lowest`, cài gọn trong thư mục người dùng |
| **Phân phối nhiều file `.dll` rời rạc** | Dễ thất lạc file khi copy | Inno Setup đóng gói tất cả thành **duy nhất 1 file `Calculator-Setup.exe`** |

### Kết quả kiểm chứng thực tế
- **Trạng thái GitHub Actions:** Workflow `Build Windows Installer (.exe)` chạy thành công từ đầu đến cuối (build Release, pass test tự động, đóng gói Inno Setup và xuất file `Calculator-Setup.exe`).
- **Kiểm chứng trên Windows sạch (không cài môi trường phát triển):**
  - Mở `Calculator-Setup.exe` → quá trình cài đặt diễn ra bình thường, không yêu cầu quyền Admin và không báo thiếu thành phần hệ thống.
  - Khởi chạy **Calculator** sau khi cài → cửa sổ ứng dụng mở lên ngay lập tức, **không gặp lỗi thiếu DLL** (`Qt6Widgets.dll`, `platforms/qwindows.dll`, `vcruntime140.dll`, ...) và sử dụng đầy đủ chức năng.

→ **Kết luận:** Nhờ quy trình build tự động và đóng gói khép kín toàn bộ phụ thuộc (Qt DLL + Platform Plugin + MSVC CRT DLL) bằng **GitHub Actions + Inno Setup**, người dùng Windows chỉ cần tải đúng 1 file **`Calculator-Setup.exe`** là có thể cài và chạy ứng dụng ngay mà không cần cài đặt bất kỳ môi trường nào.

---

## 3. Hướng dẫn nhanh cho người dùng Windows

1. Tải **`Calculator-Setup.exe`** từ tab **Actions** (mục *Artifacts → `Calculator-Setup-Windows`*) hoặc từ mục **Releases** của repository.
2. Click đúp vào **`Calculator-Setup.exe`** để cài đặt.
   > **Lưu ý:** Vì file cài đặt chưa gắn chứng chỉ ký số thương mại, lần đầu chạy Windows Defender SmartScreen có thể hiển thị *"Windows protected your PC"* → chọn **More info → Run anyway** để tiếp tục.
3. Bấm **Next → Install → Finish** và mở ứng dụng **Calculator** trực tiếp từ Start Menu hoặc Desktop.
