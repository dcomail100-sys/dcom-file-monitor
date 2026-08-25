# dcom-file-monitor

---

### 🇬🇧 English Documentation

`dcom-file-monitor` is a file integrity and security monitoring tool written in C for Linux systems.

#### ✨ Features
* **Real-Time Monitoring:** Uses the Linux `inotify` API to instantly detect file modifications, deletions, or renames.
* **Background Service:** Runs silently as a daemon to ensure continuous background protection.
* **Dual Alert System:** Logs security events locally to `security_log.txt` and triggers SMTP email notifications.
* **Cryptographic Integrity:** Computes SHA-512 hashes using OpenSSL to verify file states.

#### 🛠️ Requirements
* **OS:** Linux
* **Compiler:** GCC
* **Libraries:** OpenSSL (`libssl-dev`)

#### 📦 Building & Execution
1. Compile the tool:
   ```bash
   gcc file_monitor.c -o dcom_file_monitor -lssl -lcrypto

