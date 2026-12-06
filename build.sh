#!/bin/bash
set -e

if [ "$1" = "wasm" ]; then
    # Сборка под браузер (требует установленного emsdk)
    emcmake cmake -B build-wasm -DCMAKE_BUILD_TYPE=Release
    cmake --build build-wasm
    echo "Готово! Запускай build-wasm/app.html через локальный сервер (например: python3 -m http.server -d build-wasm)"
else
    # Нативная сборка под macOS (Debug + ASan/UBSan)
    cmake -B build -DCMAKE_BUILD_TYPE=Debug
    cmake --build build
    ./build/app
fi
