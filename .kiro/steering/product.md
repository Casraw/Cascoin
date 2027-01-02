---
inclusion: always
---

# Cascoin Core Product Overview

Cascoin is a cryptocurrency forked from Litecoin Cash, built on the Bitcoin/Litecoin codebase. It adds two main features on top of standard Bitcoin behavior: the Cascoin Virtual Machine (CVM) for smart contracts and a Web-of-Trust (WoT) reputation system. Treat everything not covered below as inherited Bitcoin Core behavior and follow upstream conventions for it.

## Core Features

### Cascoin Virtual Machine (CVM)
- Register-based VM for smart contracts with 40+ opcodes in 8 categories: stack, arithmetic, logical, comparison, control flow, storage, cryptographic, context.
- Gas-metered: max 1M gas per transaction, 10M gas per block (`src/cvm/vmstate.h`).
- Contract state is persisted in a separate LevelDB database (`src/cvm/cvmdb.*`).
- Contracts are deployed and called through OP_RETURN transactions, so old nodes see them as valid, unspendable outputs.
- EVM bytecode is also supported via evmone (`src/cvm/evm_engine.*`, `bytecode_detector.*`).

### Web-of-Trust Reputation
- Reputation is personalized: a score depends on the trust graph as seen from the querying address.
- Trust edges and votes are economically secured by bonds that can be slashed.
- Disputes are resolved by a DAO with stake-weighted voting.
- HAT v2 (Hybrid Adaptive Trust) combines behavior, WoT, economic, and temporal factors; wallet clustering provides Sybil resistance.

## Mining & Consensus

- **Multi-algorithm PoW**: SHA256d (Bitcoin ASIC-compatible), MinotaurX (YesPower-based, CPU-friendly), and Labyrinth (Hive) mining. Each algorithm has its own difficulty target.
- **Labyrinth mining (formerly Hive)**: miners burn CAS to create virtual miners that can win blocks without continuous hashing.
- **Block time**: 2.5 minutes, with LWMA-3 difficulty adjustment.
- **Hybrid consensus**: regular PoW blocks and Labyrinth blocks coexist on one chain.

### Labyrinth Terminology
The old "bee/honey/hive" names were renamed to "mouse (plural mice)/cheese/labyrinth" in code, RPCs, options and file names (e.g. `mousenft.cpp`, `CheckLabyrinthProof`, `mouseLifespanBlocks`, `getmousecost`, `getlabyrinthinfo`, `-labyrinthcheckthreads`).
- Use the new names for all new code and text. Don't reintroduce bee/honey/hive identifiers.
- "BCT" stays as the abbreviation (now "Mouse Creation Transaction").
- Old names remain in historical release notes; leave those unchanged.
- Do not rename existing identifiers or RPCs without being asked. Keep RPC names stable for backward compatibility. Use "mice" in new user-facing text.

## Product Principles

- **Soft forks only**: new consensus features activate by block height (`consensus.*ActivationHeight` in `chainparams.cpp`) and must not split the chain for old nodes. CVM activates at height 220,000 on mainnet, 500 on testnet, and 0 on regtest.
- **Backward compatibility**: old nodes must keep validating the chain without upgrading. Encode new data in OP_RETURN outputs or witness versions that old nodes treat as valid.
- **Gate new rules**: enforce every new consensus rule only at or above its activation height, and set a height for mainnet, testnet, and regtest.
- **Economic security**: bond-and-slash is the default defense against spam and malicious behavior in reputation features.

## Target Use Cases

- Decentralized marketplaces with reputation-based seller scoring
- DeFi credit scoring based on on-chain reputation
- DAO governance with Sybil-resistant voting
- Content curation platforms
- Decentralized identity verification
