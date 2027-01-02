---
inclusion: always
---

# Cascoin Core Technology Stack

## Language and Style

- C++17. `configure.ac` adds `-std=c++17`, which Qt6 requires. Don't use C++20 features.
- Format code with `clang-format` using `src/.clang-format`. Follow Bitcoin Core developer conventions for inherited code.
- Read consensus and VM values from their named constants or `Consensus::Params` fields. Don't hardcode the numbers listed in this file, because they differ per network and can change.
- Gas costs, gas limits, and Labyrinth parameters are consensus-critical. Change them only through a height-gated activation (see the product steering file).

## Core Technologies

| Area | Technology |
|---|---|
| Build | GNU Autotools (autoconf/automake) |
| Storage | LevelDB for chainstate, block index, and CVM contract state (`src/cvm/cvmdb.*`) |
| P2P networking | Bitcoin Core socket layer (`net.*`, `net_processing.*`) |
| HTTP/RPC server | libevent |
| Cryptography | secp256k1 for ECDSA, OpenSSL, liboqs for FALCON-512 post-quantum signatures |
| EVM support | EVMC (>= 10.0.0) and evmone (>= 0.10.0) |
| Serialization | Bitcoin-style serialization (`serialize.h`). Protocol Buffers are used only by the Qt GUI (BIP70 payment requests). |
| GUI | Qt6. Qt5 is deprecated, although `--with-gui` still accepts it. |

## Dependencies

- **Boost** (minimum 1.47.0): system, filesystem, program_options, thread, chrono.
- **Berkeley DB 4.8**: wallet storage. Pass `--with-incompatible-bdb` to build with a newer version.
- **libevent** (with `libevent_pthreads`): required for the HTTP/RPC server.
- **liboqs** (>= 0.10.0): post-quantum crypto. Optional; disable with `--disable-quantum`, which sets `ENABLE_QUANTUM` to 0.
- **EVMC/evmone**: EVM bytecode execution. Optional; disable with `--disable-evmc`.
- **ZMQ**: optional notifications (`--enable-zmq`).
- **miniupnpc**: optional UPnP support.
- **qrencode**: optional QR codes in the GUI (`--with-qrencode`).

Use system packages on Linux, Homebrew plus Xcode on macOS, and the `depends/` system for Windows (cross-compiled from Linux) and for reproducible or static builds.

## Build Commands

The tree is built in place (see the structure steering file for build outputs).

```bash
./autogen.sh

# Full build with GUI and wallet
./configure --with-gui=qt6 --enable-wallet --with-qrencode --enable-zmq
make -j$(nproc)

# Daemon only
./configure --with-gui=no --enable-wallet
make -j$(nproc)

# Debug build
./configure --enable-debug --with-gui=qt6
make -j$(nproc)

make clean
```

Key configure flags:

- `--enable-wallet` / `--disable-wallet`: wallet support
- `--with-gui=qt6|no`: GUI support
- `--enable-debug`: debug symbols and checks
- `--enable-tests` / `--disable-tests`: unit tests
- `--enable-zmq`: ZMQ notifications
- `--with-qrencode`: QR code support
- `--disable-quantum`: build without liboqs
- `--disable-evmc`: build without EVM support
- `--enable-reduce-exports`: smaller binaries

## Testing

The unit test binary is `src/test/test_cascoin`, not `test_bitcoin`. This is a common mistake because of the Bitcoin heritage.

```bash
# Unit tests (Boost.Test)
make check                                          # all suites
src/test/test_cascoin --run_test=quantum_tests      # one suite, faster than make check
src/test/test_cascoin --run_test=crypto_tests --log_level=all   # verbose output

# Functional tests (Python)
test/functional/test_runner.py                                  # all
test/functional/test_runner.py feature_cvm_integration.py       # one script
```

Prefer running the single relevant suite or script over the full test run.

## Development Tools

- **ccache**: detected automatically by `configure`.
- **lcov**: code coverage.
- **valgrind**: memory debugging with the suppression file `contrib/valgrind.supp`.

## CVM (Cascoin Virtual Machine)

Code lives in `src/cvm/`. It is a register-based VM with stack operations, soft-fork compatible through OP_RETURN transactions, and it stores contract state in LevelDB.

### Limits

Defined in `src/cvm/vmstate.h` (`MAX_CONTRACT_SIZE` is also in `src/cvm/cvm.h`):

| Constant | Value |
|---|---|
| `MAX_CODE_SIZE` / `MAX_CONTRACT_SIZE` | 24,576 bytes (24 KB) |
| `MAX_STACK_SIZE` | 1,024 elements |
| `MAX_GAS_PER_TX` | 1,000,000 |
| `MAX_GAS_PER_BLOCK` | 10,000,000 |

### Instruction set

The VM has 40+ opcodes in 8 categories, defined in `src/cvm/opcodes.h`:

- **Stack**: PUSH, POP, DUP, SWAP
- **Arithmetic**: ADD, SUB, MUL, DIV, MOD
- **Logical**: AND, OR, XOR, NOT
- **Comparison**: EQ, NE, LT, GT, LE, GE
- **Control flow**: JUMP, JUMPI, CALL, RETURN, STOP
- **Storage**: SLOAD, SSTORE (persistent contract storage)
- **Cryptographic**: SHA256, VERIFY_SIG, PUBKEY
- **Context**: ADDRESS, BALANCE, CALLER, CALLVALUE, TIMESTAMP, BLOCKHASH, BLOCKHEIGHT, GAS

