## Cascoin Core v4.1.0 – Quantum-Resistant Cryptography

### Overview

Cascoin Core v4.1.0 introduces post-quantum cryptography (PQC) based on FALCON-512. This update protects against future quantum computer threats while remaining fully backward compatible with existing transactions.

### Highlights

- **FALCON-512 signatures**: NIST-standardized, lattice-based signature algorithm
- **New quantum addresses**: Bech32m-encoded addresses with their own HRP (casq/tcasq/rcasq)
- **Soft fork activation**: Witness version 2 for quantum transactions
- **Automatic migration**: RPC command for migrating legacy UTXOs
- **CVM integration**: Quantum signature verification in smart contracts
- **Public Key Registry**: Storage optimization for quantum transactions (~55% size reduction)

### Activation heights

| Network  | Activation height |
|----------|-------------------|
| Mainnet  | 350,000          |
| Testnet  | 5,680            |
| Regtest  | 1                |

### New address formats

**Quantum addresses (FALCON-512)**:
- Mainnet: `casq1...`
- Testnet: `tcasq1...`
- Regtest: `rcasq1...`

Quantum addresses use witness version 2 and are visually distinguishable from legacy addresses.

### New RPC commands

#### getnewaddress (extended)
After activation, quantum addresses are returned by default:
```bash
cascoin-cli getnewaddress "" "quantum"
```

#### getlegacyaddress
Still generates legacy addresses (ECDSA) for backward compatibility:
```bash
cascoin-cli getlegacyaddress
```

#### migrate_to_quantum
Migrates legacy UTXOs to a quantum address:
```bash
cascoin-cli migrate_to_quantum ["destination"] [include_all]
```

**Returns:**
```json
{
  "txid": "...",
  "destination": "casq1...",
  "amount": 100.00000000,
  "fee": 0.00001234,
  "utxos_migrated": 5
}
```

#### importquantumkey
Imports a quantum private key:
```bash
cascoin-cli importquantumkey "QKEY:<hex_privkey>:<hex_pubkey>" "label" false
```

### Quantum Public Key Registry RPC commands

The Public Key Registry enables compact quantum transactions by storing the 897-byte FALCON-512 public keys only once.

#### getquantumpubkey
Retrieves a registered public key by its SHA256 hash:
```bash
cascoin-cli getquantumpubkey "hash"
```

**Returns:**
```json
{
  "pubkey": "hex",
  "hash": "hex"
}
```

#### getquantumregistrystats
Shows Public Key Registry statistics:
```bash
cascoin-cli getquantumregistrystats
```

**Returns:**
```json
{
  "total_keys": 1234,
  "database_size": 1234567,
  "cache_hits": 5678,
  "cache_misses": 123
}
```

#### isquantumpubkeyregistered
Checks whether a public key hash is registered:
```bash
cascoin-cli isquantumpubkeyregistered "hash"
```

**Returns:** `true` or `false`

### Technical specifications

#### FALCON-512 Public Key Registry

The registry stores FALCON-512 public keys on-chain once and lets later transactions reference them by a 32-byte SHA256 hash.

**Transaction formats:**

| Type | Witness format | Size |
|-----|----------------|-------|
| Registration (0x51) | `[0x51][897-byte PubKey][Signatur]` | ~1598 bytes |
| Reference (0x52) | `[0x52][32-byte Hash][Signatur]` | ~733 bytes |

**Storage savings:** ~55% (from ~1563 to ~698 bytes after the initial registration)

**Performance:**
- LRU cache: 1000 entries for frequently used keys
- Cache lookup: <1ms
- Database lookup: <10ms

**Database:** LevelDB at `{datadir}/quantum_pubkeys`

#### Key sizes
| Type | Private key | Public key | Signature |
|-----|-----------------|------------------------|----------|
| ECDSA | 32 bytes | 33/65 bytes | 64-72 bytes |
| FALCON-512 | 1,281 bytes | 897 bytes | ~666 bytes (max 700) |

#### Security level
- FALCON-512 provides NIST Level 1 security (128-bit quantum security)
- Constant-time operations prevent timing attacks
- Canonical signature validation prevents malleability

#### Performance
- Signature generation: <10ms
- Signature verification: <2ms

### CVM smart contract integration

New opcodes for signature verification:

| Opcode | Gas cost | Description |
|--------|------------|--------------|
| `VERIFY_SIG` | 60-3000 | Automatic detection of the signature type |
| `VERIFY_SIG_ECDSA` (0x61) | 60 | Explicit ECDSA verification |
| `VERIFY_SIG_QUANTUM` (0x60) | 3000 | Explicit FALCON-512 verification |

The signature type is detected by its size:
- ≤72 bytes: ECDSA
- >100 bytes: FALCON-512

### New source files

- `src/address_quantum.h` - Quantum address encoding/decoding
- `src/address_quantum.cpp` - Implementation of the quantum address functions
- `src/crypto/falcon/` - FALCON-512 cryptography library
- `src/quantum_registry.h` - Public Key Registry header
- `src/quantum_registry.cpp` - Public Key Registry implementation
- `src/rpc/quantum.cpp` - Quantum registry RPC commands

