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
- [x] 프로젝트 요구사항 정의
- [x] 전체 시스템 아키텍처 설계
- [x] 차량 상태 메시지 규격 설계

### Phase 2. Communication Protocol
- [x] VehicleStatus 구조체 설계
- [x] 메모리 정렬 및 패딩 분석
- [x] Network Byte Order 적용
- [x] Serialization
- [x] Deserialization
- [x] Message Validation
- [x] Error Code Management

### Phase 3. Build & Verification
- [x] Golden Vector Test
- [x] Round-Trip Test
- [x] 프로토콜 모듈 분리
- [x] CMake 빌드 시스템 구축
- [x] CTest 적용
- [x] GoogleTest 연동
- [x] JSON 테스트 보고서 자동 생성
- [x] Validator 경계값 테스트
- [ ] Serializer 단위 테스트
- [ ] Deserializer 단위 테스트
- [ ] GoogleTest 기반 단위 테스트
- [ ] GitHub Actions 기반 CI 구축

### Phase 4. Network Communication
- [ ] UDP 기반 차량 상태 송수신
- [ ] TCP 기반 차량 등록 및 해제
- [ ] Session Management
- [ ] Sequence Number Management

### Phase 5. Middleware
- [ ] 다중 차량 상태 관리
- [ ] 멀티스레드 및 동시성 제어
- [ ] Fast DDS 연동

### Phase 6. Automatic Verification

- [ ] JSON 기반 테스트 데이터 관리
- [ ] Python 기반 자동 검증 시스템
- [ ] 통신 시나리오 자동 실행
- [ ] 검증 결과 수집 및 분석

### Phase 7. AI Agent

- [ ] LLM 연동
- [ ] 요구사항 자동 분석
- [ ] 테스트 케이스 자동 생성
- [ ] Tool Calling 기반 테스트 실행
- [ ] 오류 원인 분석
- [ ] 추가 테스트 자율 생성
- [ ] 검증 보고서 자동 생성

### Phase 8. Performance Evaluation

- [ ] 통신 지연시간 측정
- [ ] 다중 차량 처리 성능 평가
- [ ] CPU 및 메모리 사용량 분석
- [ ] 코드 커버리지 분석
- [ ] Mutation Testing
- [ ] AI 기반 테스트 결함 검출 성능 비교