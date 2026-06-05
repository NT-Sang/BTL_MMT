# SƠ ĐỒ KHỐI TOÀN BỘ PROJECT — FTP CLIENT-SERVER

```
╔══════════════════════════════════════════════════════════════════════════════╗
║                           GIAO THỨC MẠNG (TCP/IP)                          ║
║                      Packet định dạng nhị phân (5 bytes header + data)     ║
╚══════════════════════════════════════════════════════════════════════════════╝
         ▲                                        ▲
         │                                        │
    send_packet() │                           recv_packet()
    recv_packet() │                           send_packet()
         │                                        │
         ▼                                        ▼
┌──────────────────────────────────┐   ┌──────────────────────────────────────┐
│         CLIENT (client.exe)       │   │         SERVER (server.exe)          │
├──────────────────────────────────┤   ├──────────────────────────────────────┤
│                                  │   │                                      │
│  ┌──────────────────────────┐    │   │   ┌──────────────────────────────┐   │
│  │     Client/main.c        │    │   │   │     Server/main.c            │   │
│  │  (CHÍNH - Vòng lặp REPL) │    │   │   │  (CHÍNH - Vòng lặp accept)   │   │
│  │                          │    │   │   │                              │   │
│  │  main():                 │    │   │   │  main():                     │   │
│  │  1. SOCKET_INIT          │    │   │   │  1. SOCKET_INIT              │   │
│  │  2. connect_to_server()  │◄───┼───┼──►│  2. socket() → bind()       │   │
│  │  3. Vòng lặp REPL:      │    │   │   │  3. listen(server, 5)        │   │
│  │     - Đọc lệnh từ bàn    │    │   │   │  4. init_file_manager()      │   │
│  │       phím (fgets)       │    │   │   │  5. while(1): accept()      │   │
│  │     - parse_command()    │    │   │   │     → handle_client()        │   │
│  │     - Tạo Packet         │    │   │   │                              │   │
│  │     - send_packet()      │────┼───┼──►│                              │   │
│  │     - Xử lý response:   │◄───┼───┼────│                              │   │
│  │       dir/cd → recv()   │    │   │   │                              │   │
│  │       get → receive()   │    │   │   │                              │   │
│  │  4. disconnect()        │    │   │   │                              │   │
│  │  5. SOCKET_CLEANUP      │    │   │   │                              │   │
│  └──────────────────────────┘    │   │   └──────────────────────────────┘   │
│                                  │   │                                      │
│  ┌──────────────────────────┐    │   │   ┌──────────────────────────────┐   │
│  │  Client/parser.c         │    │   │   │  Server/command_handler.c    │   │
│  │  (PHÂN TÍCH LỆNH)        │    │   │   │  (XỬ LÝ LỆNH - ĐIỀU PHỐI)   │   │
│  │                          │    │   │   │                              │   │
│  │  parse_command(input,    │    │   │   │  handle_client(sock):        │   │
│  │    cmd, arg):            │    │   │   │  1. reset_directory()        │   │
│  │  - Bỏ khoảng trắng đầu   │    │   │   │  2. while(1):               │   │
│  │  - Tách cmd/arg tại dấu │    │   │   │     recv_packet() → switch:  │   │
│  │    space đầu tiên        │    │   │   │                              │   │
│  │  - cmd → lowercase       │    │   │   │     CMD_DIR:                 │   │
│  │  - return 0 (ok) / -1    │    │   │   │       list_directory(sock)   │   │
│  │                          │    │   │   │                              │   │
│  │  Input:  "dir"           │    │   │   │     CMD_CD:                  │   │
│  │  Output: cmd="dir"       │    │   │   │       change_directory(dir)  │   │
│  │          arg=""          │    │   │   │       → RESP_OK / ERROR      │   │
│  │                          │    │   │   │                              │   │
│  │  Input:  "cd subdir"    │    │   │   │     CMD_GET:                  │   │
│  │  Output: cmd="cd"        │    │   │   │       if !is_path_safe():    │   │
│  │          arg="subdir"    │    │   │   │         RESP_ERROR           │   │
│  │                          │    │   │   │       else: send_file()      │   │
│  │  Input:  "get a.txt"    │    │   │   │                              │   │
│  │  Output: cmd="get"       │    │   │   │     default: RESP_ERROR      │   │
│  │          arg="a.txt"     │    │   │   │                              │   │
│  └──────────────────────────┘    │   │   └──────────────────────────────┘   │
│                                  │   │                                      │
│  ┌──────────────────────────┐    │   │   ┌──────────────────────────────┐   │
│  │  Client/network.c        │    │   │   │  Server/file_manager.c       │   │
│  │  (KẾT NỐI MẠNG)          │    │   │   │  (QUẢN LÝ THƯ MỤC & FILE)    │   │
│  │                          │    │   │   │                              │   │
│  │  connect_to_server(      │    │   │   │  [static] current_dir[MAX]   │   │
│  │    ip, port) → socket:   │    │   │   │  [static] root_dir[MAX]      │   │
│  │  - socket(AF_INET, ...)  │    │   │   │                              │   │
│  │  - connect() → INVALID   │    │   │   │  init_file_manager(dir):     │   │
│  │                          │    │   │   │    CHDIR(dir) → GETCWD()     │   │
│  │  disconnect(sock):       │    │   │   │                              │   │
│  │    closesocket(sock)     │    │   │   │  reset_directory():          │   │
│  │                          │    │   │   │    CHDIR(root_dir)           │   │
│  └──────────────────────────┘    │   │   │                              │   │
│                                  │   │   │  list_directory(sock) → int: │   │
│  ┌──────────────────────────┐    │   │   │    FindFirstFile/opendir     │   │
│  │  Client/file_receiver.c  │    │   │   │    Bỏ qua .,..               │   │
│  │  (NHẬN FILE)             │    │   │   │    Gửi RESP_DATA             │   │
│  │                          │    │   │   │                              │   │
│  │  receive_file(sock,      │    │   │   │  change_directory(dir) → int:│   │
│  │    filename) → int:      │    │   │   │    CHDIR(dir) → GETCWD()     │   │
│  │                          │    │   │   │    is_path_safe()?           │   │
│  │  1. recv_packet          │    │   │   │    Cập nhật current_dir      │   │
│  │     → RESP_FILE_INFO     │    │   │   │                              │   │
│  │     (chứa kích thước)    │    │   │   │  is_path_safe(path) → 0/1:   │   │
│  │  2. Mở file để ghi       │◄───┼───┼────│    _fullpath/realpath        │   │
│  │  3. while(1):            │    │   │   │    && strncmp(root_dir) = 0  │   │
│  │     - RESP_FILE → ghi    │    │   │   │                              │   │
│  │     - RESP_FILE_END→done│    │   │   │  get_current_dir() → char*   │   │
│  │     - RESP_ERROR → xóa   │    │   │   │                              │   │
│  │  4. Hiển thị % tiến trình│    │   │   └──────────────────────────────┘   │
│  │                          │    │   │                                      │
│  └──────────────────────────┘    │   │   ┌──────────────────────────────┐   │
│                                  │   │   │  Server/file_sender.c        │   │
│                                  │   │   │  (GỬI FILE)                  │   │
│                                  │   │   │                              │   │
│                                  │   │   │  send_file(sock, path) → int:│   │
│                                  │   │   │  1. fopen(path, "rb")        │   │
│                                  │   │   │  2. stat() → lấy kích thước  │   │
│                                  │   │   │  3. Gửi RESP_FILE_INFO       │   │
│                                  │   │   │  4. while(fread → RESP_FILE) │   │
│                                  │   │   │  5. Gửi RESP_FILE_END        │   │
│                                  │   │   │                              │   │
│                                  │   │   │  Phân mảnh file thành các    │   │
│                                  │   │   │  gói nhỏ (chunk) 8192 bytes  │   │
│                                  │   │   └──────────────────────────────┘   │
│                                  │   │                                      │
│  ┌──────────────────────────┐    │   │                                      │
│  │  shared/net_util.c       │◄───┼───┼──►  shared/net_util.c               │
│  │  (TRUYỀN NHẬN GÓI TIN)   │    │   │   (TRUYỀN NHẬN GÓI TIN)            │
│  │                          │    │   │                                      │
│  │  send_packet(sock,pkt):  │    │   │   send_packet(sock,pkt):             │
│  │  - Gửi header (5 bytes)  │    │   │   - Gửi header (5 bytes)            │
│  │  - Gửi pkt->len bytes    │    │   │   - Gửi pkt->len bytes              │
│  │  - Xử lý gửi từng phần   │    │   │   - Xử lý gửi từng phần             │
│  │                          │    │   │                                      │
│  │  recv_packet(sock,pkt):  │    │   │   recv_packet(sock,pkt):             │
│  │  - Đọc 5 bytes header    │    │   │   - Đọc 5 bytes header              │
│  │  - Đọc pkt->len bytes    │    │   │   - Đọc pkt->len bytes              │
│  │  - Kiểm tra overflow     │    │   │   - Kiểm tra overflow               │
│  │  - Null-terminate data   │    │   │   - Null-terminate data             │
│  └──────────────────────────┘    │   │                                      │
│                                  │   │                                      │
│  ┌──────────────────────────┐    │   │   ┌──────────────────────────────┐   │
│  │  shared/protocol.h       │    │   │   │  shared/protocol.h           │   │
│  │  (ĐỊNH NGHĨA GIAO THỨC)  │    │   │   │  (ĐỊNH NGHĨA GIAO THỨC)     │   │
│  └──────────────────────────┘    │   │   └──────────────────────────────┘   │
│                                  │   │                                      │
│  ┌──────────────────────────┐    │   │   ┌──────────────────────────────┐   │
│  │  shared/common.h         │    │   │   │  shared/common.h             │   │
│  │  (NỀN TẢNG ĐA NỀN TẢNG)  │    │   │   │  (NỀN TẢNG ĐA NỀN TẢNG)     │   │
│  └──────────────────────────┘    │   │   └──────────────────────────────┘   │
└──────────────────────────────────┘   └──────────────────────────────────────┘
```

