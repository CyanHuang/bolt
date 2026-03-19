/*
* Copyright (c) ByteDance Ltd. and/or its affiliates.
* SPDX-License-Identifier: Apache-2.0
*
* Runtime-dispatched SVE min/max for Parquet page statistics (INT32/INT64).
* Implementation TU is only built on Linux AArch64 with SVE-capable toolchain.
*/
#pragma once

#include <cstdint>
#include <utility>

#if defined(__ARM_FEATURE_SVE) && defined(__aarch64__)
#include <arm_sve.h>
#endif

namespace bytedance::bolt::parquet::arrow::statistics_sve {

/// Minimum row count before taking the SVE path (scalar is fine for tiny pages).
constexpr int64_t kMinMaxSveMinValues = 32;

std::pair<int32_t, int32_t> MinMaxInt32Signed(const int32_t* values, int64_t length);
std::pair<int32_t, int32_t> MinMaxUInt32Packed(const int32_t* values, int64_t length);
std::pair<int64_t, int64_t> MinMaxInt64Signed(const int64_t* values, int64_t length);
std::pair<int64_t, int64_t> MinMaxUInt64Packed(const int64_t* values, int64_t length);

} // namespace bytedance::bolt::parquet::arrow::statistics_sve
