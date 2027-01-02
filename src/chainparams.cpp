// Copyright (c) 2010 Satoshi Nakamoto
// Copyright (c) 2009-2017 The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <chainparams.h>
#include <consensus/merkle.h>

#include <tinyformat.h>
#include <util.h>
#include <utilstrencodings.h>
#include <base58.h> // Cascoin: Needed for DecodeDestination()

#include <assert.h>

#include <chainparamsseeds.h>

static CBlock CreateGenesisBlock(const char* pszTimestamp, const CScript& genesisOutputScript, uint32_t nTime, uint32_t nNonce, uint32_t nBits, int32_t nVersion, const CAmount& genesisReward)
{
    CMutableTransaction txNew;
    txNew.nVersion = 1;
    txNew.vin.resize(1);
    txNew.vout.resize(1);
    txNew.vin[0].scriptSig = CScript() << 486604799 << CScriptNum(4) << std::vector<unsigned char>((const unsigned char*)pszTimestamp, (const unsigned char*)pszTimestamp + strlen(pszTimestamp));
    txNew.vout[0].nValue = genesisReward;
    txNew.vout[0].scriptPubKey = genesisOutputScript;

    CBlock genesis;
    genesis.nTime    = nTime;
    genesis.nBits    = nBits;
    genesis.nNonce   = nNonce;
    genesis.nVersion = nVersion;
    genesis.vtx.push_back(MakeTransactionRef(std::move(txNew)));
    genesis.hashPrevBlock.SetNull();
    genesis.hashMerkleRoot = BlockMerkleRoot(genesis);
    return genesis;
}

/**
 * Build the genesis block. Note that the output of its generation
 * transaction cannot be spent since it did not originally exist in the
 * database.
 *
 * CBlock(hash=000000000019d6, ver=1, hashPrevBlock=00000000000000, hashMerkleRoot=4a5e1e, nTime=1231006505, nBits=1d00ffff, nNonce=2083236893, vtx=1)
 *   CTransaction(hash=4a5e1e, ver=1, vin.size=1, vout.size=1, nLockTime=0)
 *     CTxIn(COutPoint(000000, -1), coinbase 04ffff001d0104455468652054696d65732030332f4a616e2f32303039204368616e63656c6c6f72206f6e206272696e6b206f66207365636f6e64206261696c6f757420666f722062616e6b73)
 *     CTxOut(nValue=50.00000000, scriptPubKey=0x5F1DF16B2B704C8A578D0B)
 *   vMerkleTree: 4a5e1e
 */
static CBlock CreateGenesisBlock(uint32_t nTime, uint32_t nNonce, uint32_t nBits, int32_t nVersion, const CAmount& genesisReward)
{
    const char* pszTimestamp = "Cascoin Official Launch: 13/Apr/2024 - The Future of Hybrid Consensus";
    const CScript genesisOutputScript = CScript() << ParseHex("047a7a73093d1606ee3b5c364975d8fd0798186d21332c1529688b5102abc931f31114fc3106515b417a864f81fc2d020cdccf72f3d77b92ca3093328cbebcade0") << OP_CHECKSIG;
    return CreateGenesisBlock(pszTimestamp, genesisOutputScript, nTime, nNonce, nBits, nVersion, genesisReward);
}

void CChainParams::UpdateVersionBitsParameters(Consensus::DeploymentPos d, int64_t nStartTime, int64_t nTimeout)
{
    consensus.vDeployments[d].nStartTime = nStartTime;
    consensus.vDeployments[d].nTimeout = nTimeout;
}

/**
 * Main network
 */
/**
 * What makes a good checkpoint block?
 * + Is surrounded by blocks with reasonable timestamps
 *   (no blocks before with a timestamp after, none after with
 *    timestamp before)
 * + Contains no strange transactions
 */

class CMainParams : public CChainParams {
public:
    CMainParams() {
        strNetworkID = "main";
        consensus.nSubsidyHalvingInterval = 840000;
        consensus.BIP16Height = 0; // 87afb798a3ad9378fcd56123c81fb31cfd9a8df4719b9774d71730c16315a092 - October 1, 2012
        consensus.BIP34Height = 1; // Activate BIP34 after the genesis block
        consensus.BIP34Hash = uint256S("0xeedd29e9e095e28308e5e138952d7f70cc6f06387bebfa0b3b4fd5a615f5dca9");
        consensus.BIP65Height = 0; // bab3041e8977e0dc3eeff63fe707b92bde1dd449d8efafb248c27c8264cc311a
        consensus.BIP66Height = 0; // 7aceee012833fa8952f8835d8b1b3ae233cd6ab08fdb27a771d2bd7bdc491894
        consensus.powLimit = uint256S("00000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
        consensus.nPowTargetTimespan = 3.5 * 24 * 60 * 60; // 3.5 days
        consensus.nPowTargetSpacing = 2.5 * 60;
        consensus.fPowAllowMinDifficultyBlocks = false;
        consensus.fPowNoRetargeting = false;
        consensus.nRuleChangeActivationThreshold = 6048; // 75% of 8064
        consensus.nMinerConfirmationWindow = 8064; // nPowTargetTimespan / nPowTargetSpacing * 4
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].bit = 28;
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE ; // January 1, 2008
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT; // December 31, 2008

        // Deployment of BIP68, BIP112, and BIP113.
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].bit = 0;
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE; // January 28, 2017
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT; // January 31st, 2018

