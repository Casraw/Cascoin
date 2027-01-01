// Copyright (c) 2009-2010 Satoshi Nakamoto
// Copyright (c) 2009-2017 The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef BITCOIN_CONSENSUS_PARAMS_H
#define BITCOIN_CONSENSUS_PARAMS_H

#include <uint256.h>
#include <limits>
#include <map>
#include <string>

#include <script/script.h>  // Cascoin: Needed for CScript
#include <amount.h>         // Cascoin: Needed for CAmount

namespace Consensus {

enum DeploymentPos
{
    DEPLOYMENT_TESTDUMMY,
    DEPLOYMENT_CSV, // Deployment of BIP68, BIP112, and BIP113.
    DEPLOYMENT_SEGWIT, // Deployment of BIP141, BIP143, and BIP147.
    DEPLOYMENT_LABYRINTH,        // Cascoin: Labyrinth: Deployment
    DEPLOYMENT_LABYRINTH_1_1,    // Cascoin: Labyrinth: 1.1 Deployment
    DEPLOYMENT_MINOTAURX,   // Cascoin: MinotaurX+Labyrinth1.2: Deployment
    DEPLOYMENT_RIALTO,      // Cascoin: Rialto: Deployment
    DEPLOYMENT_CVM_EVM,     // Cascoin: CVM-EVM: Deployment of enhanced CVM with EVM compatibility and trust-aware features
    DEPLOYMENT_QUANTUM,     // Cascoin: Quantum: Deployment of FALCON-512 post-quantum cryptography (witness version 2)

    // NOTE: Also add new deployments to VersionBitsDeploymentInfo in versionbits.cpp
    MAX_VERSION_BITS_DEPLOYMENTS
};

/**
 * Struct for each individual consensus rule change using BIP9.
 */
struct BIP9Deployment {
    /** Bit position to select the particular bit in nVersion. */
    int bit;
    /** Start MedianTime for version bits miner confirmation. Can be a date in the past */
    int64_t nStartTime;
    /** Timeout/expiry MedianTime for the deployment attempt. */
    int64_t nTimeout;

    /** Constant for nTimeout very far in the future. */
    static constexpr int64_t NO_TIMEOUT = std::numeric_limits<int64_t>::max();

    /** Special value for nStartTime indicating that the deployment is always active.
     *  This is useful for testing, as it means tests don't need to deal with the activation
     *  process (which takes at least 3 BIP9 intervals). Only tests that specifically test the
     *  behaviour during activation cannot use this. */
    static constexpr int64_t ALWAYS_ACTIVE = -1;
};

/**
 * Parameters that influence chain consensus.
 */
struct Params {
    uint256 hashGenesisBlock;
    int nSubsidyHalvingInterval;
    /** Block height at which BIP16 becomes active */
    int BIP16Height;
    /** Block height and hash at which BIP34 becomes active */
    int BIP34Height;
    uint256 BIP34Hash;
    /** Block height at which BIP65 becomes active */
    int BIP65Height;
    /** Block height at which BIP66 becomes active */
    int BIP66Height;
    /**
     * Minimum blocks including miner confirmation of the total of 2016 blocks in a retargeting period,
     * (nPowTargetTimespan / nPowTargetSpacing) which is also used for BIP9 deployments.
     * Examples: 1916 for 95%, 1512 for testchains.
     */
    uint32_t nRuleChangeActivationThreshold;
    uint32_t nMinerConfirmationWindow;
    BIP9Deployment vDeployments[MAX_VERSION_BITS_DEPLOYMENTS];
    /** Proof of work parameters */
    uint256 powLimit;
    bool fPowAllowMinDifficultyBlocks;
    bool fPowNoRetargeting;
    int64_t nPowTargetSpacing;
    int64_t nPowTargetTimespan;
    int64_t DifficultyAdjustmentInterval() const { return nPowTargetTimespan / nPowTargetSpacing; }
    uint256 nMinimumChainWork;
    uint256 defaultAssumeValid;

    // Cascoin: General consensus params
    uint32_t powForkTime;               // Time of PoW hash method change
    int lastScryptBlock;                // Height of last scrypt block
    int slowStartBlocks;                // Scale post-fork block reward over this many blocks
    int totalMoneySupplyHeight;         // Height at which TMS is reached, do not issue rewards past this point
    uint256 powLimitSHA;                // Initial hash target at fork
    CAmount premineAmount;              // Premine amount
    CScript premineOutputScript;        // Premine output script

    // Cascoin: Labyrinth-related consensus params
    CAmount minMouseCost;                 // Minimum cost of a mouse, used when no more block rewards
    int mouseCostFactor;                  // Mouse cost is block_reward/mouseCostFactor
    std::string mouseCreationAddress;     // Unspendable address for mouse creation
    std::string labyrinthCommunityAddress;   // Community fund address
    int communityContribFactor;         // Optionally, donate bct_value/maxCommunityContribFactor to community fund
    int mouseGestationBlocks;             // The number of blocks for a new mouse to mature
    int mouseLifespanBlocks;              // The number of blocks a mouse lives for after maturation
    uint256 powLimitLabyrinth;               // Highest (easiest) mouse hash target
    uint32_t labyrinthNonceMarker;           // Nonce marker for labyrinthmined blocks
    int minLabyrinthCheckBlock;              // Don't bother checking below this height for Labyrinth blocks (not used for consensus/validation checks, just efficiency when looking for potential BCTs)
    int labyrinthTargetAdjustAggression;     // Snap speed for mouse hash target adjustment EMA
    int labyrinthBlockSpacingTarget;         // Target Labyrinth block frequency (1 out of this many blocks should be Labyrinth)
    int labyrinthBlockSpacingTargetTypical;  // Observed Labyrinth block frequency (1 out of this many blocks are observed to be Labyrinth)
    int labyrinthBlockSpacingTargetTypical_1_1; // Observed Labyrinth block frequency in Labyrinth 1.1 (1 out of this many blocks are observed to be Labyrinth)

