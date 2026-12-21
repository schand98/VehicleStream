# VehicleStream 요구사항 정의서

## 1. 프로젝트 개요

### 1.1 개발 목적

다수의 차량으로부터 주기적으로 전송되는 상태 정보를 실시간으로 수신, 처리 및 분배하는 Linux 기반 통신 미들웨어를 개발한다.

또한 다양한 통신 환경 및 장애 상황에서 시스템의 정상 동작 여부와 성능을 검증할 수 있는 자동 검증 시스템을 구축한다.

### 1.2 개발 환경

- OS : Ubuntu 26.04 LTS
- Language : C++17, Python
- Build System : CMake
- Version Control : Git
- Communication : UDP, TCP, DDS
- Testing Framework : GoogleTest

### 1.3 시스템 구성

- Vehicle Simulator
- Communication Middleware
- Real-Time Monitor
- Data Logger
- Health Monitor
- Test Automation System