        // Deployment of SegWit (BIP141, BIP143, and BIP147)
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].bit = 1;
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE; // January 28, 2017
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT; // January 31st, 2018

        // Cascoin: Labyrinth: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH].bit = 7;
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE; // Dec 26, 2018
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT; // Dec 26, 2019

        // Cascoin: Labyrinth 1.1: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH_1_1].bit = 9;
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH_1_1].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;  // Sept 20, 2019
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH_1_1].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;    // Sept 20, 2020

        // Cascoin: MinotaurX+Labyrinth1.2: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_MINOTAURX].bit = 7;
        consensus.vDeployments[Consensus::DEPLOYMENT_MINOTAURX].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;  // 1200 UTC Sept 16, 2021
        consensus.vDeployments[Consensus::DEPLOYMENT_MINOTAURX].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;  // Start + 1 year

        // Cascoin: Rialto: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_RIALTO].bit = 9;
        consensus.vDeployments[Consensus::DEPLOYMENT_RIALTO].nStartTime = 2000000000;               // Far future (2033)
        consensus.vDeployments[Consensus::DEPLOYMENT_RIALTO].nTimeout = 2000000000 + 31536000;      // Start + 1 year

        // Cascoin: CVM-EVM: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].bit = 10;
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].nStartTime = 1750000000;  // ~March 2025 - Start signaling for CVM-EVM enhancement
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].nTimeout = 1750000000 + 31536000;  // Start + 1 year

        // Cascoin fields
        consensus.powForkTime = 0;                 // Time of PoW hash method change
        consensus.lastScryptBlock = -1;                // Height of last scrypt block
        consensus.powLimitSHA = uint256S("00000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffff");   // Initial hash target at fork
        consensus.slowStartBlocks = 0;                   // Scale post-fork block reward up over this many blocks
        consensus.premineAmount = 0;                   // Premine amount (less than 1% of issued currency at fork time)
        std::vector<unsigned char> vch = ParseHex("76a9145d613503928485276a83a4dc6abf22b8ce7fb16488ac");
        consensus.premineOutputScript = CScript(vch.begin(), vch.end());	// Output script for premine block (CashierDaZEsyBQkuvv4c2uPZFx6m2XTgT)
        consensus.totalMoneySupplyHeight = 6215968;         // Height at which TMS is reached, do not issue rewards past this point

        // Cascoin: Labyrinth: Consensus Fields
        consensus.minMouseCost = 10000;                       // Minimum cost of a mouse, used when no more block rewards
        consensus.mouseCostFactor = 2500;                     // Mouse cost is block_reward/mouseCostFactor
        consensus.mouseCreationAddress = "LabyrinthCascoinBurnAddressXXXXXXXXXXkTBcG";        // Properly formatted unspendable address for mouse creation
        consensus.labyrinthCommunityAddress = "HF2sgFXX5NgDojHhTPCTFknc6bqh3xCd8u";      // Community fund address
        consensus.communityContribFactor = 10;              // Optionally, donate bct_value/maxCommunityContribFactor to community fund
        consensus.mouseGestationBlocks = 48*24;               // The number of blocks for a new mouse to mature
        consensus.mouseLifespanBlocks = 48*24*14;             // The number of blocks a mouse lives for after maturation
        consensus.powLimitLabyrinth = uint256S("000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");  // Target for ~2^20 work, good for CPU bootstrap
        consensus.minLabyrinthCheckBlock = 0;              // Allow checking for Labyrinth blocks from the start (was 1537566)
        consensus.labyrinthTargetAdjustAggression = 30;          // Snap speed for mouse hash target adjustment EMA
        consensus.labyrinthBlockSpacingTarget = 2;               // Target Labyrinth block frequency (1 out of this many blocks should be Labyrinthmined)
        consensus.labyrinthBlockSpacingTargetTypical = 3;        // Observed Labyrinth block frequency (1 out of this many blocks are observed to be Labyrinth)
        consensus.labyrinthBlockSpacingTargetTypical_1_1 = 2;    // Observed Labyrinth block frequency in Labyrinth 1.1 (1 out of this many blocks are observed to be Labyrinth)
        consensus.labyrinthNonceMarker = 192;                    // Nonce marker for labyrinthmined blocks

        // Cascoin: Labyrinth 1.1-related consensus fields
        consensus.minK = 2;                                 // Minimum chainwork scale for Labyrinth blocks (see Labyrinth whitepaper section 5)
        consensus.maxK = 16;                                // Maximum chainwork scale for Labyrinth blocks (see Labyrinth whitepaper section 5)
        consensus.maxLabyrinthDiff = 0.006;                      // Labyrinth difficulty at which max chainwork bonus is awarded
        consensus.maxKPow = 5;                              // Maximum chainwork scale for PoW blocks
        consensus.powSplit1 = 0.005;                        // Below this Labyrinth difficulty threshold, PoW block chainwork bonus is halved
        consensus.powSplit2 = 0.0025;                       // Below this Labyrinth difficulty threshold, PoW block chainwork bonus is halved again
        consensus.maxConsecutiveLabyrinthBlocks = 2;             // Maximum labyrinth blocks that can occur consecutively before a PoW block is required
        consensus.labyrinthDifficultyWindow = 36;                // How many blocks the SMA averages over in labyrinth difficulty adjust

        // Cascoin: MinotaurX+Labyrinth1.2-related consensus fields
        consensus.lwmaAveragingWindow = 90;                 // Averaging window size for LWMA diff adjust
        consensus.powTypeLimits.emplace_back(uint256S("0x00000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffff"));   // sha256d limit
        consensus.powTypeLimits.emplace_back(uint256S("0x000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"));   // MinotaurX limit

        // Cascoin: Rialto-related consensus fields
        // Note: These are *NOT* finalised.
        consensus.nickCreationAddress       = "HF2sgFXX5NgDojHhTPCTFknc6bqh3xCd8u";     // Nick creation address
        consensus.nickCreationCost3Char     = 1000000000000;                            // Minimum costs to register a nick
        consensus.nickCreationCost4Char     = 100000000000;
        consensus.nickCreationCostStandard  = 1000000000;
        consensus.nickCreationAntiDust      = 10000;                                    // Portion of creation cost burnt in 2nd output

        // Cascoin: CVM (Cascoin Virtual Machine) related consensus fields
        consensus.cvmActivationHeight       = 220000;                                   // Activate CVM at block 220000 (2+ months for network upgrade)
        consensus.cvmMaxGasPerBlock         = 10000000;                                 // 10M gas per block
        consensus.cvmMaxGasPerTx            = 1000000;                                  // 1M gas per transaction
        consensus.cvmMaxCodeSize            = 24576;                                    // 24KB max contract size

        // Cascoin: L2 (Layer 2 burn-and-mint) activation height. Set to a
        // coordinated future block so all nodes begin recognising L2COMMIT /
        // L2FORCE outputs and burn-minting at the same L1 height. Adjust to the
        // real upgrade height before mainnet release.
        consensus.l2ActivationHeight        = 400000;                                   // Activate L2 anchoring/minting at block 400000 (future coordinated upgrade)

        // Cascoin: CVM per-block subsidy maximum enforced from a future height so
        // existing mainnet history is not retroactively invalidated. Adjust to
        // the coordinated upgrade height before release (current mainnet ~276k).
        consensus.cvmSubsidyMaxActivationHeight = 500000;                               // Enforce CVM per-block subsidy cap from block 500000

        // Cascoin: CVM opcode completion (OP_PUBKEY + cross-contract OP_CALL).
        // Scheduled together with the other pending CVM consensus tightenings so
        // the network performs a single coordinated upgrade. Must stay above the
        // live tip until the release ships.
        consensus.cvmOpcodeV2ActivationHeight = 500000;                                 // OP_PUBKEY / OP_CALL become functional at block 500000

        // Cascoin: HAT v2 validator payments become a consensus rule here.
        // Advisory (log-only) before this height so blocks mined during the
        // transition, which predate validator payouts, stay valid.
        consensus.cvmValidatorPaymentActivationHeight = 500000;                         // Enforce coinbase validator payments from block 500000

        // Cascoin: Anti-Scam Reputation System (ASRS) related consensus fields
        consensus.asrsActivationHeight      = 220000;                                   // Activate ASRS at block 220000 (2+ months for network upgrade)
        consensus.asrsMinVotingPower        = 1;                                        // Minimum voting power to participate
        consensus.asrsMaxScoreChange        = 1000;                                     // Max score change per vote

        // Cascoin: Post-Quantum Cryptography (PQC) related consensus fields
        // Requirements: 6.1 (mainnet activation at block 350000)
        consensus.quantumActivationHeight   = 350000;                                   // Activate quantum at block 350000 (current: ~276606)
        consensus.maxQuantumSignatureSize   = 700;                                      // Maximum FALCON-512 signature size
        consensus.maxQuantumPubKeySize      = 897;                                      // FALCON-512 public key size
        consensus.cvmQuantumVerifyGas       = 3000;                                     // Gas cost for VERIFY_SIG_QUANTUM in CVM

        // Cascoin: Quantum: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].bit = 11;
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].nStartTime = 1800000000;  // ~January 2027 - Start signaling for quantum
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].nTimeout = 1800000000 + 31536000;  // Start + 1 year

        // The best chain should have at least this much work.
        consensus.nMinimumChainWork = uint256S("0x00000000000000000000000000000000000000000000019f32de3cbfa02fbdcc");  // Cascoin: 325000

        // By default assume that the signatures in ancestors of this block are valid.
        consensus.defaultAssumeValid = uint256S("0x4f11ac327fc2b8ca97fbe2e384c3f82477e8be9aea6898c75ba477b8986d9660"); // Cascoin: 325000

        /**
         * The message start string is designed to be unlikely to occur in normal data.
         * The characters are rarely used upper ASCII, not valid as UTF-8, and produce
         * a large 32-bit integer with any alignment.
         */
        pchMessageStart[0] = 0xca;
        pchMessageStart[1] = 0x5c;
        pchMessageStart[2] = 0x01;
        pchMessageStart[3] = 0xcf;
        nDefaultPort = 22222;
        nPruneAfterHeight = 100000;

        genesis = CreateGenesisBlock(1744615453, 517471, 0x1e0ffff0, 1, 50 * COIN);
        consensus.hashGenesisBlock = genesis.GetHash();
        assert(consensus.hashGenesisBlock == uint256S("0x00000928be1f2ccc448590307e4f6e165702244b5be0f79c08e48d1fc7128c82"));
        assert(genesis.hashMerkleRoot == uint256S("0x4a31ddc148dbb95ec904c376f0d84e9c23ebcf12a91f6100d3a43df055bb5460"));

        // Note that of those with the service bits flag, most only support a subset of possible options
        vSeeds.emplace_back("seed.cascoin.net");

        base58Prefixes[PUBKEY_ADDRESS] = std::vector<unsigned char>(1, 40);
        base58Prefixes[SCRIPT_ADDRESS] = std::vector<unsigned char>(1, 8);
        base58Prefixes[SCRIPT_ADDRESS2] = std::vector<unsigned char>(1, 50);
        base58Prefixes[SECRET_KEY] = std::vector<unsigned char>(1, 188);
        base58Prefixes[EXT_PUBLIC_KEY] = {0x04, 0x88, 0xB2, 0x1E};
        base58Prefixes[EXT_SECRET_KEY] = {0x04, 0x88, 0xAD, 0xE4};

        bech32_hrp = "cas";

        vFixedSeeds = std::vector<SeedSpec6>(pnSeed6_main, pnSeed6_main + ARRAYLEN(pnSeed6_main));

        fDefaultConsistencyChecks = false;
        fRequireStandard = true;
        fMineBlocksOnDemand = false;

        checkpointData = {
            {
                {      0, uint256S("0x00000928be1f2ccc448590307e4f6e165702244b5be0f79c08e48d1fc7128c82")},
                {   1000, uint256S("0x00000000000001b262f4e944164c265f8b0920be93145c6684899a7ac8f2bfa8")},
                {   5000, uint256S("0x40f4291b0effa3a18da3783893f54267c15981d823079fa96a9051b904752f2e")},
                {  10000, uint256S("0x0000000000000033cd892cecb865b540c1b47b8ebd33b580d3cf5fab8e1749d7")},
                {  25000, uint256S("0x10570364830e64f80bd30706d2641a372790905d69f27f279dfdcad172dd72cd")},
                {  50000, uint256S("0xed6770bd11e30f3c7ac63b83e0c678e5c41de57f411665f2cedf7413a39f2758")},
                {  75000, uint256S("0x1ee3a373ab61d1ac1510f552694dfa495dc4f17a5b4e19e9765e81af34916630")},
                { 100000, uint256S("0x42f20f745597640a95da0981892c32a3096874603079f533c15b72dd65b37582")},
                { 125000, uint256S("0x00000000000000853a9d9b6cbe3f8f415fed700e98875b67d9f09d84248ab632")},
                { 150000, uint256S("0x078c1f356f30792bb93c6f274a3ae6564956967f8d8a30d2a24d4bda3412ffea")},
                { 175000, uint256S("0x4ead32229f5571e55df50c16bb3684380ee39428cdd8b4a602fcd3d87a5b5170")},
                { 200000, uint256S("0x0000000000000244995e06e8de63710c7f6f91e0eaf7676fe5fad90d6c97177f")},
                { 225000, uint256S("0xbc05116b5b8905a089f4137ee0f55080a88ed095fb0fa563b5342c6e485d2967")},
                { 250000, uint256S("0xe51725eb11588bddcedc16be5c2004eda5c4e158faa24b8a4131cdd604dd4ee4")},
                { 275000, uint256S("0x44eeed572e461088763c87811ad4f9897d1207acb0a9c35f8cdfe7be86872925")},
                { 300000, uint256S("0x6996b53f8bafa7f6c645068f2d2d7207dcd9511afe7a7890c32453bc0afd404d")},
                { 325000, uint256S("0x4f11ac327fc2b8ca97fbe2e384c3f82477e8be9aea6898c75ba477b8986d9660")},
            }
        };

        chainTxData = ChainTxData{
            // Data as of block 4f11ac327fc2b8ca97fbe2e384c3f82477e8be9aea6898c75ba477b8986d9660 (height 325000).
            1773358647, // * UNIX timestamp of last known number of transactions
            382739,     // * total number of transactions between genesis and that timestamp
                        //   (the tx=... number in the SetBestChain debug.log lines)
            0.0145490754798602  // * estimated number of transactions per second after that timestamp
        };
    }
};

