// Copyright (c) 2025 The Cascoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef CASCOIN_CVM_BLOCK_VALIDATOR_H
#define CASCOIN_CVM_BLOCK_VALIDATOR_H

#include <primitives/block.h>
#include <primitives/transaction.h>
#include <coins.h>
#include <amount.h>
#include <uint256.h>
#include <cvm/softfork.h>
#include <cvm/enhanced_vm.h>
#include <cvm/fee_calculator.h>
#include <cvm/gas_subsidy.h>
#include <cvm/receipt.h>
#include <cvm/contract.h>
#include <map>
#include <set>

class CValidationState;
class CBlockIndex;

namespace Consensus {
    struct Params;
}

namespace CVM {

// Forward declarations
class CVMDatabase;
class EnhancedVM;
class TrustContext;

/**
 * Block validation result for CVM/EVM transactions
 */
struct BlockValidationResult {
    bool success;
    uint64_t totalGasUsed;
    CAmount totalFees;
    uint64_t contractsExecuted;
    uint64_t contractsDeployed;
    std::string error;
    
    BlockValidationResult()
        : success(true), totalGasUsed(0), totalFees(0),
          contractsExecuted(0), contractsDeployed(0) {}
};

/**
 * CVM/EVM Block Validator
 * 
 * Validates and executes CVM/EVM transactions during block connection.
 * 
 * Features:
 * - Contract execution during block validation
 * - Gas limit enforcement (10M gas per block)
 * - Reputation-based gas cost verification
 * - Atomic rollback for failed executions
 * - UTXO set updates based on execution results
 * - Contract state storage in database
 * 
 * ===== Consensus semantics of contract execution =====
 *
 * These rules are consensus-enforcing: violating them makes the block INVALID.
 *   - a contract transaction with a missing or zero gas limit,
 *   - exceeding the per-transaction or per-block gas limit,
 *   - exceeding the per-block gas subsidy maximum,
 *   - failure to persist contract state.
 *
 * Reputation-based fees are explicitly NOT in that list. VerifyReputationGasCosts
 * derives its expectation from node-local, mutable state (reputation scores, the
 * local network-load estimate, locally tracked subsidies and price guarantees),
 * so it cannot define block validity: two honest nodes would disagree about the
 * same block and, since CVM state is not committed anywhere in the block,
 * nothing would detect it. It is relay policy, enforced in AcceptToMemoryPool.
 *
 * The OUTCOME of running a contract is deliberately NOT consensus-enforcing. A
 * revert, an out-of-gas abort or an invalid opcode consumes the transaction's
 * gas and leaves no contract state, but the block stays valid. This mirrors
 * Ethereum's treatment of a failed CREATE/CALL and is what keeps the CVM a soft
 * fork: a node that does not understand a contract still agrees on the chain.
 *
 * The one case that is NOT tolerated is a host fault: an exception escaping the
 * VM indicates a node-local or infrastructure problem (database error,
 * allocation failure, internal invariant violation) rather than a deterministic
 * result every node would reproduce. Accepting the block in that situation would
 * let the node follow the chain while holding CVM state that differs from the
 * network. Such faults therefore fail validation instead.
 * 
 * Requirements: 1.1, 10.1, 10.2
 */
class BlockValidator {
public:
    BlockValidator();
    ~BlockValidator();
    
    /**
     * Initialize block validator
     * 
     * @param db CVM database
     */
    void Initialize(CVMDatabase* db);
    
    // ===== Block Validation =====
    
    /**
     * Validate and execute CVM/EVM transactions in block
     * 
     * This is called from ConnectBlock() after standard transaction validation.
     * 
     * Process:
     * 1. Identify CVM/EVM transactions
     * 2. Execute contracts in order
     * 3. Enforce gas limits (10M per block)
     * 4. Verify reputation-based gas costs
     * 5. Update UTXO set based on results
     * 6. Store contract state changes
     * 7. Rollback on failure
     * 
     * @param block Block to validate
     * @param state Validation state
     * @param pindex Block index
     * @param view Coins view for UTXO access
     * @param chainparams Chain parameters
     * @param fJustCheck If true, don't modify state (for testing)
     * @return Validation result
     */
    BlockValidationResult ValidateBlock(
        const CBlock& block,
        CValidationState& state,
        CBlockIndex* pindex,
        CCoinsViewCache& view,
        const Consensus::Params& chainparams,
        bool fJustCheck = false
    );
    
    /**
     * Execute single CVM/EVM transaction
     * 
     * @param tx Transaction to execute
     * @param txIndex Transaction index in block
     * @param blockHeight Block height
     * @param view Coins view
     * @param blockHash Hash of the block being connected. Threaded down to the
     *                  Enhanced VM so contract execution sees the real
     *                  BLOCKHASH/block context (bugfix 2.60).
     * @param gasUsed Output: gas used by transaction
     * @param error Output: error message if execution fails
     * @return true if execution succeeded
     */
    bool ExecuteTransaction(
        const CTransaction& tx,
        unsigned int txIndex,
        int blockHeight,
        const uint256& blockHash,
        CCoinsViewCache& view,
        uint64_t& gasUsed,
        std::string& error
    );
    
