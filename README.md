# Lunar-IME-Patcher

Lunar-IME-Patcher lets Lunar Client 1.8.9 on Linux receive text committed by the system input method through LWJGL 2, including Chinese, Japanese, and Korean (CJK).
It uses Fcitx5's XIM frontend on X11 or XWayland. The launcher script applies the patch to the processes it starts and leaves the Lunar installation and Fcitx5 settings intact.

It works on Lunar 1.8.9 and Badlion 1.8.9.

### Requirements

- An X11 or XWayland session on x86-64 Linux
- Fcitx5 with its XIM frontend enabled
- Bash, a C compiler, and X11 development headers

### Usage

Close any running Lunar Client and game windows, then run this command from the repository root:

```bash
./launch-lunar.sh
```

The script builds the patch on first use. Run `./build.sh` to rebuild it manually. If your Lunar launcher is installed somewhere other than `/usr/bin/lunarclient`, set `LUNAR_LAUNCHER` to its executable path.

## 한국어

Lunar-IME-Patcher는 Linux의 Lunar Client 1.8.9에서 시스템 입력기로 확정한 문자열을 LWJGL 2를 통해 게임에 전달합니다. 중국어, 일본어, 한국어(CJK)에도 같은 입력 경로를 사용합니다.
X11과 XWayland에서 Fcitx5의 XIM 프런트엔드를 사용합니다. 실행 스크립트가 시작한 프로세스에 패치가 적용되며, Lunar 설치 파일과 Fcitx5 설정은 그대로 유지됩니다.

LunarClient 1.8.9와 Badlion 1.8.9에서 작동합니다.

### 요구 사항

- Linux x86-64의 X11 또는 XWayland 세션
- XIM 프런트엔드가 활성화된 Fcitx5
- Bash, C 컴파일러, X11 개발 헤더

### 실행

실행 중인 Lunar Client와 게임을 모두 종료한 뒤 저장소 루트에서 실행합니다.

```bash
./launch-lunar.sh
```

패치가 없으면 처음 실행할 때 빌드합니다. 수동으로 다시 빌드하려면 `./build.sh`를 실행합니다. Lunar 런처 경로가 기본값인 `/usr/bin/lunarclient`와 다르면 환경 변수 `LUNAR_LAUNCHER`에 실행 파일 경로를 지정합니다.
