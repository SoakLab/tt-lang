# 윈도우용 TT-Lang

TT-Lang은 커널(카드의 코어에서 도는 작은 프로그램)을 파이썬으로 직접 쓰게 해 주는 Tenstorrent의 언어입니다. TT-Lang의 컴파일러가 이것을
C++로 바꾸고, ttnn이 카드에 올립니다.

이 가지(branch)는 **TT-Lang 1.1.9.dev111을 윈도우 11에서 [tt-wind](https://github.com/SoakLab/tt-wind) 드라이버로 돌게 옮긴 것**입니다.
개인이 만든 것이고 Tenstorrent가 만들거나 지원하지 않습니다. [English](README.md)

- [서로 맞는 버전](#서로-맞는-버전)
- [설치](#설치)
- [쓰는 법](#쓰는-법)
- [직접 빌드하기](#직접-빌드하기)
- [확인한 것](#확인한-것)
- [안 되는 것](#안-되는-것)
- [바꾼 것](#바꾼-것)
- [라이선스](#라이선스)

## 서로 맞는 버전

윈도우용 포트들이 서로 어떻게 이어지는지는 [무엇이 필요한가요](https://github.com/SoakLab/tt-wind/blob/p100-p150/docs/which.ko.md)에 있습니다.

| 부분 | 버전 | 필요한 것 |
|---|---|---|
| 카드 | Blackhole p150a, 펌웨어 19.18 | |
| [tt-wind](https://github.com/SoakLab/tt-wind) (드라이버. 리눅스의 tt-kmd 자리) | 100.4.8.0 | 윈도우 11 |
| [ttnn](https://github.com/SoakLab/tt-metal/tree/p150-windows/windows)과 커널 컴파일러 `ttnn-sfpi` | 0.81.0.dev20261017+windows2, 7.88.0+windows1 | tt-wind |
| **TT-Lang** | **1.1.9.dev111+windows1** | **ttnn == 0.81.0.dev20261017** |
| 파이썬 | 3.13, 64비트 | |

`+windows1`은 윈도우로 옮긴 판이라는 표시입니다. `ttnn == 0.81.0.dev20261017` 같은 요구는 이것도 받아들이고
([PEP 440](https://peps.python.org/pep-0440/#version-matching)), 짝이 맞는지는 `pip`이 확인합니다.

원본은 이 버전의 TT-Lang을 tt-metal 0.79로 빌드합니다. 여기서는 윈도우에서 도는 판인 0.81을 씁니다. 그 사이에 tt-metal에서 이름 몇 개가
없어져서, TT-Lang이 만드는 커널에는 `experimental_compute_api_compat.h`가 그 이름들을 이어 줍니다. C++로 직접 쓴 커널은 0.81의 이름을
써야 합니다.

## 설치

1. [tt-wind](https://github.com/SoakLab/tt-wind)의 설치 프로그램으로 드라이버를 깝니다. `ttwind-info status`에 카드가 보여야 합니다.
2. `ttnn`과 `ttnn-sfpi`의 설치 파일(wheel)은 [tt-metal 이식판의 배포 페이지](https://github.com/SoakLab/tt-metal/releases)에서, `tt-lang`의
   설치 파일은 [이 저장소의 배포 페이지](../../../releases)에서 받거나 [직접 만듭니다](#직접-빌드하기).
3. 설치 파일을 둔 폴더에서:

   ```bat
   py -3.13 -m venv venv
   venv\Scripts\activate
   pip install --find-links . "ttnn==0.81.0.dev20261017+windows2" "tt-lang==1.1.9.dev111+windows1"
   pip check
   ```

   PyTorch, NumPy, pydantic, greenlet 등은 `requirements-runtime.txt`에 적힌 대로 `pip`이 PyPI에서 받습니다.
4. `tt-lang-setup-tutorials`를 실행하면 `tutorials` 폴더에 예제가 복사됩니다.

원본 안내문에 나오는 `tt-lang-setup`과 `tt-lang-setup-sfpi`는 건너뜁니다. 커널 컴파일러를 내려받는 명령인데 원본에는 윈도우용이
없습니다. 윈도우용은 `ttnn-sfpi`에 들어 있습니다.

버전을 적지 않고 `pip install tt-lang`을 하지 마세요. PyPI에는 리눅스용 원본만 있습니다.

## 쓰는 법

카드에서:

```bat
python tutorials\elementwise\step_4_multinode_grid_full.py
```

카드 없이 시뮬레이터에서. CPU로 돌고, 컴파일은 하지 않습니다:

```bat
tt-lang-sim tutorials\elementwise\step_4_multinode_grid_full.py
```

프로그램을 처음 돌릴 때는 커널을 컴파일하느라 커널마다 몇 초씩 걸립니다. 컴파일한 것은 저장해 두었다가 다음에 다시 씁니다.

원본의 [설명서](https://docs.tenstorrent.com/tt-lang/)는 [안 되는 것](#안-되는-것)을 빼고 윈도우에서도 맞습니다. 명령에 `export 이름=값`이
나오면 `set 이름=값`으로 바꿔 쓰면 됩니다.

직접 만든 파일에 한글이 있으면 `PYTHONUTF8=1`을 정해 두세요. 윈도우의 파이썬은 따로 정하지 않으면 파일을 시스템 언어의 방식으로 읽습니다.

## 직접 빌드하기

C++ 작업이 들어 있는 Visual Studio 2022 Build Tools(그 안의 CMake와 Ninja를 씁니다), 파이썬 3.13, Git, 디스크 약 40GB, 메모리 32GB가
필요합니다. LLVM은 한 시간 넘게, TT-Lang은 몇 분 걸립니다.

먼저 [ttnn 안내문](https://github.com/SoakLab/tt-metal/blob/p150-windows/windows/README.ko.md)대로 ttnn을 빌드합니다. TT-Lang은 그 빌드 폴더를
읽습니다. 그다음은 아래와 같습니다. 윈도우는 260자가 넘는 경로를 거절하므로 폴더 이름을 짧게 씁니다.

```bat
git clone -b windows https://github.com/SoakLab/tt-lang.git C:\tl\src
git clone --filter=blob:none https://github.com/llvm/llvm-project.git C:\tl\llvm
git -C C:\tl\llvm checkout d6b0c1b9a79d5fdd3d6f94ae36adb266930bd68e

py -3.13 -m venv C:\tl\venv
C:\tl\venv\Scripts\python -m pip install -r C:\tl\src\requirements-test.txt setuptools
cd C:\tl\src
windows\build_llvm.cmd C:\tl\llvm C:\tl\l C:\tl\venv 6
windows\build.cmd C:\tl\l\i <tt-metal 폴더> C:\tl\b C:\tl\venv 6
C:\tl\venv\Scripts\python windows\make_wheel.py C:\tl\b C:\tl\llvm C:\tl\wheels
```

숫자 6은 한 번에 컴파일하는 파일 수입니다. 하나에 빈 메모리 2GB씩 잡으세요.

## 확인한 것

p150a 한 장(펌웨어 19.18, 코어 120개 가운데 ttnn이 110개를 씀, tt-wind 100.4.8.0, 윈도우 11)이 있는 PC 한 대에서:

| 무엇 | 결과 |
|---|---|
| `test/python` 가운데 값이나 찍힌 글자를 견주는 프로그램, 카드에서 | 27개 중 27개 |
| `test/python`의 나머지 프로그램: 카드 없이, p150a를 적은 설명 파일로 커널까지 컴파일 | 128개 중 127개. 남은 1개는 원본이 지원하지 않는다고 표시한 것 |
| 설치 파일에 든 따라 하기 예제 13개, 카드에서 | 10개. 나머지 3개는 카드가 여러 장 필요함 |
| 컴파일러 시험(`test/ttlang`, lit) | 592개 중 591개. `dfb_cumulative_compile_time.py`는 10초 안에 끝나야 하는데, 이 PC에서는 14초 걸림(150, 300, 600단계에 0.5초, 2.4초, 13.7초) |
| 바인딩 시험 | 12개 중 12개 |
| 시뮬레이터 시험(`test/sim`) | 1,177개 통과, 76개 건너뜀, 2개는 원본이 예상한 실패 |
| 설치 꾸러미 시험 | 92개 통과, 12개 건너뜀 |

확인하지 않은 것: p100, p300, 카드 여러 장.

## 안 되는 것

- `tt-lang-setup`과 `tt-lang-setup-sfpi`. [설치](#설치)를 보세요.
- **Tracy**(`TTLANG_AUTO_PROFILE`과 원본의 성능 보고서). 윈도우용 ttnn이 이것 없이 빌드됐습니다.
- 원본의 카드 흉내 프로그램 **tt-emule**과 Docker 이미지. 리눅스 전용입니다. 시뮬레이터 `tt-lang-sim`은 됩니다.
- `tt-triage`: 해 보지 않았습니다.

## 바꾼 것

원본은 리눅스와 macOS에서 Clang으로 빌드합니다. Microsoft 컴파일러로 빌드되고 윈도우에서 돌도록 바꿨고, 컴파일러가 만들어 내는 것은
원본과 같습니다.

| 부분 | 바꾼 것 |
|---|---|
| CMake 파일 | Microsoft 컴파일러용 옵션, 윈도우식 라이브러리 이름, 이미 빌드한 ttnn을 그대로 쓰기 |
| C++ | 언어 규칙이 계산 순서를 정하지 않은 곳, Clang이 표준보다 너그럽게 받아 주던 곳 |
| MLIR의 자료형 번호 | 이름으로 구별. `_ttlang`과 `TTLangPythonCAPI.dll`이 각각 MLIR 코드를 갖고 있기 때문 |
| tt-metal에서 없어진 이름 | `experimental_compute_api_compat.h`, 헤더 세 개의 새 자리 |
| 파이썬 | 임시 파일은 시스템의 임시 폴더에, 글 파일은 UTF-8로 읽기, 역슬래시 경로 |
| 시뮬레이터 | 컴파일러와 함께 깔렸을 때도 자기 파일을 찾기 |
| `setup.py` | 윈도우용 ttnn을 요구하고, 링크할 때만 쓰는 파일은 뺌 |

새로 넣은 것은 이 폴더와 `env/activate.cmd.in`입니다. `git diff 424f099 -- .`로 모두 볼 수 있습니다.

## 묻거나 알리기

이 저장소의 [이슈](https://github.com/SoakLab/tt-lang/issues)에 한국어나 영어로 남겨 주세요. Tenstorrent는 이 윈도우판을 지원하지 않습니다. 실행한 명령, 오류 글 전체,
윈도우와 드라이버와 꾸러미의 버전을 함께 적어 주시면 도움이 됩니다.

## 라이선스

TT-Lang은 Apache License 2.0이고, 바꾼 부분도 같습니다. 설치 파일에는 LLVM과 MLIR(Apache License 2.0 with LLVM exceptions),
nanobind(BSD 3-Clause), robin-map(MIT)의 코드가 들어 있고, 라이선스 글도 함께 들어 있습니다.