    // ===== Gas Limit Enforcement =====
    
    /**
     * Check if transaction would exceed block gas limit
     * 
     * @param currentGasUsed Gas already used in block
     * @param txGasLimit Gas limit for transaction
     * @return true if within limit
     */
    bool CheckBlockGasLimit(uint64_t currentGasUsed, uint64_t txGasLimit) const;
    
    /**
     * Get maximum gas per block
     * 
     * @return Maximum gas (10M)
     */
    uint64_t GetMaxBlockGas() const { return MAX_BLOCK_GAS; }
    
    // ===== Reputation-Based Gas Verification =====
    
    /**
     * Verify reputation-based gas costs for a transaction.
     *
     * POLICY ONLY - NOT a consensus rule. Do not call this from a path that can
     * make a block invalid. The expectation it checks against is computed from
     * node-local state (reputation, local network-load estimate, locally tracked
     * gas subsidies and price guarantees), so different nodes legitimately reach
     * different answers for the same transaction. Kept for relay/mempool use and
     * for operator tooling that wants to explain a fee decision.
     *
     * Ensures:
     * - Free gas eligibility is valid (80+ reputation)
     * - Gas discounts match reputation
     * - Gas subsidies are properly applied
     * 
     * @param tx Transaction
     * @param blockHeight Block height
     * @param view Coins view used to resolve the transaction's input values so
     *             the actual fee (inputs - outputs) can be verified against the
     *             expected gas-based fee
     * @return true if gas costs are valid
     */
    bool VerifyReputationGasCosts(
        const CTransaction& tx,
        int blockHeight,
        const CCoinsViewCache& view
    );
    
    // ===== Contract Deployment =====
    
    /**
     * Deploy contract from transaction
     * 
     * @param tx Transaction containing deployment
     * @param blockHeight Block height
     * @param blockHash Hash of the block being connected (threaded to the
     *                  Enhanced VM for BLOCKHASH/block context, bugfix 2.60)
     * @param view Coins view
     * @param gasUsed Output: gas used
     * @param contractAddr Output: deployed contract address
     * @param error Output: error message if deployment fails
     * @return true if deployment succeeded
     */
    bool DeployContract(
        const CTransaction& tx,
        int blockHeight,
        const uint256& blockHash,
        CCoinsViewCache& view,
        uint64_t& gasUsed,
        uint160& contractAddr,
        std::string& error
    );
    
    // ===== Contract Execution =====
    
    /**
     * Execute contract call from transaction
     * 
     * @param tx Transaction containing call
     * @param blockHeight Block height
     * @param blockHash Hash of the block being connected (threaded to the
     *                  Enhanced VM for BLOCKHASH/block context, bugfix 2.60)
     * @param view Coins view
     * @param gasUsed Output: gas used
     * @param error Output: error message if call fails
     * @return true if call succeeded
     */
    bool ExecuteContractCall(
        const CTransaction& tx,
        int blockHeight,
        const uint256& blockHash,
        CCoinsViewCache& view,
        uint64_t& gasUsed,
        std::string& error
    );
    
    // ===== State Management =====
    
    /**
     * Save contract state changes to database
     * 
     * @param fJustCheck If true, don't actually save (for testing)
     * @return true if save succeeded
     */
    bool SaveContractState(bool fJustCheck);
    
    /**
     * Rollback contract state changes
     * 
     * Called when block validation fails.
     */
    void RollbackContractState();
    
    // ===== Gas Subsidy Distribution =====
    
    /**
     * Distribute gas subsidies for block
     * 
     * Called after all transactions are executed.
     * 
     * @param block Block
     * @param blockHeight Block height
     * @return true if distribution succeeded
     */
    bool DistributeGasSubsidies(
        const CBlock& block,
        int blockHeight
    );
    
    /**
     * Process gas rebates (10 block confirmation)
     * 
     * @param blockHeight Current block height
     * @return true if processing succeeded
     */
    bool ProcessGasRebates(int blockHeight);
    
    /**
     * Accumulate the total gas subsidy claimed by a block and check it against
     * the per-block subsidy maximum (bugfix 2.1).
     * 
     * Every subsidy-eligible contract transaction contributes its subsidizable
     * gas toward the block's subsidy budget.
     * 
     * @param block Block to evaluate
     * @param accumulatedSubsidy Output: total accumulated subsidy for the block
     * @return true if the accumulated subsidy is within the per-block maximum,
     *         false if it exceeds the maximum (the block must be rejected)
     */
    bool AccumulateBlockSubsidy(const CBlock& block, uint64_t& accumulatedSubsidy);
    
    // ===== Statistics =====
    
    /**
     * Get validation statistics
     * 
     * @return Validation result with statistics
     */
    const BlockValidationResult& GetLastResult() const { return m_lastResult; }
    
