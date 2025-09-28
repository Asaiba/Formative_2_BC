### Question One

## Task1: UTXO

UTXO Simulation in C
--------------------

This program simulates a simplified UTXO (Unspent Transaction Output) model
similar to Bitcoin's transaction mechanism.

How it works:
-------------
1. The program maintains a global list of UTXOs, each containing:
   - A unique ID
   - Receiver's address
   - Amount
   - Spent status (to prevent double-spending)

2. A transaction:
   - Collects UTXOs from the sender until the transaction amount is covered.
   - Creates a new UTXO for the receiver.
   - Returns any change to the sender as a new UTXO.
   - Marks the used UTXOs as spent.

3. The updated list of unspent UTXOs is displayed after each transaction.

COMPILATION:
------------
    gcc utxo_simulation.c -o ut -lcrypto

Run:
----------
    ./ut


## Task2: Account Balance

Account/Balance Model Simulation in C
-------------------------------------

This program simulates a simplified account/balance-based transaction model, 
similar to how Ethereum manages account balances.

FEATURES:
- Each account stores a name and a balance.
- Users can transfer funds between accounts if they have enough balance.
- Transactions automatically deduct from the sender and add to the receiver.
- Prints the updated list of balances after each transaction.

HOW IT WORKS:
1. Accounts are created with initial balances (Alice: 100, Bob: 50, Charlie: 200).
2. transferFunds(sender, receiver, amount) checks:
   - If both accounts exist.
   - If the sender has enough balance.
3. If valid, it updates both accounts’ balances.
4. After each transaction, all balances are displayed.

COMPILATION:
------------
    gcc account_model_simulation.c -o abs -lcrypto

Run:
----------
    ./abs


### Question Two

What the code does:
- Defines Block struct with index, timestamp, simplified transactions (strings),
  prev_hash, nonce, and computed hash.
- Uses OpenSSL's SHA-256 to compute block hashes.
- Implements proof-of-work: repeatedly increments nonce until the block hash
  has the required number of leading hex '0' characters.
- The simulation_demo() function:
    * Creates a genesis block.
    * Mines 3 blocks, each with different difficulty levels (3,4,5 leading hex zeros).
    * For each mined block, prints nonce, number of attempts, elapsed time, and hash prefix.
    * Validates the integrity of the blockchain (prev_hash linking and recomputed hashes).

Important details:
- Difficulty is measured by leading '0' characters in the hexadecimal hash string.
  Each hex char corresponds to 4 bits. So difficulty=1 ~ 4 leading zero bits,
  difficulty=2 ~ 8 leading zero bits, etc.
- The code measures and prints the time taken and attempts required for mining each block.
- For higher difficulty values, mining time grows exponentially (on average).

Deliverables you can produce from this:
- Source code (blockchain_mining.c).
- Compile & run demo for different difficulties; capture terminal output for the report.
- Record a screen capture video walking through the C file line-by-line and showing compile/run output.
- In the report:
   * Show nonce and full hash for each mined block, attempts, and elapsed time.
   * Discuss how increasing difficulty affects attempts/time (empirical data from runs).
   * Mention optimizations or limitations (single-threaded, deterministic nonce, CPU-bound).


COMPILATION:
------------
    gcc mining_sim.c -o ms -lcrypto -Wno_deprecated-declaration

Run:
----------
    ./ms

    
