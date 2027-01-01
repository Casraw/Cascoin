// Copyright (c) 2025 The Cascoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

/**
 * @file quantum_registry_stub.cpp
 * @brief Stub implementation of LookupQuantumPubKey for consensus-only builds
 *
 * This file provides a stub implementation of LookupQuantumPubKey for builds
 * that don't include the full quantum registry (like cascoin-tx and
 * libbitcoinconsensus). The full implementation is in quantum_registry.cpp.
 */

#include <quantum_registry_fwd.h>

/**
 * Stub implementation of LookupQuantumPubKey
 *
 * Always returns false: the FALCON pubkey registry lives in the node's datadir
 * and is not available to consensus-only builds.
 *
 * Because of this, builds that link this stub MUST NOT be used to render a
 * verdict on witness-v2 (quantum) inputs - a 0x52 reference spend the node
 * accepts would be reported invalid here. That divergence is now handled at the
 * API boundary rather than silently:
 *
 *  - libbitcoinconsensus rejects bitcoinconsensus_SCRIPT_FLAGS_VERIFY_QUANTUM
 *    with bitcoinconsensus_ERR_UNSUPPORTED_QUANTUM (see bitcoinconsensus.cpp).
 *  - Without that flag, VerifyWitnessProgram() treats witness v2 as
 *    anyone-can-spend, matching a pre-activation node, so this function is never
 *    reached on the consensus path of such a build.
 *
 * cascoin-tx also links this stub; it only builds and inspects transactions and
 * does not validate them.
 */
bool LookupQuantumPubKey(const uint256& hash, std::vector<unsigned char>& pubkey)
{
    (void)hash;
    (void)pubkey;
    return false;
}