    // ===== HAT v2 Consensus Integration =====
    
    /**
     * Set HAT consensus validator
     * 
     * @param validator HAT consensus validator instance
     */
    void SetHATConsensusValidator(class HATConsensusValidator* validator);
    
    /**
     * Validate block transactions have completed HAT consensus
     * 
     * Checks that all CVM/EVM transactions in block have:
     * - Completed HAT v2 validation (not PENDING_VALIDATION)
     * - Been approved (VALIDATED state, not REJECTED or DISPUTED)
     * 
     * @param block Block to validate
     * @param error Output error message
     * @return true if all transactions validated
     */
    bool ValidateBlockHATConsensus(const CBlock& block, std::string& error);
    
    /**
     * Record fraud attempts in block
     * 
     * Adds fraud records as special transactions in block.
     * Called during block creation (mining).
     * 
     * @param block Block to add fraud records to
     * @param fraudRecords Fraud records to include
     * @return true if records added successfully
     */
    bool RecordFraudInBlock(CBlock& block, const std::vector<struct FraudRecord>& fraudRecords);
    
    /**
     * Extract fraud records from block
     * 
     * Parses fraud records from block transactions.
     * Called during block validation.
     * 
     * @param block Block to extract from
     * @return Vector of fraud records
     */
    std::vector<struct FraudRecord> ExtractFraudRecords(const CBlock& block);
    
private:
    CVMDatabase* m_db;
    std::shared_ptr<TrustContext> m_trustContext;
    std::unique_ptr<EnhancedVM> m_vm;
    std::unique_ptr<FeeCalculator> m_feeCalculator;
    std::unique_ptr<GasSubsidyTracker> m_gasSubsidyTracker;
    class HATConsensusValidator* m_hatValidator;  // HAT consensus validator
    
    BlockValidationResult m_lastResult;
    
    // ===== Atomic state save / rollback journal (bugfix 1.21 / 2.21) =====
    // Snapshot of the contract-state present at block begin (captured in
    // Initialize and at the start of ValidateBlock). RollbackContractState uses
    // it to perform a REAL revert of any writes leaked by a failed block:
    //  - contracts written during the block that were NOT in the snapshot are
    //    erased (newly-created contracts removed),
    //  - contracts that existed before the block but were modified are restored
    //    to their snapshot value.
    // m_stateCommitted is set true by SaveContractState on a successful block so
    // an accepted (committed) block's state is NEVER rolled back (preservation
    // 3.17 / 3.23).
    std::set<uint160> m_contractSnapshot;
    std::map<uint160, Contract> m_contractSnapshotValues;
    bool m_stateCommitted;
    
    /**
     * Capture a snapshot of the current contract-state so a failed block can be
     * reverted. Clears the committed flag (a fresh block starts uncommitted).
     */
    void SnapshotContractState();
    
    // Actual gas used per transaction during this block's execution, keyed by
    // txid. Populated in ValidateBlock so DistributeGasSubsidies can record the
    // real gas used (rather than the gas limit) for each subsidy.
    std::map<uint256, uint64_t> m_txGasUsed;

    // Timestamp of the block currently being validated (block.GetBlockTime()).
    //
    // DETERMINISM: every timestamp written to CVM state while connecting a block
    // must come from the block itself, never from GetTime(). Wall-clock stamps
    // differ on every node, so the trust/HAT records derived from them - and
    // therefore the reputation scores read back out of them - would silently
    // diverge across the network and between a live sync and a -reindex of the
    // same chain.
    int64_t m_blockTime = 0;

    // Per-block gas ceiling for the current network, taken from
    // chainparams.cvmMaxGasPerBlock at the start of ValidateBlock. Zero means
    // "not validating a block", in which case CheckBlockGasLimit falls back to
    // MAX_BLOCK_GAS. Previously the hardcoded constant was used directly, so the
    // consensus parameter had no effect at all.
    uint64_t m_maxBlockGas = 0;
    
    // Gas limit constants
    static constexpr uint64_t MAX_BLOCK_GAS = 10000000; // 10M gas per block
    static constexpr uint64_t MAX_TX_GAS = 1000000;     // 1M gas per transaction
    
    /**
     * Check if CVM soft fork is active
     * 
     * @param blockHeight Block height
     * @param chainparams Chain parameters
     * @return true if active
     */
    bool IsCVMActive(int blockHeight, const Consensus::Params& chainparams);
    
    /**
     * Extract gas limit from transaction
     * 
     * @param tx Transaction
     * @return Gas limit, or 0 if not CVM/EVM transaction
     */
    uint64_t ExtractGasLimit(const CTransaction& tx);
    
    /**
     * Get sender address from transaction
     * 
     * @param tx Transaction
     * @param view Coins view for input lookup
     * @return Sender address
     */
    uint160 GetSenderAddress(const CTransaction& tx, CCoinsViewCache& view);
};

} // namespace CVM

#endif // CASCOIN_CVM_BLOCK_VALIDATOR_H
