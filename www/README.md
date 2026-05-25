# RupeshHTTP Server

A lightweight and multi-threaded HTTP/1.1 server developed in C using POSIX socket programming and pthreads. This project demonstrates the core concepts of networking, concurrent client handling, and low-level system programming.

---

## Features

- Multi-threaded client handling using pthreads
- HTTP/1.1 request processing
- Static file serving from the `www` directory
- Supports HTML, CSS, JavaScript, JSON, PNG, and JPEG files
- TCP/IP socket programming
- Custom MIME type detection
- 404 Not Found error handling
- Lightweight and efficient architecture

---

## Technologies Used

- C Programming
- POSIX Sockets
- pthreads
- TCP/IP Networking
- GCC Compiler
- Linux/macOS System Calls

---

## Project Structure

```bash
.
├── http_server.c
├── Makefile
├── README.md
└── www
    └── index.html
```

---

## Compilation

Compile manually:

```bash
gcc http_server.c -o http_server -lpthread
```

Or compile using Makefile:

```bash
make
```

---

## Run the Server

```bash
./http_server
```

After starting the server, open the following URL in your browser:

```bash
http://localhost:8080
```

---

## How It Works

The server creates a TCP socket and listens for incoming HTTP client connections on port 8080. When a request is received, a separate thread is created using pthreads to handle the client independently. The requested files are loaded from the `www` directory and served directly to the browser with appropriate HTTP headers and MIME types.

---

## Supported Content Types

- HTML
- CSS
- JavaScript
- JSON
- PNG Images
- JPEG Images
- Plain Text Files

---

## Example Output

```bash
=== RupeshHTTP Server v1.0 ===
By: Rupesh Dubey
Listening on http://localhost:8080
Root: ./www
```

---

## Future Improvements

- HTTPS Support
- POST Request Handling
- Logging System
- Dynamic Content Rendering
- File Upload Support
- Authentication System
- Custom Error Pages

---

## Author

**Rupesh Dubey**

AI & ML Enthusiast | Systems Programming Learner