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

### UDP 송수신 프로그램 실행

Linux Loopback 환경에서 UDP를 이용하여 34바이트 차량 상태 메시지를 송수신한다.

- IP Address: 127.0.0.1
- Port: 50000
- Transport Protocol: UDP
- Message Size: 34 bytes

수신 프로그램을 먼저 실행한 후 별도의 터미널에서 송신 프로그램을 실행한다.

#### Terminal 1. Receiver

```bash
./build/udp_receiver
```

#### Terminal 2. Sender

```bash
./build/udp_sender
```

송신 프로그램은 차량 상태 데이터의 유효성을 검사하고 직렬화한 후 전송한다.
수신 프로그램은 메시지 길이를 검사하고 역직렬화 및 필드별 유효성 검증을 수행한다.

### UDP 통합 테스트 실행

```bash
./build/udp_integration_test
```

GoogleTest Fixture를 이용하여 송수신 소켓을 생성하고,
실제 UDP 송수신 이후 차량 상태 데이터의 9개 필드가
원본과 동일하게 유지되는지 자동으로 검증한다.

### Validator 단위 테스트 실행

```bash
./build/validator_test
```

### JSON 테스트 보고서 생성

```bash
cmake --build build --target validator_report
cmake --build build --target serializer_report
cmake --build build --target deserializer_report
cmake --build build --target udp_integration_report
```

| Module | Report Path |
|---|---|
| Validator | results/gtest/validator/latest.json |
| Serializer | results/gtest/serializer/latest.json |
| Deserializer | results/gtest/deserializer/latest.json |
| UDP Integration | results/gtest/udp_integration/latest.json |

### 현재 테스트 범위

| Test | Count | Description | Result |
|---|---:|---|---|
| Serialization | 1 | Golden Vector 및 Round-Trip 검증 | PASS |
| Validator | 26 | 차량 상태 필드별 유효 범위 및 경계값 검증 | PASS |
| Serializer | 3 | 직렬화 버퍼 경계값 및 메모리 변경 검증 | PASS |
| Deserializer | 4 | 메시지 길이 및 오류 발생 시 데이터 무결성 검증 | PASS |
| UDP Integration | 1 | UDP 송수신 데이터 일치 여부 검증 | PASS |
| **Total** | **35** | | **PASS** |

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
- Report Format: JSON, JUnit XML, CTest Log
- CI Platform: GitHub Actions
- CI Artifact: test-results
- Artifact Retention: 14 days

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
- GitHub Actions 기반 CI 환경 구축

### Phase 4-1. UDP Communication & Integration Testing

- Linux UDP 송수신 소켓 구현
- Loopback 기반 UDP 통신 환경 구축
- MSG_TRUNC를 이용한 데이터그램 길이 검증
- 송수신 오류 처리 및 소켓 자원 관리
- 차량 상태 데이터 직렬화 및 역직렬화 모듈 연동
- 송수신 데이터 유효성 검증
- 공통 데이터 비교 함수 분리
- GoogleTest Fixture 기반 UDP 통합 테스트 구현
- 동적 포트 할당 및 수신 타임아웃 설정
- UDP 송수신 데이터 일치 여부 자동 검증
- CMake 및 CTest 통합 테스트 등록
- UDP 통합 테스트 JSON 보고서 생성
- GitHub Actions 기반 자동 검증 환경 확장