// SPDX-FileCopyrightText: (c) 2026 Tenstorrent AI ULC
//
// SPDX-License-Identifier: Apache-2.0

#ifndef TTLANG_TARGET_TTKERNEL_LLKS_EXPERIMENTAL_COMPUTE_API_COMPAT_H
#define TTLANG_TARGET_TTKERNEL_LLKS_EXPERIMENTAL_COMPUTE_API_COMPAT_H

#include "api/compute/bcast.h"
#include "api/compute/eltwise_binary.h"
#include "api/compute/pack.h"
#include "api/compute/tile_move_copy.h"
#include "api/compute/transpose.h"

// Compute API names that tt-metal removed on 2026-10-15 (tt-metal#57797) and
// that the TTKernel dialect still emits. The bodies are those that tt-metal
// had, without the branches for Quasar.
namespace ckernel {

template <BroadcastType bcast_type>
ALWI void unary_bcast_init(uint32_t icb, uint32_t ocb) {
  state_configure<Operand::SRCA, Operand::PACK>(icb, ocb, __builtin_LINE());
  compute_kernel_hw_startup(icb, ocb);
  unary_bcast_init<bcast_type>(icb);
}

template <bool is_fp32_dest_acc_en = DST_ACCUM_MODE>
ALWI void binary_op_init_common(uint32_t icb0, uint32_t icb1, uint32_t ocb) {
  state_configure(icb0, icb1, ocb, __builtin_LINE());
  UNPACK((llk_unpack_hw_configure<is_fp32_dest_acc_en>(icb0, icb1)));
  UNPACK((llk_unpack_AB_init<BroadcastType::NONE>(icb0, icb1)));
  MATH((llk_math_pack_sync_init<is_fp32_dest_acc_en>()));
  MATH((llk_math_hw_configure<is_fp32_dest_acc_en>(icb0, icb1)));
  PACK((llk_pack_hw_configure<is_fp32_dest_acc_en>(ocb)));
  PACK((llk_pack_init(ocb)));
  PACK((llk_pack_dest_init<is_fp32_dest_acc_en, PackMode::Default>(ocb)));
}

ALWI void add_tiles_init(uint32_t icb0, uint32_t icb1,
                         bool acc_to_dest = false) {
  add_init(icb0, icb1, acc_to_dest);
}

ALWI void sub_tiles_init(uint32_t icb0, uint32_t icb1,
                         bool acc_to_dest = false) {
  sub_init(icb0, icb1, acc_to_dest);
}

// Unlike add and sub, mul accumulated to DST unless told otherwise.
ALWI void mul_tiles_init(uint32_t icb0, uint32_t icb1,
                         uint32_t acc_to_dest = true) {
  mul_init(icb0, icb1, acc_to_dest);
}

template <EltwiseBinaryType type = EltwiseBinaryType::ELWADD,
          EltwiseBinaryReuseDestType reuse = EltwiseBinaryReuseDestType::NONE>
ALWI void binary_dest_reuse_tiles_init(uint32_t icb) {
  detail::binary_reuse_dest_init<type, reuse>(icb, __builtin_LINE());
}

template <EltwiseBinaryType type = EltwiseBinaryType::ELWADD,
          EltwiseBinaryReuseDestType reuse = EltwiseBinaryReuseDestType::NONE,
          bool is_fp32_dest_acc_en = DST_ACCUM_MODE>
ALWI void binary_dest_reuse_tiles(uint32_t icb, uint32_t itile, uint32_t idst) {
  detail::binary_reuse_dest_tiles<type, reuse, is_fp32_dest_acc_en>(icb, itile,
                                                                    idst);
}

template <bool is_fp32_dest_acc_en = DST_ACCUM_MODE>
ALWI void pack_tile_block(uint32_t ifrom_dst, uint32_t icb, uint32_t ntiles) {
  pack_block<is_fp32_dest_acc_en>(ifrom_dst, icb, ntiles);
}

ALWI void copy_block_matmul_partials(uint32_t icb, uint32_t start_itile,
                                     uint32_t start_idst, uint32_t ntiles) {
  copy_block(icb, start_itile, start_idst, ntiles);
}

template <bool is_fp32_dest_acc_en = DST_ACCUM_MODE>
ALWI void transpose_wh_init(uint32_t icb, uint32_t ocb) {
  state_configure<Operand::SRCA, Operand::PACK>(icb, ocb, __builtin_LINE());
  UNPACK((llk_unpack_hw_configure<is_fp32_dest_acc_en>(icb)));
  transpose_init(icb);
  MATH((llk_math_pack_sync_init<is_fp32_dest_acc_en>()));
  MATH((llk_math_hw_configure<is_fp32_dest_acc_en>(icb, icb)));
  PACK((llk_pack_hw_configure<is_fp32_dest_acc_en>(ocb)));
  PACK((llk_pack_init(ocb)));
  PACK((llk_pack_dest_init<is_fp32_dest_acc_en, PackMode::Default>(ocb)));
}

ALWI void transpose_wh_tile(uint32_t icb, uint32_t itile, uint32_t idst) {
  transpose_tile(icb, itile, idst);
}

} // namespace ckernel

#endif // TTLANG_TARGET_TTKERNEL_LLKS_EXPERIMENTAL_COMPUTE_API_COMPAT_H