/**
 * Testnet (v3)
 */
class CTestNetParams : public CChainParams {
public:
    CTestNetParams() {
        strNetworkID = "test";
        consensus.nSubsidyHalvingInterval = 840000;
        consensus.BIP16Height = 0; // always enforce BIP16
        consensus.BIP34Height = 1;
        consensus.BIP34Hash = uint256S("0x00000928be1f2ccc448590307e4f6e165702244b5be0f79c08e48d1fc7128c82"); // Block hash at block 48
        consensus.BIP65Height = 0;
        consensus.BIP66Height = 0;
        consensus.powLimit = uint256S("00000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
        consensus.nPowTargetTimespan = 3.5 * 24 * 60 * 60; // 3.5 days
        consensus.nPowTargetSpacing = 2.5 * 60;
        consensus.fPowAllowMinDifficultyBlocks = true;
        consensus.fPowNoRetargeting = false;
        consensus.nRuleChangeActivationThreshold = 15; // Require 75% of last 20 blocks to activate rulechanges
        consensus.nMinerConfirmationWindow = 20;
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].bit = 28;
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE; // January 1, 2008
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT; // December 31, 2008

        // Deployment of BIP68, BIP112, and BIP113.
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].bit = 0;
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;                  // Feb 13, 2024
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;         // Start + 1 year

