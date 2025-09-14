# ws-server

WebSocket++ echo server that consumes the shared protobuf messages.

## Dependencies (Ubuntu)
```bash
sudo apt install libwebsocketpp-dev libasio-dev protobuf-compiler libprotobuf-dev cmake g++
# Also install and *install* the messages project beforehand
```

## Build
```bash
mkdir -p build && cd build
cmake -DCMAKE_PREFIX_PATH=/usr/local ..
cmake --build . -j
./ws_server
```