---

## CHI TIẾT LUỒNG DỮ LIỆU CHO TỪNG LỆNH

### 1. Lệnh `dir`

```
[Client]                         [Server]
   │                                │
   ├─ parse_command("dir")          │
   ├─ Packet: code=CMD_DIR(0x01)    │
   │       len=0                    │
   ├─ send_packet() ────TCP────►   │
   │                                ├─ recv_packet()
   │                                ├─ switch(CMD_DIR)
   │                                ├─ list_directory(sock)
   │                                │   ├─ FindFirstFile/opendir(".")
   │                                │   ├─ Bỏ qua ".", ".."
   │                                │   ├─ Ghép tên file + "\n"
   │                                │   └─ Gửi RESP_DATA
   │                                ├─ send_packet() ────TCP────►
   │◄───TCP─────────────────────────┘
   ├─ recv_packet()
   ├─ RESP_DATA? → in danh sách file
```

### 2. Lệnh `cd subdir`

```
[Client]                              [Server]
   │                                     │
   ├─ parse_command("cd subdir")         │
   ├─ Packet: code=CMD_CD(0x02)          │
   │       len=6, data="subdir"          │
   ├─ send_packet() ────────TCP──────►   │
   │                                     ├─ recv_packet()
   │                                     ├─ switch(CMD_CD)
   │                                     ├─ change_directory("subdir")
   │                                     │   ├─ CHDIR("subdir")
   │                                     │   ├─ GETCWD() → resolved
   │                                     │   ├─ is_path_safe(resolved)?
   │                                     │   │   ├─ _fullpath/realpath
   │                                     │   │   └─ So sánh với root_dir
   │                                     │   ├─ Safe? → cập nhật current_dir
   │                                     │   └─ Không? → CHDIR(cũ), return -1
   │                                     ├─ Thành công → RESP_OK "Changed to:..."
   │                                     │  Thất bại  → RESP_ERROR "Dir not found"
   │                                     ├─ send_packet() ────TCP────►
   │◄───TCP──────────────────────────────┘
   ├─ recv_packet()
   ├─ RESP_OK? → in thông báo
   ├─ RESP_ERROR? → in lỗi
```

