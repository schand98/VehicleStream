## Requirements

프로젝트의 기능 요구사항 및 설계 기준은 아래 문서에서 확인할 수 있습니다.

- [System Requirements](docs/requirements.md)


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

### Phase 6. System Verification
- [ ] Python 기반 자동 검증
- [ ] 성능 측정 및 분석
- [ ] 성능 최적화