        // Deployment of SegWit (BIP141, BIP143, and BIP147)
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].bit = 1;
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;               // Feb 13, 2024
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;      // Start + 1 year

        // Cascoin: Labyrinth: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH].bit = 7;
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;                 // Feb 13, 2024
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;        // Start + 1 year

        // Cascoin: Labyrinth 1.1: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH_1_1].bit = 9;
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH_1_1].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;             // Feb 13, 2024 (but later than the above 3)
        consensus.vDeployments[Consensus::DEPLOYMENT_LABYRINTH_1_1].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;    // Start + 1 year

        // Cascoin: MinotaurX+Labyrinth1.2: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_MINOTAURX].bit = 2;
        consensus.vDeployments[Consensus::DEPLOYMENT_MINOTAURX].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;            // Feb 13, 2024 (but later than the above 4!)
        consensus.vDeployments[Consensus::DEPLOYMENT_MINOTAURX].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;   // Start + 1 year

        // Cascoin: Rialto: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_RIALTO].bit = 8;
        consensus.vDeployments[Consensus::DEPLOYMENT_RIALTO].nStartTime = 2000000000;               // Feb 14, 2024
        consensus.vDeployments[Consensus::DEPLOYMENT_RIALTO].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;      // Start + 1 year

        // Cascoin: CVM-EVM: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].bit = 10;
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].nStartTime = 1745000000;  // ~February 2025 - Earlier activation for testnet
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].nTimeout = 1745000000 + 31536000;  // Start + 1 year

        // Cascoin fields
        consensus.powForkTime = 0;                 // Time of PoW hash method change (block 50)
        consensus.lastScryptBlock = 0;                     // Height of last scrypt block
        consensus.powLimitSHA = uint256S("00000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffff");   // Initial hash target at fork
        consensus.slowStartBlocks = 0;                   // Scale post-fork block reward up over this many blocks
        consensus.premineAmount = 0;                   // Premine amount (less than 1% of issued currency at fork time)