### 3. Lệnh `get file.txt`

```
[Client]                              [Server]
   │                                     │
   ├─ parse_command("get file.txt")      │
   ├─ Packet: code=CMD_GET(0x03)         │
   │       len=8, data="file.txt"        │
   ├─ send_packet() ────────TCP──────►   │
   │                                     ├─ recv_packet()
   │                                     ├─ switch(CMD_GET)
   │                                     ├─ is_path_safe("file.txt")?
   │                                     │   └─ An toàn → send_file()
   │                                     │
   │                                     ├─ send_file(sock, "file.txt")
   │                                     │   ├─ fopen("file.txt", "rb") ──► ổ cứng
   │                                     │   ├─ stat() → 102400 bytes
   │                                     │   ├─ Gửi RESP_FILE_INFO "102400"
   │                                     │   ├─ [Loop] fread 8192 bytes
   │                                     │   │   └─ Gửi RESP_FILE (chunk 1)
   │                                     │   ├─ [Loop] fread 8192 bytes
   │                                     │   │   └─ Gửi RESP_FILE (chunk 2)
   │                                     │   ├─ ... (các chunk tiếp theo)
   │                                     │   └─ Gửi RESP_FILE_END
   │                                     │
   │◄───RESP_FILE_INFO (file_size)───────┤
   │◄───RESP_FILE chunk 1 (8192 bytes)──┤
   │◄───RESP_FILE chunk 2 (8192 bytes)──┤
   │◄─── ...                             │
   │◄───RESP_FILE_END ───────────────────┤
   │                                     │
   ├─ receive_file(sock, "file.txt")     │
   │   ├─ recv_packet() → RESP_FILE_INFO │
   │   │   (kích thước: 102400)          │
   │   ├─ MKDIR("client_files")          │
   │   ├─ fopen("client_files/file.txt") │
   │   ├─ [Loop]:                       │
   │   │   recv RESP_FILE → fwrite       │
   │   │   Hiển thị % progress           │
   │   │   (0%...50%...75%...100%)       │
   │   ├─ recv RESP_FILE_END → done     │
   │   └─ In "Downloaded successfully"   │
   │                                     │
   │  File đã được lưu vào               │
   │  client_files/file.txt              │
```

