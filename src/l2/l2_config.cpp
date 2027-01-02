// Copyright (c) 2024 The Cascoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <l2/l2_config.h>
#include <l2/l2_chainparams.h>
#include <l2/leader_election.h>
#include <l2/sequencer_consensus.h>
#include <l2/l2_globals.h>
#include <util.h>
#include <chainparamsbase.h>
#include <utilmoneystr.h>

namespace l2 {

bool L2EnabledByDefault()
{
    // Deliberately keyed off the network, not a single global default: see the
    // comment on DEFAULT_L2_ENABLED_MAINNET in l2_config.h.
    return ChainNameFromCommandLine() == CBaseChainParams::MAIN
               ? DEFAULT_L2_ENABLED_MAINNET
               : DEFAULT_L2_ENABLED_TESTNET;
}

std::string GetL2HelpMessage()
{
    std::string strUsage;
    
    strUsage += HelpMessageGroup(_("Layer 2 options:"));
    strUsage += HelpMessageOpt("-l2", strprintf(_("Enable L2 functionality "
        "(default: %u on mainnet, %u on testnet/regtest). L2 is off by default on "
        "mainnet while the bridge is one-way and sequencer slashing is not "
        "economically enforced."),
        DEFAULT_L2_ENABLED_MAINNET, DEFAULT_L2_ENABLED_TESTNET));
    strUsage += HelpMessageOpt("-nol2", _("Disable L2 functionality (equivalent to -l2=0)"));
    strUsage += HelpMessageOpt("-l2mode=<mode>", strprintf(_("L2 node mode: 0=disabled, 1=light, 2=full (default: %d)"), DEFAULT_L2_MODE));
    strUsage += HelpMessageOpt("-l2chainid=<n>", strprintf(_("L2 chain ID to connect to (default: %u)"), DEFAULT_L2_CHAIN_ID_VALUE));
    
    return strUsage;
}

bool InitL2Config()
{
    // Check for -nol2 flag first (takes precedence)
    if (gArgs.GetBoolArg("-nol2", false)) {
        SetL2Enabled(false);
        SetL2NodeMode(L2NodeMode::DISABLED);
        LogPrintf("L2: Disabled via -nol2 flag\n");
        return true;
    }
    
    // Check -l2 flag (network-dependent default: off on mainnet)
    bool l2Enabled = gArgs.GetBoolArg("-l2", L2EnabledByDefault());
    SetL2Enabled(l2Enabled);
    
    if (!l2Enabled) {
        SetL2NodeMode(L2NodeMode::DISABLED);
        LogPrintf("L2: Disabled (%s)\n",
                  gArgs.IsArgSet("-l2") ? "via -l2=0" : "default for this network");
        return true;
    }

    if (ChainNameFromCommandLine() == CBaseChainParams::MAIN) {
        LogPrintf("L2: WARNING - L2 enabled on mainnet. The L1->L2 bridge is "
                  "ONE-WAY: burned CAS cannot be withdrawn back to L1. Sequencer "
                  "slashing is node-local bookkeeping and moves no coins.\n");
    }
    
    // Parse L2 mode
    int l2ModeInt = gArgs.GetArg("-l2mode", DEFAULT_L2_MODE);
    L2NodeMode l2Mode;
    
    switch (l2ModeInt) {
        case 0:
            l2Mode = L2NodeMode::DISABLED;
            SetL2Enabled(false);
            break;
        case 1:
            l2Mode = L2NodeMode::LIGHT_CLIENT;
            break;
        case 2:
            l2Mode = L2NodeMode::FULL_NODE;
            break;
        default:
            LogPrintf("L2: Invalid -l2mode value %d, using default (full node)\n", l2ModeInt);
            l2Mode = L2NodeMode::FULL_NODE;
            break;
    }
    SetL2NodeMode(l2Mode);
    
    // Parse L2 chain ID
    uint64_t l2ChainId = gArgs.GetArg("-l2chainid", DEFAULT_L2_CHAIN_ID_VALUE);
    if (l2ChainId == 0) {
        LogPrintf("L2: Invalid -l2chainid value 0, using default\n");
        l2ChainId = DEFAULT_L2_CHAIN_ID_VALUE;
    }
    SetL2ChainId(l2ChainId);
    
    // Select L2 params based on network
    SelectL2Params(ChainNameFromCommandLine());
    
    // Log configuration
    const char* modeStr = "unknown";
    switch (l2Mode) {
        case L2NodeMode::DISABLED:    modeStr = "disabled"; break;
        case L2NodeMode::LIGHT_CLIENT: modeStr = "light client"; break;
        case L2NodeMode::FULL_NODE:   modeStr = "full node"; break;
    }
    
    LogPrintf("L2: Initialized - enabled=%d, mode=%s, chainid=%lu\n", 
              l2Enabled, modeStr, l2ChainId);
    
    return true;
}

bool StartL2()
{
    if (!IsL2Enabled()) {
        LogPrintf("L2: Not starting (disabled)\n");
        return true;
    }
    
    LogPrintf("L2: Starting subsystem...\n");
    
    // Initialize the leader election engine so l2_getleader and the sequencer
    // consensus paths have a valid global instance.
    if (!IsLeaderElectionInitialized()) {
        InitLeaderElection(GetL2ChainId());
    }

    // Initialize the sequencer consensus engine so L2VOTE messages are
    // processed and multi-sequencer block finalization can operate.
    if (!IsSequencerConsensusInitialized()) {
        InitSequencerConsensus(GetL2ChainId());
    }
    
    // Note: the burn-and-mint runtime (state manager, burn registry and token
    // minter) is provided by the shared singletons in l2_globals.* and is
    // created lazily on first use. Burns are detected and minted from
    // ConnectBlock via l2::ProcessConnectedBlockForBurns().
    
    const L2Params& params = GetL2Params();
    LogPrintf("L2: Using parameters - minSequencerStake=%s, challengePeriod=%lu seconds\n",
              FormatMoney(params.nMinSequencerStake), params.nStandardChallengePeriod);
    
    LogPrintf("L2: Subsystem started successfully\n");
    return true;
}

void StopL2()
{
    if (!IsL2Enabled()) {
        return;
    }
    
    LogPrintf("L2: Stopping subsystem...\n");
    
    // Stop the sequencer block producer thread (safe if never started).
    StopL2BlockProducer();
    
    LogPrintf("L2: Subsystem stopped\n");
}

void InterruptL2()
{
    if (!IsL2Enabled()) {
        return;
    }
    
    LogPrintf("L2: Interrupting subsystem...\n");
    
    // Stop the sequencer block producer before chain state is torn down.
    StopL2BlockProducer();
}

} // namespace l2
