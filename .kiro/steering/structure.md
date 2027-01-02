---
inclusion: always
---

# Cascoin Core Project Structure

Cascoin keeps the Bitcoin Core / Litecoin Cash layout. Inherited code lives where upstream puts it. Most Cascoin-specific code sits in its own subdirectories (`src/cvm/`, `src/l2/`) or in a few top-level `src/` files. Find the existing home for a change before creating files.

## Root Directory

- `configure.ac`, `Makefile.am`, `autogen.sh`, `build-aux/`: Autotools build.
- `depends/`: Cross-compilation and static dependency builds.
- `contrib/`: Build scripts, packaging, dev tools (`contrib/valgrind.supp`).
- `share/`: Icons and setup scripts.
- `doc/`: Build guides, developer notes, release notes. Feature docs go in `doc/cvm/`, `doc/wot/`, `doc/l2/`, `doc/quantum/`, release notes in `doc/release-notes/`.
- `CASCOIN_WHITEPAPER.md`, `WEB_OF_TRUST.md`, `CONTRIBUTING.md`, `README.md`, `COPYING` (MIT).

## Source Layout (`src/`)

### Inherited Bitcoin core
- Validation and chain: `validation.*`, `chain.*`, `chainparams.*`, `consensus/`, `primitives/`, `script/`, `policy/`, `txmempool.*`, `miner.*`.
- P2P: `net.*`, `net_processing.*`, `addrman.*`, `protocol.*`.
- Storage: `txdb.*`, `dbwrapper.*`, `coins.*`.
- Keys and crypto: `key.*`, `pubkey.*`, `keystore.*`, `hash.*`, `crypto/`.
- Embedded libraries: `leveldb/`, `univalue/`, `secp256k1/` (submodule). Do not modify them unless asked.
- Platform helpers: `support/`, `compat/`.
- Entry points: `bitcoind.cpp`, `bitcoin-cli.cpp`, `bitcoin-tx.cpp`. They build `cascoind`, `cascoin-cli` and `cascoin-tx`.

### Cascoin-specific code
- `cvm/`: Cascoin Virtual Machine, Web-of-Trust, HAT v2, and their security and consensus layers. Key files:
  - VM: `cvm.*` (engine), `opcodes.h`, `vmstate.h` (state and gas limits), `enhanced_vm.*`.
  - EVM: `evm_engine.*`, `evmc_host.*`, `bytecode_detector.*`.
  - Storage: `cvmdb.*` (contract LevelDB), `enhanced_storage.*`, `receipt.h`.
  - Soft fork and activation: `softfork.*` (OP_RETURN format, `ParseCVMOpReturn`, `IsCVMSoftForkActive`), `activation.*`, `backward_compat.*`.
  - Block integration: `blockprocessor.*`, `block_validator.*`, `consensus_validator.*`, `txbuilder.h`.
  - Reputation and WoT: `reputation.*`, `trustgraph.*`, `trustpropagator.*`, `trustnodeid.*`, `trust_context.*`.
  - HAT v2 and Sybil resistance: `behaviormetrics.*`, `graphanalysis.*`, `securehat.*`, `hat_consensus.*`, `walletcluster.*`, `vote_manipulation_detector.*`.
  - Gas economics: `fee_calculator.*`, `sustainable_gas.*`, `gas_subsidy.*`, `gas_allowance.*`.
- `l2/`: Layer-2 system (sequencers, burn-and-mint, fraud proofs, bridge, L2 tokens).
- Labyrinth (formerly Hive): `pow.*` (SHA256d, MinotaurX, Labyrinth, LWMA-3), `bctdb.*` (Mouse Creation Transaction records), `mousenft.*` (mice NFTs), `primitives/block.h` (PoW type detection).
- `crypto/minotaurx/`: MinotaurX hash with the YesPower backend.
- Quantum: `crypto/quantum/falcon.*` (FALCON-512), `address_quantum.*`, `quantum_registry.*`.
- `rialto.*`: Rialto end-to-end encrypted chat. It is a messaging feature, not mining.

### RPC and HTTP
- `rpc/`: JSON-RPC handlers. Cascoin adds `cvm.cpp`, `l2.cpp`, `l2_burn.cpp` and `quantum.cpp`. Labyrinth RPCs are in `rpc/mining.cpp`. `cvm/security_rpc.*` and `cvm/evm_rpc.*` add more commands.
- Register new RPC groups in `rpc/register.h` (`Register*RPCCommands`).
- `httprpc.*`, `httpserver.*`: HTTP transport.
- `httpserver/`: Web dashboards (`cvmdashboard*`, `l2_dashboard*`, `l2_websocket.*`). The HTML is embedded in `*_html.h` headers.

