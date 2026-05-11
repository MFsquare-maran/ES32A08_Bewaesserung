// =============================================================================
// TbRpc.h
// Stellt das Array aller RPC-Callbacks bereit, das vom task_tb_rpc beim
// (Re-)Connect abonniert wird.
// =============================================================================
#pragma once

#include <array>
#include "TbClient.h"

constexpr size_t RPC_CALLBACK_COUNT = 10;

extern const std::array<RPC_Callback, RPC_CALLBACK_COUNT> rpc_callbacks;