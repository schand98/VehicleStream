#pragma once

#include <cstddef>

#include "protocol/VehicleStatus.h"
#include "protocol/ValidationResult.h"

// 메시지 길이 검사
bool validateMessageLength(std::size_t length);

// 차량 상태 유효성 검사
ValidationResult validateVehicleStatus(
    const VehicleStatus& status);

// 오류 코드 문자열 변환
const char* validationResultName(
    ValidationResult result);