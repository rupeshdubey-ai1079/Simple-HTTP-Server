#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>

#define PORT        8080
#define BACKLOG     10
#define BUFFER_SIZE 4096
#define WWW_ROOT    "./www"

typedef struct { int client_fd; } ClientArgs;

const char* getMimeType(const char *path) {
    const char *ext = strrchr(path, '.');
    if (!ext) return "application/octet-stream";
    if (!strcmp(ext,".html")||!strcmp(ext,".htm")) return "text/html";
    if (!strcmp(ext,".css"))  return "text/css";
    if (!strcmp(ext,".js"))   return "application/javascript";
    if (!strcmp(ext,".png"))  return "image/png";
    if (!strcmp(ext,".jpg")||!strcmp(ext,".jpeg")) return "image/jpeg";
    if (!strcmp(ext,".json")) return "application/json";
    return "text/plain";
}

void sendResponse(int fd, int status, const char *status_msg,
                  const char *content_type, const char *body, long body_len) {
    char header[512];
    time_t now = time(NULL);
    char date_buf[64];
    strftime(date_buf, sizeof(date_buf), "%a, %d %b %Y %H:%M:%S GMT", gmtime(&now));
    int hlen = snprintf(header, sizeof(header),
        "HTTP/1.1 %d %s\r\nDate: %s\r\nServer: RupeshHTTP/1.0\r\n"
        "Content-Type: %s\r\nContent-Length: %ld\r\nConnection: close\r\n\r\n",
        status, status_msg, date_buf, content_type, body_len);
    write(fd, header, hlen);
    if (body && body_len > 0) write(fd, body, body_len);
}

void handleClient(int client_fd) {
    char buffer[BUFFER_SIZE] = {0};
    read(client_fd, buffer, BUFFER_SIZE-1);
    char method[8], path[256], version[16];
    sscanf(buffer, "%s %s %s", method, path, version);
    printf("  [%s] %s\n", method, path);

    if (strcmp(method,"GET") != 0) {
        const char *b = "<h1>405 Method Not Allowed</h1>";
        sendResponse(client_fd, 405, "Method Not Allowed", "text/html", b, strlen(b));
        return;
    }
    char file_path[512];
    if (strcmp(path,"/") == 0)
        snprintf(file_path, sizeof(file_path), "%s/index.html", WWW_ROOT);
    else
        snprintf(file_path, sizeof(file_path), "%s%s", WWW_ROOT, path);

    int fd = open(file_path, O_RDONLY);
    if (fd < 0) {
        const char *b = "<html><body><h1>404 Not Found</h1><p>RupeshHTTP</p></body></html>";
        sendResponse(client_fd, 404, "Not Found", "text/html", b, strlen(b));
        return;
    }
    struct stat st;
    fstat(fd, &st);
    char *file_buf = malloc(st.st_size);
    read(fd, file_buf, st.st_size);
    close(fd);
    sendResponse(client_fd, 200, "OK", getMimeType(file_path), file_buf, st.st_size);
    free(file_buf);
}

void* threadHandler(void *arg) {
    ClientArgs *ca = (ClientArgs*)arg;
    handleClient(ca->client_fd);
    close(ca->client_fd);
    free(ca);
    return NULL;
}

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) { perror("socket"); exit(1); }
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    struct sockaddr_in addr = {
        .sin_family      = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port        = htons(PORT)
    };
    if (bind(server_fd,(struct sockaddr*)&addr,sizeof(addr))<0) { perror("bind"); exit(1); }
    if (listen(server_fd, BACKLOG) < 0) { perror("listen"); exit(1); }

    printf("=== RupeshHTTP Server v1.0 ===\n");
    printf("By: Rupesh Dubey\n");
    printf("Listening on http://localhost:%d\n", PORT);
    printf("Root: ./www\n\n");

    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd,(struct sockaddr*)&client_addr,&client_len);
        if (client_fd < 0) { perror("accept"); continue; }
        printf("[+] Connection from %s\n", inet_ntoa(client_addr.sin_addr));
        pthread_t tid;
        ClientArgs *ca = malloc(sizeof(ClientArgs));
        ca->client_fd = client_fd;
        pthread_create(&tid, NULL, threadHandler, ca);
        pthread_detach(tid);
    }
    return 0;
}