### Changes to existing files

- `src/bech32.h/cpp` - Quantum HRP constants and Bech32m support
- `src/pubkey.h/cpp` - Quantum key support
- `src/key.h/cpp` - FALCON-512 private key operations
- `src/wallet/rpcwallet.cpp` - New RPC commands
- `src/chainparams.cpp` - Activation heights
- `src/validation.cpp` - Quantum witness parsing and registry integration
- `src/init.cpp` - Registry initialization and shutdown
- `src/rpc/register.h` - Quantum RPC registration

### Consensus changes (coordinated upgrade required)

#### CVM reputation-based fee check is no longer a block validity rule

`BlockValidator::VerifyReputationGasCosts` no longer decides whether a block
is valid. The reputation-based fee requirement is now mempool/relay policy
only.

The check derived the required fee from node-local, mutable state: the
sender's reputation score, the local network-load estimate, locally tracked
gas subsidies and price guarantees. Two honest nodes could therefore disagree
about the validity of the same block, and because CVM state is not committed
to the block, nothing would detect the divergence.

The CVM rules that remain consensus-enforced are the objective ones: a
contract transaction must declare a non-zero gas limit, the per-transaction
and per-block gas limits, the per-block gas subsidy maximum, and successful
persistence of contract state.

This is a consensus relaxation **without an activation height**: upgraded
nodes accept blocks that older nodes may reject. All nodes must upgrade
together. Testnet will be restarted for this release.

#### Witness v2 (quantum) inputs cost 1 sigop

From `quantumActivationHeight` (mainnet 350,000), every input that spends a
witness v2 output with a 32-byte program counts as 1 signature operation
towards the block sigop limit (`MAX_BLOCK_SIGOPS_COST`) and the standard
per-transaction limit, the same as a P2WPKH input. This applies to every
accepted witness form: the registry forms (marker `0x51` registration and
`0x52` reference) and the two-item `[signature, pubkey]` form. Previously
these inputs cost 0 sigops.

Below the activation height, and for witness v2 programs that are not 32
bytes, the cost stays 0. Those outputs are still treated as an unknown witness
version (anyone-can-spend), so the change is a soft fork that takes effect at
the existing quantum activation height. The mempool now counts these sigops
with the same quantum flag it uses for script verification, so mempool
entries, the block assembler and block validation agree on the cost.

### Upgrade notes

**Recommended for all users**:
- Quantum protection for future security
- Full backward compatibility with legacy addresses
- No immediate migration required

**Public Key Registry**:
- The first transaction from a quantum address registers the public key automatically
- Later transactions use compact 32-byte hash references
- If the database is corrupted: run `cascoind -rebuildquantumregistry` to rebuild it

**Wallet backup**:
After migrating to quantum addresses, create a new wallet backup:
```bash
cascoin-cli dumpwallet "wallet_backup.txt"
```

**Important**:
- Do NOT send to quantum addresses before activation
- Legacy addresses remain fully functional
- Hive mining automatically supports quantum keys after activation

### Documentation

- [Quantum Migration Guide](QUANTUM_MIGRATION_GUIDE.md) - Complete migration guide
- [CVM Developer Guide](CVM_DEVELOPER_GUIDE.md) - Smart contract integration

### Changelog

- [Feature][Crypto] FALCON-512 post-quantum signatures
- [Feature][Address] New quantum address formats (casq/tcasq/rcasq)
- [Feature][Registry] FALCON-512 Public Key Registry for storage optimization
- [Feature][RPC] `getnewaddress` with quantum support
- [Feature][RPC] `getlegacyaddress` for legacy addresses
- [Feature][RPC] `migrate_to_quantum` for UTXO migration
- [Feature][RPC] `importquantumkey` for key import
- [Feature][RPC] `getquantumpubkey` for registry lookups
- [Feature][RPC] `getquantumregistrystats` for registry statistics
- [Feature][RPC] `isquantumpubkeyregistered` for registration checks
- [Feature][CVM] `VERIFY_SIG_QUANTUM` opcode (0x60)
- [Feature][CVM] Automatic signature type detection
- [Feature][Wallet] Quantum keypool management
- [Enhancement][Bech32] Bech32m encoding for witness v2
- [Enhancement][Security] Constant-time operations
- [Enhancement][Security] Canonical signature validation
- [Enhancement][Performance] LRU cache for the Public Key Registry (1000 entries)
- [Enhancement][Recovery] `-rebuildquantumregistry` startup option
- [Consensus][CVM] Reputation-based fee check (`VerifyReputationGasCosts`) is relay policy only, no longer a block validity rule (coordinated upgrade, testnet restart)
- [Consensus][Quantum] Witness v2 inputs with a 32-byte program cost 1 sigop from `quantumActivationHeight`

### Credits

Thanks to everyone who contributed directly to this release:

- Casraw