### Gas costs

Defined in the `GasCost` struct in `src/cvm/opcodes.h`. Look costs up through `GetOpCodeGasCost()` instead of repeating the values.

| Operation | Gas |
|---|---|
| Base operations (`BASE` to `HIGH`) | 1-10 |
| `JUMP` / `JUMPI` | 8 / 10 |
| `SLOAD` (storage read) | 200 |
| `SSTORE` (storage write) | 5,000 |
| `BALANCE` | 400 |
| `LOG` | 375 |
| `CALL`, `EXTCODE` | 700 |
| `SHA256` | 60 |
| `VERIFY_SIG` | 60 for ECDSA, 3,000 for FALCON-512 (auto-detect defaults to 3,000) |

## Web-of-Trust System

- Trust graph of bonded relationships with personalized reputation.
- Path-finding with a maximum depth of 3-10.
- DAO dispute resolution with bond-and-slash economic security.
- HAT v2 (Hybrid Adaptive Trust) scoring.

## Cascoin RPC Commands

Most handlers are in `src/rpc/cvm.cpp`. Labyrinth and mining RPCs are in `src/rpc/mining.cpp`. When adding an RPC that takes non-string parameters, also register it in the `vRPCConvertParams` table in `src/rpc/client.cpp`.

| Category | Commands |
|---|---|
| CVM | `deploycontract` (prepare deployment), `callcontract` (prepare call), `getcontractinfo`, `sendcvmcontract` (broadcast deployment) |
| Reputation | `getreputation`, `votereputation` (off-chain), `sendcvmvote` (broadcast vote), `listreputations` |
| Web-of-Trust | `addtrust` (off-chain), `getweightedreputation` (via trust paths), `gettrustgraphstats`, `listtrustrelations`, `sendtrustrelation` (broadcast), `sendbondedvote` (broadcast bonded vote) |
| HAT v2 | `getbehaviormetrics`, `getgraphmetrics`, `getsecuretrust`, `gettrustbreakdown` |
| Wallet clustering | `buildwalletclusters`, `getwalletcluster`, `geteffectivetrust` (trust adjusted for clustering) |
| DAO | `createdispute` (challenge a bonded vote), `listdisputes`, `getdispute`, `votedispute` |
| Graph analysis | `detectclusters` (suspicious clusters in the trust graph) |

## Mining Algorithms

Block target spacing is 2.5 minutes (`nPowTargetSpacing`). Each algorithm keeps its own difficulty target.

### SHA256d

- Standard Bitcoin double-SHA256 proof of work, compatible with Bitcoin ASICs.
- Active post-fork for blocks with `nVersion >= 0x20000000`.

### MinotaurX

- CPU-friendly, ASIC-resistant hash built on a YesPower backend (`src/crypto/minotaurx/`).
- Selected through version bits in the block header.

### Labyrinth mining (formerly Hive)

- Miners burn CAS to create virtual miners called "mice" (formerly "bees"; see the product steering file).
- Mice mine blocks without continuous hashing power.
- Lifecycle parameters come from `Consensus::Params` in `src/chainparams.cpp`:
  - `mouseGestationBlocks`: 1,152 blocks (`48*24`) on mainnet, 40 on testnet.
  - `mouseLifespanBlocks`: 16,128 blocks (`48*24*14`) after maturation.
- `labyrinthNonceMarker` (192) identifies Labyrinth blocks.
- `labyrinthBlockSpacingTarget` is 2 (target: 1 in 2 blocks is a Labyrinth block). `labyrinthBlockSpacingTargetTypical` is 3 (observed: 1 in 3).

### Difficulty adjustment (`src/pow.cpp`)

- **LWMA-3** (modified Zawy LWMA, `GetNextWorkRequiredLWMA`): per-algorithm difficulty after MinotaurX activation.
- **Dark Gravity Wave v3** (`DarkGravityWave`): SHA256d blocks before MinotaurX. It skips Labyrinth blocks.
- **Labyrinth difficulty**: calculated separately by `GetNextLabyrinthWorkRequired`.

## Mining Configuration

| Option / RPC | Purpose | Default |
|---|---|---|
| `setlabyrinthparams` / `getlabyrinthparams` | Set or read Labyrinth mining tuning | |
| `-labyrinthcheckdelay=<ms>` | Delay between Labyrinth checks | 1 ms |
| `-labyrinthcheckthreads=<n>` | Threads for mouse checking (-1 = all cores, -2 = all but one) | -2 |
| `-labyrinthearlyout` | Abort a Labyrinth check early when a new block arrives | true |
| `-powalgo=sha256d\|minotaurx` | Default algorithm for `getblocktemplate` | `DEFAULT_POW_TYPE` |
| `getnetworkhashps` | Network hashrate per algorithm | |

Defaults are in `src/miner.h` (`DEFAULT_LABYRINTH_*`) and registered in `src/init.cpp`.
