# Multi-thread File Server

## System Requirement

- OS: Linux
- Compiler: GCC
- Build tool: Make

## Build

```sh
git clone https://github.com/jayxin/multi-thread_file_server
cd multi-thread_file_server
make
```

## Usage

```sh
# Server end
./fserver

# Client end
./fclient <ip address> <port number> <src path> <dst path>
# e.g.
./fclient 127.0.0.1 12345 /etc/passwd ./1.txt
```
