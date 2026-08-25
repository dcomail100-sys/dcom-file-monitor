#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <sys/inotify.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <openssl/evp.h>
#include <time.h>

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

void send_email_smtp(const char *to_email, const char *subject, const char *body) {
    struct sockaddr_in server;
    struct hostent *hp;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return;

    hp = gethostbyname("localhost"); 
    if (hp == NULL) {
        close(sock);
        return;
    }

    memcpy(&server.sin_addr, hp->h_addr, hp->h_length);
    server.sin_family = AF_INET;
    server.sin_port = htons(25);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) >= 0) {
        char buf[2048];
        read(sock, buf, sizeof(buf));
        
        write(sock, "HELO localhost\r\n", 16);
        read(sock, buf, sizeof(buf));

        snprintf(buf, sizeof(buf), "MAIL FROM:<security-shield@local>\r\n");
        write(sock, buf, strlen(buf));
        read(sock, buf, sizeof(buf));

        snprintf(buf, sizeof(buf), "RCPT TO:<%s>\r\n", to_email);
        write(sock, buf, strlen(buf));
        read(sock, buf, sizeof(buf));

        write(sock, "DATA\r\n", 6);
        read(sock, buf, sizeof(buf));

        snprintf(buf, sizeof(buf), "Subject: %s\r\nTo: %s\r\n\r\n%s\r\n.\r\n", subject, to_email, body);
        write(sock, buf, strlen(buf));
        read(sock, buf, sizeof(buf));

        write(sock, "QUIT\r\n", 6);
    }
    close(sock);
}

int main() {
    // نظام فحص رخصة الاشتراك - نسخة تجريبية تنتهي بعد 4 أيام (6 جويلية 2026)
    time_t current_time = time(NULL);
    struct tm expiry_date;
    
    expiry_date.tm_year = 2026 - 1900; // سنة 2026
    expiry_date.tm_mon = 7 - 1;        // شهر جويلية (7)
    expiry_date.tm_mday = 6;           // يوم 6 (بعد 4 أيام من اليوم)
    expiry_date.tm_hour = 23;          // الساعة 11 ليلاً
    expiry_date.tm_min = 59;
    expiry_date.tm_sec = 59;
    expiry_date.tm_isdst = -1;

    time_t expiry_time = mktime(&expiry_date);

    if (current_time > expiry_time) {
        printf("\033[1;31m[-] LICENSE EXPIRED: Your 4-day trial subscription has ended.\033[0m\n");
        printf("\033[1;31m[-] Please contact Developer Ali (fawzi9059@gmail.com) to renew.\033[0m\n");
        return 1;
    }

    char pat[512];
    char email[256];
    char email_sud[256];

    printf("\033[1;31m  █████  ██      ██ \033[0m\n");
    printf("\033[1;31m ██   ██ ██      ██ \033[0m\n");
    printf("\033[1;31m ███████ ██      ██ \033[0m\n");
    printf("\033[1;31m ██   ██ ██      ██ \033[0m\n");
    printf("\033[1;31m ██   ██ ███████ ██ \033[0m\n");
    printf("\033[1;32m[+] ======================================= [+]\033[0m\n");
    printf("\033[1;32m[+] CORE IDENTITY ACTIVATED: DEVELOPER ALI  [+]\033[0m\n");
    printf("\033[1;32m[+] ======================================= [+]\033[0m\n\n");

    printf("\033[1;36m[+] Enter the target file path to shield: \033[0m");
    fgets(pat, sizeof(pat), stdin);
    trim_newline(pat);

    printf("\033[1;36m[+] Enter your Alert Email: \033[0m");
    fgets(email, sizeof(email), stdin);
    trim_newline(email);

    printf("\033[1;36m[+] Enter Email Subject: \033[0m");
    fgets(email_sud, sizeof(email_sud), stdin);
    trim_newline(email_sud);

    daemon(1, 1);

    int fd = inotify_init();
    if (fd < 0) return 1;

    uint32_t mask = IN_MODIFY | IN_DELETE | IN_MOVE_SELF | IN_CREATE;
    inotify_add_watch(fd, pat, mask);
    
    char buffer[4096] __attribute__ ((aligned(__alignof__(struct inotify_event))));
    const struct inotify_event *event;
    
    while(1) {
        ssize_t len = read(fd, buffer, sizeof(buffer));
        if (len <= 0) break;

        for (char *ptr = buffer; ptr < buffer + len; ptr += sizeof(struct inotify_event) + event->len) {
            event = (const struct inotify_event *) ptr;

            int triggered = 0;
            char alert_msg[512] = "";

            if (event->mask & IN_MODIFY) {
                snprintf(alert_msg, sizeof(alert_msg), "❌ [SECURITY_ALERT] Active data modification detected at: %s", pat);
                triggered = 1;
            }
            else if (event->mask & IN_DELETE) {
                snprintf(alert_msg, sizeof(alert_msg), "🚨 [HIGH_RISK_EVENT] Critical! Target file has been destroyed: %s", pat);
                triggered = 1;
            }
            else if (event->mask & IN_MOVE_SELF) {
                snprintf(alert_msg, sizeof(alert_msg), "⚠️ [INTEGRITY_VIOLATION] File has been moved or renamed: %s", pat);
                triggered = 1;
            }

            if (triggered) {
                FILE *log_file = fopen("security_log.txt", "a");
                if (log_file) {
                    fprintf(log_file, "[%s] %s\n", email_sud, alert_msg);
                    fclose(log_file);
                }
                send_email_smtp(email, email_sud, alert_msg);
            }
        }

        int dd = open(pat, O_RDONLY);
        if (dd >= 0) {
            char VB[1000];
            ssize_t bytes_read = read(dd, VB, 1000);
            close(dd);
            
            EVP_MD_CTX *ctx = EVP_MD_CTX_new();
            EVP_DigestInit_ex(ctx, EVP_sha512(), NULL);
            EVP_DigestUpdate(ctx, VB, bytes_read > 0 ? bytes_read : 0);
            unsigned char ERTYUI[64];
            unsigned int ASDF;
            EVP_DigestFinal_ex(ctx, ERTYUI, &ASDF);
            EVP_MD_CTX_free(ctx);
        }
    }
    close(fd);
    return 0;
}