### Wallet and GUI
- `wallet/`: Wallet, built with `--enable-wallet`.
- `qt/`: Qt6 GUI, built with `--with-gui=qt6`. The Labyrinth UI is `labyrinthdialog.*` and `labyrinthtablemodel.*`. NFTs are in `mousenftpage.*` and `mousenfttablemodel.*`, L2 is in `l2page.*`.

## Build System Rules

- Register every new source or header in the right automake file, or it won't compile or link:
  - Core and server code: `src/Makefile.am` (for example `cvm/cvm.h`, `l2/l2_common.h`).
  - Unit tests: `src/Makefile.test.include`.
  - Qt: `src/Makefile.qt.include`. Qt tests: `src/Makefile.qttest.include`.
  - Benchmarks: `src/Makefile.bench.include`.
- The tree is built in place. `*.o`, `moc_*.cpp`, `libbitcoin_*.a`, `src/obj/` and `src/obj-test/` are build output. Never edit or commit them, and ignore them when searching code.
- Build outputs: `src/cascoind`, `src/cascoin-cli`, `src/cascoin-tx`, `src/qt/cascoin-qt`, `src/test/test_cascoin`, plus the `src/libbitcoin_*.a` libraries and `libbitcoinconsensus.la`.

## Tests

- Unit tests: `src/test/*_tests.cpp` (Boost.Test). Use the existing prefix for the area: `cvm_*`, `l2_*`, `quantum_*`, `trustnodeid_*`, `bctdb_tests`. Run one suite with `src/test/test_cascoin --run_test=<suite>`, or all of them with `make check`.
- Functional tests: `test/functional/*.py` (for example `feature_cvm_*.py`, `feature_l2*.py`, `feature_trust_activation.py`). Run them with `test/functional/test_runner.py <script>`.
- Test utilities and data: `test/util/`.

## Naming Conventions

- Executables and user-facing names use the `cascoin` prefix (`cascoind`, `cascoin-cli`, `cascoin-qt`).
- Internal code keeps the `bitcoin` naming (`libbitcoin_*`, `test_bitcoin.cpp`, `bitcoingui.*`, include guards). Do not rename it.
- File names are lowercase, either run together or with underscores (`trustgraph.cpp`, `trust_context.cpp`). Match the naming style of nearby files. Classes use PascalCase. Inherited code uses the Bitcoin `C` prefix (`CBlock`), and newer Cascoin code often drops it (`CVMDatabase`, `TrustGraph`).
- Mark Cascoin changes inside inherited Bitcoin files with a `// Cascoin:` comment, as the existing code does.
- Labyrinth code uses "mouse/cheese/labyrinth" identifiers (see the product steering file).

## Key Integration Points

### CVM and soft-fork handling
- CVM data travels in OP_RETURN outputs of the form `OP_RETURN <CVM_MAGIC "CVM1"> <OpType> <Data>` (`cvm/softfork.h`). Old nodes see these as valid, unspendable outputs.
- `validation.cpp` calls the CVM only behind `CVM::IsCVMSoftForkActive(height, consensus)`. `validation.cpp` also detects `L2BURN` OP_RETURN outputs.
- Activation heights are fields in `Consensus::Params` (`consensus/params.h`: `cvmActivationHeight`, `cvmOpcodeV2ActivationHeight`, `l2ActivationHeight`, `quantumActivationHeight`, and others). Each one is set per network in `chainparams.cpp`. Add new consensus rules the same way: a new params field, a height for all three networks, and a height check at every enforcement site.
- Contract addresses derive from the deployer and its nonce. Execution is gas-metered, and receipts and events are stored per transaction.

### Web-of-Trust
- The trust graph holds bonded edges. Reputation is personalized through path-finding from the querying address.
- Bonds can be slashed. DAO disputes are settled by stake-weighted votes.

### Database keys
- `cvmdb.h` uses single-character prefixes for contract data: `C` code, `S` storage, `N` nonce, `B` balance, `L` contract list, `R` receipt, `X` block receipts, `T` contract receipts, `U`/`u` undo journal, `V`/`E` validator records.
- Trust data (`trustgraph.cpp`) uses string prefixes: `trust_<from>_<to>`, the reverse index `trust_in_<to>_<from>`, `trust_prop_*`, `vote_<txhash>`, `dispute_<id>` and `dispute_by_vote_*`.
- Reuse these prefixes, and don't let a new key collide with an existing one. Changing a key format requires a migration (see `trustnodeid_*` migration tests for precedent).