---

## CẤU TRÚC GÓI TIN (PACKET FORMAT)

```
Kích thước header: 5 bytes (cố định)
Đóng gói: #pragma pack(push, 1) → không có padding

┌───────┬───────────┬──────────────────────────────────────┐
│ code  │    len    │               data                    │
│ 1 byte│ 4 bytes   │            len bytes                  │
│ (byte)│(unsigned  │          (char array)                 │
│       │  int)     │  (tối đa BUFFER_SIZE = 8192 bytes)   │
└───────┴───────────┴──────────────────────────────────────┘

Các loại gói tin:                     Ví dụ:
 ┌─────────────────────┬──────┬──────────────────────────────┐
 │ Mã (hex)            │ Ý nghĩa       │ Dữ liệu             │
 ├─────────────────────┼──────┼──────────────────────────────┤
 │ CMD_DIR     = 0x01  │ Yêu cầu dir   │ (không có)          │
 │ CMD_CD      = 0x02  │ Yêu cầu cd    │ Tên thư mục         │
 │ CMD_GET     = 0x03  │ Yêu cầu get   │ Tên file            │
 ├─────────────────────┼──────┼──────────────────────────────┤
 │ RESP_OK     = 0x10  │ Thành công    │ Thông báo           │
 │ RESP_ERROR  = 0x11  │ Thất bại      │ Thông báo lỗi       │
 │ RESP_DATA   = 0x12  │ Dữ liệu       │ Nội dung (dir list) │
 │ RESP_FILE   = 0x13  │ File chunk    │ Bytes nhị phân      │
 │ RESP_FILE_END=0x14  │ Kết thúc file │ (không có)          │
 │ RESP_FILE_INFO=0x15 │ Thông tin file│ Kích thước (số)     │
 └─────────────────────┴──────┴──────────────────────────────┘
```

---

## QUAN HỆ GIỮA CÁC MODULE (DEPENDENCY GRAPH)

```
                         ╔══════════════════════╗
                         ║    shared/protocol.h  ║  ← Định nghĩa hằng số, Packet, enum
                         ╚══════════════════════╝
                                   │
                          ┌────────┴────────┐
                          ▼                 ▼
                 ╔══════════════════╗  ╔══════════════════╗
                 ║  shared/common.h  ║  ║ shared/net_util.h║
                 ║(Đa nền tảng:     ║  ║ send_packet()    ║
                 ║ Win/Linux macros)║  ║ recv_packet()    ║
                 ╚══════════════════╝  ╚══════════════════╝
                          │                    │
           ┌──────────────┼──────────────┐     │
           ▼              ▼              ▼     ▼
   ╔════════════╗  ╔════════════╗  ╔════════════╗
   ║Client/là gì ║  ║Client/     ║  ║Client/     ║
   ║network.h   ║  ║parser.h    ║  ║file_receiver║
   ╚════════════╝  ╚════════════╝  ║.h          ║
                                   ╚════════════╝
           │              │               │
           └──────┬───────┴───────┬───────┘
                  ▼               ▼
          ╔═══════════════════════╗
          ║    Client/main.c     ║  ← Vòng lặp REPL chính
          ╚═══════════════════════╝

                          ||
                    (TCP Socket)
                          ||

          ╔═══════════════════════╗
          ║    Server/main.c     ║  ← Vòng lặp accept() chính
          ╚═══════════════════════╝
                  │
                  ▼
          ╔═══════════════════════╗
          ║ Server/command_handler║  ← switch(CMD) điều phối
          ╚═══════════════════════╝
             │            │
             ▼            ▼
   ╔═══════════════╗  ╔═══════════════╗
   ║Server/        ║  ║Server/        ║
   ║file_manager   ║  ║file_sender    ║
   ║(dir, cd,      ║  ║(get: đọc file║
   ║ path safety)  ║  ║ gửi chunks)  ║
   ╚═══════════════╝  ╚══════════════╝
             │               │
             ▼               ▼
     ╔═══════════════╗  ╔══════════════╗
     ║server_files/  ║  ║ Hệ thống file║
     ║ (thư mục gốc) ║  ║ (ổ cứng)    ║
     ╚═══════════════╝  ╚══════════════╝
```

