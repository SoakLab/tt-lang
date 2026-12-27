// SPDX-FileCopyrightText: (c) 2025 Tenstorrent AI ULC
//
// SPDX-License-Identifier: Apache-2.0

// Windows only. This extension links the dialect libraries statically, as the
// CAPI library does, because a DLL cannot export their type ids. The two copies
// agree on the ids by asking the CAPI library for them.

#include "ttlang-c/Dialects.h"

#include "mlir/CAPI/Support.h"
#include "mlir/Support/TypeID.h"

using namespace mlir;

TypeID detail::FallbackTypeIDResolver::registerImplicitTypeID(StringRef name) {
  return unwrap(ttlangImplicitTypeIDGet(wrap(name)));
}

// Defined next to registerImplicitTypeID in MLIRSupport, whose object file must
// not be linked in addition to this one.
MLIR_DEFINE_EXPLICIT_SELF_OWNING_TYPE_ID(void)