    // Cascoin: Labyrinth 1.1-related consensus fields
    int minK;                           // Minimum chainwork scale for Labyrinth blocks (see Labyrinth whitepaper section 5)
    int maxK;                           // Maximum chainwork scale for Labyrinth blocks (see Labyrinth whitepaper section 5)
    double maxLabyrinthDiff;                 // Labyrinth difficulty at which max chainwork bonus is awarded
    int maxKPow;                        // Maximum chainwork scale for PoW blocks
    double powSplit1;                   // Below this Labyrinth difficulty threshold, PoW block chainwork bonus is halved
    double powSplit2;                   // Below this Labyrinth difficulty threshold, PoW block chainwork bonus is halved again
    int maxConsecutiveLabyrinthBlocks;       // Maximum labyrinth blocks that can occur consecutively before a PoW block is required
    int labyrinthDifficultyWindow;           // How many blocks the SMA averages over in labyrinth difficulty adjust

    // Cascoin: MinotaurX+Labyrinth1.2-related consensus fields
    int64_t lwmaAveragingWindow;        // Averaging window size for LWMA diff adjust
    std::vector<uint256> powTypeLimits; // Limits for each pow type (with future-proofing space; can't pick up NUM_BLOCK_TYPES here)

    // Cascoin: Rialto-related consensus fields
    std::string nickCreationAddress;    // Nick creation address
    CAmount nickCreationCost3Char;      // Minimum costs to register a nick
    CAmount nickCreationCost4Char;
    CAmount nickCreationCostStandard;
    CAmount nickCreationAntiDust;       // Portion of creation cost burnt in 2nd output
    //uint256 firstRialtoBlock;         // First block to consider for Rialto registrations (only required if launching without a UASF)

    // Cascoin: CVM (Cascoin Virtual Machine) related consensus fields
    int cvmActivationHeight;            // Block height at which CVM activates
    uint64_t cvmMaxGasPerBlock;         // Maximum gas allowed per block
    uint64_t cvmMaxGasPerTx;            // Maximum gas allowed per transaction
    uint64_t cvmMaxCodeSize;            // Maximum contract bytecode size

    // Cascoin: L2 (Layer 2 burn-and-mint) related consensus fields
    int l2ActivationHeight;             // Block height at which L2 L1-anchoring (L2COMMIT/L2FORCE) and burn-minting activate

    // Cascoin: CVM per-block subsidy maximum activation. The subsidy-max rule
    // (bugfix 2.1) is a newer, stricter consensus rule; enforcing it from the
    // original CVM activation height would retroactively invalidate historical
    // blocks that were valid when mined. Gate it behind this (later) height so
    // existing chain history stays valid and the cap only applies to new blocks.
    int cvmSubsidyMaxActivationHeight;  // Block height at which the CVM per-block subsidy maximum is enforced

    // Cascoin: CVM opcode-completion activation. Two native opcodes were
    // declared and gas-costed but not functional: OP_PUBKEY (no handler, which
    // aborted the program) and OP_CALL (the callee was never executed, so the
    // call always reported failure). Making them work changes the observable
    // outcome of any contract that uses them, so the new behaviour is gated
    // behind this height to keep already-validated history reproducible.
    // Below the height both opcodes keep their previous outcome, but as a clean
    // deterministic failure rather than an abort with no error.
    int cvmOpcodeV2ActivationHeight;    // Block height at which OP_PUBKEY and cross-contract OP_CALL become functional

    // Cascoin: HAT v2 validator-payment enforcement. The 70/30 coinbase split
    // between miner and validators is only advisory until this height, after
    // which a block with incorrect validator payments is rejected.
    int cvmValidatorPaymentActivationHeight;
    
    // Cascoin: Anti-Scam Reputation System (ASRS) related consensus fields
    int asrsActivationHeight;           // Block height at which ASRS activates
    int64_t asrsMinVotingPower;         // Minimum voting power required to vote
    int64_t asrsMaxScoreChange;         // Maximum reputation score change per vote
    
    // Cascoin: Post-Quantum Cryptography (PQC) related consensus fields
    // Requirements: 6.1, 6.2, 6.3, 6.6 (soft fork activation heights)
    int quantumActivationHeight;        // Block height at which quantum features activate (mainnet: 350000)
    size_t maxQuantumSignatureSize;     // Maximum FALCON-512 signature size (700 bytes)
    size_t maxQuantumPubKeySize;        // Maximum FALCON-512 public key size (897 bytes)
    uint64_t cvmQuantumVerifyGas;       // Gas cost for VERIFY_SIG_QUANTUM in CVM (3000)
};
} // namespace Consensus

#endif // BITCOIN_CONSENSUS_PARAMS_H
