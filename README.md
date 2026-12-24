## Requirements

프로젝트의 기능 요구사항 및 설계 기준은 아래 문서에서 확인할 수 있습니다.

- [System Requirements](docs/requirements.md)

## Testing

### GoogleTest 설치

```bash
sudo apt update
sudo apt install libgtest-dev
```

### 프로젝트 빌드

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
```

### 전체 테스트 실행

```bash
ctest --test-dir build --output-on-failure
```

### Validator 단위 테스트 실행

```bash
./build/validator_test
```

### JSON 테스트 보고서 생성

```bash
cmake --build build --target validator_report
```

테스트 결과는 `results/gtest/validator/latest.json`에 저장된다.

### 현재 테스트 범위

| Test | Description |
|---|---|
| Golden Vector | 메시지 바이트 규격 검증 |
| Round-Trip | 직렬화 및 역직렬화 데이터 일치 검증 |
| AcceptsMaxVelocity | 차량 속도 최댓값 검증 |
| RejectsVelocityAboveMax | 차량 속도 상한 초과 검증 |

### Validator Boundary Tests

GoogleTest의 매개변수화 테스트(Parameterized Test)를
활용하여 차량 상태 메시지의 필드별 유효 범위를 검증한다.

정상 입력값, 최솟값, 최댓값 및 유효 범위를 벗어나는
입력값에 대한 테스트를 수행한다.

| Field | Test Cases | Result |
|---|---:|---|
| Vehicle ID | 4 | PASS |
| Session ID | 2 | PASS |
| Sequence Number | 2 | PASS |
| Position X | 4 | PASS |
| Position Y | 4 | PASS |
| Velocity | 3 | PASS |
| Acceleration | 4 | PASS |
| Heading | 3 | PASS |
| Total | 26 | PASS |

### Test Report

- Test Framework: GoogleTest
- Test Runner: CTest
- Report Format: JSON
- Report Path: results/gtest/validator/latest.json

## Development Progress

### Phase 1. System Design
- 프로젝트 요구사항 정의
- 전체 시스템 아키텍처 설계
- 차량 상태 메시지 규격 설계

### Phase 2. Communication Protocol
- VehicleStatus 구조체 설계
- 메모리 정렬 및 패딩 분석
- Network Byte Order 적용
- Serialization
- Deserialization
- Message Validation
- Error Code Management

### Phase 3. Build & Verification
- Golden Vector Test
- Round-Trip Test
- 프로토콜 모듈 분리
- CMake 빌드 시스템 구축
- CTest 적용
- GoogleTest 기반 단위 테스트 환경 구축
- Validator 경계값 테스트 구현
- JSON 기반 테스트 결과 저장 자동화
- Serializer 버퍼 경계값 및 메모리 변경 검증
- Deserializer 메시지 길이 및 오류 발생 시 데이터 무결성 검증
- CMake 함수화를 통한 테스트 등록 자동화 및 중복 설정 제거
- GitHub Actions 기반 CI 환경 구축 및 테스트 결과 자동 저장