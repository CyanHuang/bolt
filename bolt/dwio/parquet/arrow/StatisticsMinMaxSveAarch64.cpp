/*
* Copyright (c) ByteDance Ltd. and/or its affiliates.
* SPDX-License-Identifier: Apache-2.0
*
* Compiled with -march=armv8.2-a+sve on Linux AArch64 only.
* Do not call these entry points unless SveRuntimeAvailable() is true.
*/

#include "bolt/dwio/parquet/arrow/StatisticsMinMaxSve.h"

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <limits>
#include <utility>

#include <arm_sve.h>
#include <sys/auxv.h>

#ifndef HWCAP2_SVE
#define HWCAP2_SVE (1ULL << 22)
#endif

namespace bytedance::bolt::parquet::arrow::statistics_sve {

bool SveRuntimeAvailable() {
 unsigned long caps = getauxval(AT_HWCAP2);
 return (caps & HWCAP2_SVE) != 0;
}

std::pair<int32_t, int32_t> MinMaxInt32Signed(
   const int32_t* values,
   int64_t length) {
 int32_t gmin = std::numeric_limits<int32_t>::max();
 int32_t gmax = std::numeric_limits<int32_t>::min();
 const int32_t* p = values;
 int64_t n = length;

 const uint64_t w = svcntw();
 while (n >= static_cast<int64_t>(w)) {
   const svbool_t pg = svptrue_b32();
   const svint32_t v = svld1_s32(pg, p);
   gmin = std::min(gmin, svminv_s32(pg, v));
   gmax = std::max(gmax, svmaxv_s32(pg, v));
   p += static_cast<ptrdiff_t>(w);
   n -= static_cast<int64_t>(w);
 }
 if (n > 0) {
   const svbool_t pg =
       svwhilelt_b32(0U, static_cast<uint32_t>(n));
   const svint32_t v = svld1_s32(pg, p);
   gmin = std::min(gmin, svminv_s32(pg, v));
   gmax = std::max(gmax, svmaxv_s32(pg, v));
 }
 return {gmin, gmax};
}

std::pair<int32_t, int32_t> MinMaxUInt32Packed(
   const int32_t* values,
   int64_t length) {
 uint32_t gmin = std::numeric_limits<uint32_t>::max();
 uint32_t gmax = std::numeric_limits<uint32_t>::lowest();
 const uint32_t* p = reinterpret_cast<const uint32_t*>(values);
 int64_t n = length;

 const uint64_t w = svcntw();
 while (n >= static_cast<int64_t>(w)) {
   const svbool_t pg = svptrue_b32();
   const svuint32_t v = svld1_u32(pg, p);
   gmin = std::min(gmin, svminv_u32(pg, v));
   gmax = std::max(gmax, svmaxv_u32(pg, v));
   p += static_cast<ptrdiff_t>(w);
   n -= static_cast<int64_t>(w);
 }
 if (n > 0) {
   const svbool_t pg =
       svwhilelt_b32(0U, static_cast<uint32_t>(n));
   const svuint32_t v = svld1_u32(pg, p);
   gmin = std::min(gmin, svminv_u32(pg, v));
   gmax = std::max(gmax, svmaxv_u32(pg, v));
 }
 int32_t out_min;
 int32_t out_max;
 std::memcpy(&out_min, &gmin, sizeof(int32_t));
 std::memcpy(&out_max, &gmax, sizeof(int32_t));
 return {out_min, out_max};
}

std::pair<int64_t, int64_t> MinMaxInt64Signed(
   const int64_t* values,
   int64_t length) {
 int64_t gmin = std::numeric_limits<int64_t>::max();
 int64_t gmax = std::numeric_limits<int64_t>::min();
 const int64_t* p = values;
 int64_t n = length;

 const uint64_t d = svcntd();
 while (n >= static_cast<int64_t>(d)) {
   const svbool_t pg = svptrue_b64();
   const svint64_t v = svld1_s64(pg, p);
   gmin = std::min(gmin, svminv_s64(pg, v));
   gmax = std::max(gmax, svmaxv_s64(pg, v));
   p += static_cast<ptrdiff_t>(d);
   n -= static_cast<int64_t>(d);
 }
 if (n > 0) {
   const svbool_t pg =
       svwhilelt_b64(0U, static_cast<uint32_t>(n));
   const svint64_t v = svld1_s64(pg, p);
   gmin = std::min(gmin, svminv_s64(pg, v));
   gmax = std::max(gmax, svmaxv_s64(pg, v));
 }
 return {gmin, gmax};
}

std::pair<int64_t, int64_t> MinMaxUInt64Packed(
   const int64_t* values,
   int64_t length) {
 uint64_t gmin = std::numeric_limits<uint64_t>::max();
 uint64_t gmax = std::numeric_limits<uint64_t>::lowest();
 const uint64_t* p = reinterpret_cast<const uint64_t*>(values);
 int64_t n = length;

 const uint64_t d = svcntd();
 while (n >= static_cast<int64_t>(d)) {
   const svbool_t pg = svptrue_b64();
   const svuint64_t v = svld1_u64(pg, p);
   gmin = std::min(gmin, svminv_u64(pg, v));
   gmax = std::max(gmax, svmaxv_u64(pg, v));
   p += static_cast<ptrdiff_t>(d);
   n -= static_cast<int64_t>(d);
 }
 if (n > 0) {
   const svbool_t pg =
       svwhilelt_b64(0U, static_cast<uint32_t>(n));
   const svuint64_t v = svld1_u64(pg, p);
   gmin = std::min(gmin, svminv_u64(pg, v));
   gmax = std::max(gmax, svmaxv_u64(pg, v));
 }
 int64_t out_min;
 int64_t out_max;
 std::memcpy(&out_min, &gmin, sizeof(int64_t));
 std::memcpy(&out_max, &gmax, sizeof(int64_t));
 return {out_min, out_max};
}

} // namespace bytedance::bolt::parquet::arrow::statistics_sve
