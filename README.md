# BowlingGame

Cpp_Engine 기반의 3D 볼링 게임.

## 빌드 및 실행

```bash
cmake -S . -B build
cmake --build build
./build/bin/BowlingGame
```

## 조작법

| 키 | 동작 |
|---|---|
| Space | 공 발사 |
| R | 공 위치 리셋 |

## 현재 구현 상태

- 레인 + 양쪽 가이드 벽
- 볼링공 물리 (중력, 구르기, 마찰)
- 핀 10개 삼각형 배치
- 공-핀 충돌 물리 (상대속도 기반 impulse)

## 개발 환경

- C++17
- OpenGL (macOS)
- CMake 3.20+