//        std::vector<unsigned char> vch = ParseHex("HF2sgFXX5NgDojHhTPCTFknc6bqh3xCd8u");
//        consensus.premineOutputScript = CScript(vch.begin(), vch.end());	// Output script for premine block (CashierDaZEsyBQkuvv4c2uPZFx6m2XTgT)
        consensus.premineOutputScript = CScript();
        consensus.totalMoneySupplyHeight = 6215968;         // Height at which TMS is reached, do not issue rewards past this point (Note, not accurate value for testnet)

        // Cascoin: Labyrinth: Consensus Fields
        consensus.minMouseCost = 10000;                       // Minimum cost of a mouse, used when no more block rewards
        consensus.mouseCostFactor = 2500;                     // Mouse cost is block_reward/mouseCostFactor
        consensus.mouseCreationAddress = "tEstNetCreateCASWorkerMouseXXXYq6T3r";        // Unspendable address for mouse creation
        consensus.labyrinthCommunityAddress = "tCY5JWV4LYe64ivrAE2rD6P3bYxYtcoTsz";      // Community fund address
        consensus.communityContribFactor = 10;              // Optionally, donate bct_value/maxCommunityContribFactor to community fund
        consensus.mouseGestationBlocks = 40;                  // The number of blocks for a new mouse to mature
        consensus.mouseLifespanBlocks = 48*24*14;             // The number of blocks a mouse lives for after maturation
        consensus.powLimitLabyrinth = uint256S("000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");  // Target for ~2^20 work, good for CPU bootstrap
        consensus.minLabyrinthCheckBlock = 50;                   // Don't bother checking below this height for Labyrinth blocks (not used for consensus/validation checks, just efficiency when looking for potential BCTs)
        consensus.labyrinthTargetAdjustAggression = 30;          // Snap speed for mouse hash target adjustment EMA
        consensus.labyrinthBlockSpacingTarget = 2;               // Target Labyrinth block frequency (1 out of this many blocks should be Labyrinthmined)
        consensus.labyrinthBlockSpacingTargetTypical = 3;        // Observed Labyrinth block frequency (1 out of this many blocks are observed to be Labyrinth)
        consensus.labyrinthBlockSpacingTargetTypical_1_1 = 2;    // Observed Labyrinth block frequency in Labyrinth 1.1 (1 out of this many blocks are observed to be Labyrinth)
        consensus.labyrinthNonceMarker = 192;                    // Nonce marker for labyrinthmined blocks

        // Cascoin: Labyrinth 1.1-related consensus fields
        consensus.minK = 2;                                 // Minimum chainwork scale for Labyrinth blocks (see Labyrinth whitepaper section 5)
        consensus.maxK = 10;                                // Maximum chainwork scale for Labyrinth blocks (see Labyrinth whitepaper section 5)
        consensus.maxLabyrinthDiff = 0.002;                      // Labyrinth difficulty at which max chainwork bonus is awarded
        consensus.maxKPow = 5;                              // Maximum chainwork scale for PoW blocks
        consensus.powSplit1 = 0.001;                        // Below this Labyrinth difficulty threshold, PoW block chainwork bonus is halved
        consensus.powSplit2 = 0.0005;                       // Below this Labyrinth difficulty threshold, PoW block chainwork bonus is halved again
        consensus.maxConsecutiveLabyrinthBlocks = 2;             // Maximum labyrinth blocks that can occur consecutively before a PoW block is required
        consensus.labyrinthDifficultyWindow = 36;                // How many blocks the SMA averages over in labyrinth difficulty adjust

        // Cascoin: MinotaurX+Labyrinth1.2-related consensus fields
        consensus.lwmaAveragingWindow = 90;                 // Averaging window size for LWMA diff adjust
        consensus.powTypeLimits.emplace_back(uint256S("0x000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"));   // sha256d limit
        consensus.powTypeLimits.emplace_back(uint256S("0x000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"));   // MinotaurX limit

        // Cascoin: Rialto-related consensus fields
        consensus.nickCreationAddress = "tKJjaPcSS3nXYBN4QmmYnSanr9oUhSXAZB";        // Nick creation address
        consensus.nickCreationCost3Char     = 100000000000; // Minimum costs to register a nick
        consensus.nickCreationCost4Char     = 5000000000;
        consensus.nickCreationCostStandard  = 100000000;
        consensus.nickCreationAntiDust      = 10000;        // Portion of creation cost burnt in 2nd output
        //consensus.firstRialtoBlock = uint256S("0xb602f3f5093626bea32c5b9cf499de562e7a364dbe55ee3d34211e7f15502a7e");   // Block 500: First block to consider for Rialto registrations (only required if launching without a UASF)

        // Cascoin: CVM (Cascoin Virtual Machine) related consensus fields
        consensus.cvmActivationHeight       = 500;                                      // Activate CVM at block 500 (earlier for testing)
        consensus.cvmMaxGasPerBlock         = 10000000;                                 // 10M gas per block
        consensus.cvmMaxGasPerTx            = 1000000;                                  // 1M gas per transaction
        consensus.cvmMaxCodeSize            = 24576;                                    // 24KB max contract size

        // Cascoin: L2 (Layer 2 burn-and-mint) activation height (testnet: early).
        consensus.l2ActivationHeight        = 500;                                      // Activate L2 anchoring/minting at block 500 (earlier for testing)

        // Cascoin: CVM per-block subsidy maximum. The live testnet chain (tip
        // ~7131) already contains blocks that predate this stricter rule and
        // whose subsidy exceeds the cap; enforcing it from cvmActivationHeight
        // (500) retroactively rejected them and stalled every upgraded node.
        // Activate it just above the current tip so existing history stays valid
        // and the cap applies only to newly mined blocks.
        consensus.cvmSubsidyMaxActivationHeight = 7132;                                 // Enforce CVM per-block subsidy cap from block 7132 (current tip 7131 + 1)

        // Cascoin: CVM opcode completion (OP_PUBKEY + cross-contract OP_CALL).
        // Set two blocks above the current live testnet tip (7239) so the new
        // opcode behaviour activates almost immediately and can be exercised by
        // mining, while all already-validated history stays reproducible.
        consensus.cvmOpcodeV2ActivationHeight = 7241;                                    // OP_PUBKEY / OP_CALL become functional at block 7241

        // Cascoin: HAT v2 validator payments become a consensus rule here.
        // MUST stay above the live tip: the existing testnet chain contains
        // blocks that pay 100% to the miner, and enforcing the split
        // retroactively would reject them and stall every upgraded node (the
        // same failure mode documented for the subsidy cap above). Set two
        // blocks above the current tip (7239) so it activates right away.
        consensus.cvmValidatorPaymentActivationHeight = 7241;                            // Enforce coinbase validator payments from block 7241

        // Cascoin: Anti-Scam Reputation System (ASRS) related consensus fields
        consensus.asrsActivationHeight      = 500;                                      // Activate ASRS at block 500 (earlier for testing)
        consensus.asrsMinVotingPower        = 1;                                        // Minimum voting power to participate
        consensus.asrsMaxScoreChange        = 1000;                                     // Max score change per vote

        // Cascoin: Post-Quantum Cryptography (PQC) related consensus fields
        // Requirements: 6.2 (testnet activation at block 50000)
        consensus.quantumActivationHeight   = 5680;                                    // Activate quantum at block 50000 (current: ~5377)
        consensus.maxQuantumSignatureSize   = 700;                                      // Maximum FALCON-512 signature size
        consensus.maxQuantumPubKeySize      = 897;                                      // FALCON-512 public key size
        consensus.cvmQuantumVerifyGas       = 3000;                                     // Gas cost for VERIFY_SIG_QUANTUM in CVM

        // Cascoin: Quantum: Deployment
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].bit = 11;
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;  // Always active for testnet
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;  // No timeout

        // The best chain should have at least this much work.
        consensus.nMinimumChainWork = uint256S("0x00");  // Block 412

        // By default assume that the signatures in ancestors of this block are valid.
        consensus.defaultAssumeValid = uint256S("0x00"); // Block 412

        // Testnet uses different magic bytes to prevent connecting to mainnet
        pchMessageStart[0] = 0xfc;
        pchMessageStart[1] = 0xc1;
        pchMessageStart[2] = 0xb7;
        pchMessageStart[3] = 0xdc;
        nDefaultPort = 22223;
        nPruneAfterHeight = 1000;

        genesis = CreateGenesisBlock(1744615453, 517471, 0x1e0ffff0, 1, 50 * COIN);
        consensus.hashGenesisBlock = genesis.GetHash();
        assert(consensus.hashGenesisBlock == uint256S("0x00000928be1f2ccc448590307e4f6e165702244b5be0f79c08e48d1fc7128c82"));
        assert(genesis.hashMerkleRoot == uint256S("0x4a31ddc148dbb95ec904c376f0d84e9c23ebcf12a91f6100d3a43df055bb5460"));

        vFixedSeeds.clear();
        vSeeds.emplace_back("testseed.cascoin.net");

        // Testnet uses different address prefixes (111 = 't' prefix like Bitcoin testnet)
        base58Prefixes[PUBKEY_ADDRESS] = std::vector<unsigned char>(1, 111);
        base58Prefixes[SCRIPT_ADDRESS] = std::vector<unsigned char>(1, 196);
        base58Prefixes[SCRIPT_ADDRESS2] = std::vector<unsigned char>(1, 58);
        base58Prefixes[SECRET_KEY] = std::vector<unsigned char>(1, 239);
        base58Prefixes[EXT_PUBLIC_KEY] = {0x04, 0x35, 0x87, 0xCF};
        base58Prefixes[EXT_SECRET_KEY] = {0x04, 0x35, 0x83, 0x94};

        bech32_hrp = "tcas";

        vFixedSeeds = std::vector<SeedSpec6>(pnSeed6_test, pnSeed6_test + ARRAYLEN(pnSeed6_test));

        fDefaultConsistencyChecks = false;
        fRequireStandard = false;
        fMineBlocksOnDemand = false;

        checkpointData = (CCheckpointData) {
            {
                {0, uint256S("0x00000d1ccd9bc4897ac8a60f4ff9c03b4683c3d3055f9a95cc8857075e34adc4")}
            }
        };

        chainTxData = ChainTxData{  // As at block 412
            1707835909,
            415,
            0.001
        };
    }
};

