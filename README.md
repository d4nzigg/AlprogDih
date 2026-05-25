## Cara Menjalankan Program

### 1. Prasyarat
* **OS:** Windows
* **Compiler:** GCC/G++ (MinGW/UCRT64)
* **Terminal:** PowerShell / CMD / Terminal bawaan VSCode

### 2. Kompilasi Kode
Buka 2 terminal di dalam folder proyek, lalu jalankan dua perintah ini secara berurutan. Masing masing di 1 terminal:

```bash
g++ server.cpp -o server.exe -lws2_32
g++ main.cpp -o main.exe -lws2_32

### 3. Aktivasi server dan main
Di terminal server tulis .\server.exe
Di terminal klien/main .\main.exe
Saat server aktif, server menunggu data dari main.