---

## SƠ ĐỒ LUỒNG XỬ LÝ TRONG SERVER (PER-CONNECTION)

```
┌─────────────────────────────────────────────────────────────────────┐
│                   handle_client(socket_t sock)                       │
│  Mỗi client kết nối → một instance của hàm này chạy (đồng bộ)       │
│                                                                     │
│  ┌──────────────────────────────────────────────────────────────┐   │
│  │ reset_directory()  // Đưa thư mục làm việc về root_dir       │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                  │                                  │
│  ┌──────────────────────────────▼──────────────────────────────┐   │
│  │                      VÒNG LẶP CHÍNH                         │   │
│  │                                                             │   │
│  │  ┌─────────────┐    ┌──────────────┐    ┌───────────────┐  │   │
│  │  │ recv_packet  │───►│  switch      │───►│ Xử lý lệnh    │  │   │
│  │  │ (chờ lệnh)   │    │ (pkt.code)   │    │ + send_packet │  │   │
│  │  └─────────────┘    └──────────────┘    └───────────────┘  │   │
│  │         │                                                   │   │
│  │         ▼                                                   │   │
│  │    Lỗi/ngắt → return (kết thúc connection)                  │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                                                     │
│  Các nhánh switch:                                                  │
│  ┌──────────┬────────────────┬────────────────────────────────────┐ │
│  │ Mã lệnh  │ Hành động      │ Response                          │ │
│  ├──────────┼────────────────┼────────────────────────────────────┤ │
│  │ CMD_DIR  │ list_directory │ RESP_DATA (danh sách file)        │ │
│  │ CMD_CD   │ change_directory│ RESP_OK / RESP_ERROR              │ │
│  │ CMD_GET  │ is_path_safe +  │ RESP_FILE_INFO + RESP_FILE*       │ │
│  │          │ send_file      │ + RESP_FILE_END / RESP_ERROR      │ │
│  │ default  │ -              │ RESP_ERROR (unknown command)      │ │
│  └──────────┴────────────────┴────────────────────────────────────┘ │
└─────────────────────────────────────────────────────────────────────┘
```

---

## SƠ ĐỒ LUỒNG XỬ LÝ TRONG CLIENT (REPL)