/**
 * Regression test
 */
class CRegTestParams : public CChainParams {
public:
    CRegTestParams() {
        strNetworkID = "regtest";
        consensus.nSubsidyHalvingInterval = 150;
        consensus.BIP16Height = 0; // always enforce P2SH BIP16 on regtest
        consensus.BIP34Height = 0; // BIP34 has not activated on regtest (far in the future so block v1 are not rejected in tests)
        consensus.BIP34Hash = uint256();
        consensus.BIP65Height = 0; // BIP65 activated on regtest (Used in rpc activation tests)
        consensus.BIP66Height = 0; // BIP66 activated on regtest (Used in rpc activation tests)
        consensus.powLimit = uint256S("00000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");
        consensus.nPowTargetTimespan = 3.5 * 24 * 60 * 60; // two weeks
        consensus.nPowTargetSpacing = 2.5 * 60;
        consensus.fPowAllowMinDifficultyBlocks = true;
        consensus.fPowNoRetargeting = true;
        consensus.nRuleChangeActivationThreshold = 108; // 75% for testchains
        consensus.nMinerConfirmationWindow = 144; // Faster than normal for regtest (144 instead of 2016)
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].bit = 28;
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].nStartTime = 0;
        consensus.vDeployments[Consensus::DEPLOYMENT_TESTDUMMY].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].bit = 0;
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].nStartTime = 0;
        consensus.vDeployments[Consensus::DEPLOYMENT_CSV].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].bit = 1;
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;
        consensus.vDeployments[Consensus::DEPLOYMENT_SEGWIT].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].bit = 10;
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;
        consensus.vDeployments[Consensus::DEPLOYMENT_CVM_EVM].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;

        // Cascoin fields
        consensus.powForkTime = 1543765622;                 // Time of PoW hash method change (block 100)
        consensus.lastScryptBlock = 200;                    // Height of last scrypt block
        consensus.powLimitSHA = uint256S("000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffffff");   // Initial hash target at fork
        consensus.slowStartBlocks = 0;                   // Scale post-fork block reward up over this many blocks
        consensus.premineAmount = 0;                   // Premine amount (less than 1% of issued currency at fork time)