```
┌─────────────────────────────────────────────────────────────────────┐
│                     Client/main.c — VÒNG LẶP REPL                    │
│                                                                     │
│  ┌──────────────────────────────────────────────────────────────┐   │
│  │  In prompt "> "                                              │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                  │                                  │
│  ┌──────────────────────────────▼──────────────────────────────┐   │
│  │  fgets() đọc input từ bàn phím                              │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                  │                                  │
│  ┌──────────────────────────────▼──────────────────────────────┐   │
│  │  Bỏ ký tự '\n' cuối dòng                                    │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                  │                                  │
│  ┌──────────────────────────────▼──────────────────────────────┐   │
│  │  parse_command(input, cmd, arg)                              │   │
│  │  return -1 (rỗng) → continue (bỏ qua)                       │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                  │                                  │
│  ┌──────────────────────────────▼──────────────────────────────┐   │
│  │  Xác định lệnh:                                             │   │
│  │                                                             │   │
│  │  ┌──────┬────────────┬────────────────────────────────────┐ │   │
│  │  │ cmd  │ Hành động  │ Packet                             │ │   │
│  │  ├──────┼────────────┼────────────────────────────────────┤ │   │
│  │  │ quit │ break      │ (không gửi server)                 │ │   │
│  │  │ dir  │ gửi + nhận │ pkt.code=CMD_DIR, pkt.len=0       │ │   │
│  │  │ cd   │ gửi + nhận │ pkt.code=CMD_CD, data=arg         │ │   │
│  │  │ get  │ gửi + file  │ pkt.code=CMD_GET, data=arg       │ │   │
│  │  │ else │ in lỗi → cont│ (không gửi server)               │ │   │
│  │  └──────┴────────────┴────────────────────────────────────┘ │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                  │                                  │
│  ┌──────────────────────────────▼──────────────────────────────┐   │
│  │  send_packet(sock, &pkt)  // Gửi lệnh đến server            │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                  │                                  │
│  ┌──────────────────────────────▼──────────────────────────────┐   │
│  │  Nhận phản hồi:                                             │   │
│  │                                                             │   │
│  │  ┌──────┬────────────────────────────────────────────────┐  │   │
│  │  │ dir  │ recv_packet() → in resp.data                    │  │   │
│  │  │ cd   │ recv_packet() → in resp.data                    │  │   │
│  │  │ get  │ receive_file(sock, arg)                         │  │   │
│  │  │      │   → RESP_FILE_INFO + chunk* + RESP_FILE_END     │  │   │
│  │  └──────┴────────────────────────────────────────────────┘  │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                  │                                  │
│  ┌──────────────────────────────▼──────────────────────────────┐   │
│  │  while(1) → quay lại bước đầu                               │   │
│  └──────────────────────────────────────────────────────────────┘   │
│                                                                     │
│  Khi quit/exit: disconnect(sock) + SOCKET_CLEANUP → return 0       │
└─────────────────────────────────────────────────────────────────────┘
```

---

## KIẾN TRÚC TỔNG THỂ — MÔ HÌNH PHÂN LỚP

```
┌─────────────────────────────────────────────────────────────────────┐
│                      LỚP ỨNG DỤNG                                    │
│                                                                     │
│  ┌─────────────────────────┐      ┌──────────────────────────────┐  │
│  │      CLIENT SIDE        │      │       SERVER SIDE             │  │
│  │                         │      │                              │  │
│  │  User Interface (REPL)  │      │  Command Handler (switch)    │  │
│  │  Parser                 │      │  File Manager (dir/cd)       │  │
│  │  File Receiver          │      │  File Sender (get)           │  │
│  └─────────────────────────┘      └──────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────────┘
                                   │
┌─────────────────────────────────────────────────────────────────────┐
│                      LỚP GIAO THỨC                                  │
│                                                                     │
│  ┌─────────────────────────────────────────────────────────────┐  │
│  │  Packet (code + len + data) — định dạng nhị phân             │  │
│  │  send_packet / recv_packet — xử lý đóng/mở gói               │  │
│  └─────────────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────────┘
                                   │
┌─────────────────────────────────────────────────────────────────────┐
│                      LỚP MẠNG (TCP)                                 │
│                                                                     │
│  ┌─────────────────────────────────────────────────────────────┐  │
│  │  socket → connect/bind → listen/accept → send/recv → close  │  │
│  │  Chạy trên TCP port 8888 (mặc định)                         │  │
│  └─────────────────────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────────┘
                                   │
┌─────────────────────────────────────────────────────────────────────┐
│                      LỚP HỆ THỐNG                                   │
│                                                                     │
│  ┌────────────────────┐      ┌──────────────────────────────────┐  │
│  │ server_files/      │      │ client_files/                    │  │
│  │ (thư mục gốc)      │      │ (thư mục download)               │  │
│  └────────────────────┘      └──────────────────────────────────┘  │
└─────────────────────────────────────────────────────────────────────┘
```

---

## THỐNG KÊ CODE

| Module          | Files | Chức năng                                  |
|-----------------|-------|--------------------------------------------|
| shared/         | 4     | Nền tảng, giao thức, đóng/mở gói tin       |
| Server/         | 6     | Nhận kết nối, xử lý lệnh, quản lý thư mục, gửi file |
| Client/         | 6     | Giao diện dòng lệnh, phân tích lệnh, kết nối, nhận file |
| Makefile        | 1     | Biên dịch server.exe + client.exe           |
| **Tổng cộng**   | **17 source files** |                                |