//        std::vector<unsigned char> vch = ParseHex("HF2sgFXX5NgDojHhTPCTFknc6bqh3xCd8u");
//        consensus.premineOutputScript = CScript(vch.begin(), vch.end());	// Output script for premine block (CashierDaZEsyBQkuvv4c2uPZFx6m2XTgT)
        consensus.premineOutputScript = CScript();
        consensus.totalMoneySupplyHeight = 6215968;         // Height at which TMS is reached, do not issue rewards past this point (Note, not accurate value for testnet)
        consensus.labyrinthNonceMarker = 192;                    // Nonce marker for labyrinthmined blocks
        // Cascoin: Add powLimitLabyrinth for regtest, matching the other networks for consistency during bootstrap
        consensus.powLimitLabyrinth = uint256S("000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"); // Target for ~2^20 work, good for CPU bootstrap

        // Cascoin: MinotaurX+Labyrinth1.2-related consensus fields
        consensus.lwmaAveragingWindow = 90;                 // Averaging window size for LWMA diff adjust
        consensus.powTypeLimits.emplace_back(uint256S("0x000000ffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"));   // sha256d limit
        consensus.powTypeLimits.emplace_back(uint256S("0x000fffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff"));   // MinotaurX limit

        // Cascoin: Labyrinth: Consensus Fields (regtest specific defaults)
        consensus.minMouseCost = 10000;
        consensus.mouseCostFactor = 2500;
        consensus.mouseGestationBlocks = 48*24;               // reasonable default
        consensus.mouseLifespanBlocks = 48*24*14;             // reasonable default
        consensus.labyrinthTargetAdjustAggression = 30;
        consensus.labyrinthBlockSpacingTarget = 2;
        consensus.labyrinthBlockSpacingTargetTypical = 3;
        consensus.labyrinthBlockSpacingTargetTypical_1_1 = 2;

        // Cascoin: Rialto-related consensus fields
        consensus.nickCreationAddress = "tKJjaPcSS3nXYBN4QmmYnSanr9oUhSXAZB";        // Nick creation address (regtest uses same as testnet)
        consensus.nickCreationCost3Char     = 100000000000; // Minimum costs to register a nick
        consensus.nickCreationCost4Char     = 5000000000;
        consensus.nickCreationCostStandard  = 100000000;
        consensus.nickCreationAntiDust      = 10000;        // Portion of creation cost burnt in 2nd output

        // Cascoin: CVM (Cascoin Virtual Machine) related consensus fields
        consensus.cvmActivationHeight       = 0;                                        // Activate CVM immediately for regtest
        consensus.cvmMaxGasPerBlock         = 10000000;                                 // 10M gas per block
        consensus.cvmMaxGasPerTx            = 1000000;                                  // 1M gas per transaction
        consensus.cvmMaxCodeSize            = 24576;                                    // 24KB max contract size

        // Cascoin: L2 (Layer 2 burn-and-mint) activation height (regtest: immediate).
        consensus.l2ActivationHeight        = 0;                                        // Activate L2 anchoring/minting immediately for regtest

        // Cascoin: CVM per-block subsidy maximum active from genesis in regtest
        // so the subsidy-cap unit/functional tests keep exercising the rule.
        consensus.cvmSubsidyMaxActivationHeight = 0;                                    // Enforce CVM per-block subsidy cap immediately for regtest

        // Cascoin: CVM opcode completion and validator-payment enforcement are
        // active from genesis in regtest so the unit/functional tests exercise
        // the post-activation rules directly. A block with no gas-fee-bearing
        // contract transactions owes no validator share, so ordinary regtest
        // mining is unaffected.
        consensus.cvmOpcodeV2ActivationHeight = 0;                                      // OP_PUBKEY / OP_CALL functional immediately for regtest
        consensus.cvmValidatorPaymentActivationHeight = 0;                              // Enforce coinbase validator payments immediately for regtest

        // Cascoin: Anti-Scam Reputation System (ASRS) related consensus fields
        consensus.asrsActivationHeight      = 0;                                        // Activate ASRS immediately for regtest
        consensus.asrsMinVotingPower        = 1;                                        // Minimum voting power to participate
        consensus.asrsMaxScoreChange        = 1000;                                     // Max score change per vote

        // Cascoin: Post-Quantum Cryptography (PQC) related consensus fields
        // Requirements: 6.3 (regtest activation at block 1)
        consensus.quantumActivationHeight   = 1;                                        // Activate quantum at block 1 for testing
        consensus.maxQuantumSignatureSize   = 700;                                      // Maximum FALCON-512 signature size
        consensus.maxQuantumPubKeySize      = 897;                                      // FALCON-512 public key size
        consensus.cvmQuantumVerifyGas       = 3000;                                     // Gas cost for VERIFY_SIG_QUANTUM in CVM

        // Cascoin: Quantum: Deployment (always active for regtest)
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].bit = 11;
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].nStartTime = Consensus::BIP9Deployment::ALWAYS_ACTIVE;
        consensus.vDeployments[Consensus::DEPLOYMENT_QUANTUM].nTimeout = Consensus::BIP9Deployment::NO_TIMEOUT;

        // The best chain should have at least this much work.
        consensus.nMinimumChainWork = uint256S("0x00");

        // By default assume that the signatures in ancestors of this block are valid.
        consensus.defaultAssumeValid = uint256S("0x00");

        // Regtest uses different magic bytes to prevent connecting to mainnet/testnet
        pchMessageStart[0] = 0xfa;
        pchMessageStart[1] = 0xbf;
        pchMessageStart[2] = 0xb5;
        pchMessageStart[3] = 0xda;
        nDefaultPort = 22224;
        nPruneAfterHeight = 1000;

        genesis = CreateGenesisBlock(1744615453, 517471, 0x1e0ffff0, 1, 50 * COIN);
        consensus.hashGenesisBlock = genesis.GetHash();
        assert(consensus.hashGenesisBlock == uint256S("0x00000928be1f2ccc448590307e4f6e165702244b5be0f79c08e48d1fc7128c82"));
        assert(genesis.hashMerkleRoot == uint256S("0x4a31ddc148dbb95ec904c376f0d84e9c23ebcf12a91f6100d3a43df055bb5460"));

        vFixedSeeds.clear(); //!< Regtest mode doesn't have any fixed seeds.
        vSeeds.clear();      //!< Regtest mode doesn't have any DNS seeds.

        fDefaultConsistencyChecks = true;
        fRequireStandard = false;
        fMineBlocksOnDemand = true;

        checkpointData = {
            {
                {0, uint256S("0x6df96ca93ab1065decd9a64ecaae1a9e55e927cae15170fe72dc801b037ca0a3")}
            }
        };

        chainTxData = ChainTxData{
            0,
            0,
            0
        };

        // Regtest uses different address prefixes (111 = 't' prefix)
        base58Prefixes[PUBKEY_ADDRESS] = std::vector<unsigned char>(1, 111);
        base58Prefixes[SCRIPT_ADDRESS] = std::vector<unsigned char>(1, 196);
        base58Prefixes[SCRIPT_ADDRESS2] = std::vector<unsigned char>(1, 58);
        base58Prefixes[SECRET_KEY] = std::vector<unsigned char>(1, 239);
        base58Prefixes[EXT_PUBLIC_KEY] = {0x04, 0x35, 0x87, 0xCF};
        base58Prefixes[EXT_SECRET_KEY] = {0x04, 0x35, 0x83, 0x94};

        bech32_hrp = "rcas";
    }
};

static std::unique_ptr<CChainParams> globalChainParams;

const CChainParams &Params() {
    // Be robust against early thread startup: wait until SelectParams() ran
    // instead of throwing across threads which can terminate the process.
    while (!globalChainParams) {
        MilliSleep(1); // avoid busy spin; utiltime.h provides MilliSleep
    }
    return *globalChainParams;
}

std::unique_ptr<CChainParams> CreateChainParams(const std::string& chain)
{
    if (chain == CBaseChainParams::MAIN)
        return std::unique_ptr<CChainParams>(new CMainParams());
    else if (chain == CBaseChainParams::TESTNET)
        return std::unique_ptr<CChainParams>(new CTestNetParams());
    else if (chain == CBaseChainParams::REGTEST)
        return std::unique_ptr<CChainParams>(new CRegTestParams());
    throw std::runtime_error(strprintf("%s: Unknown chain %s.", __func__, chain));
}

void SelectParams(const std::string& network)
{
    SelectBaseParams(network);
    globalChainParams = CreateChainParams(network);
}

void UpdateVersionBitsParameters(Consensus::DeploymentPos d, int64_t nStartTime, int64_t nTimeout)
{
    globalChainParams->UpdateVersionBitsParameters(d, nStartTime, nTimeout);
}
