#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <openssl/sha.h>
#include <stdint.h>
#include <inttypes.h>
#include <sys/time.h>

#define MAX_TX 10
#define MAX_TX_LEN 128
#define MAX_HASH_STR (SHA256_DIGEST_LENGTH * 2 + 1)
#define MAX_BLOCK_STR 4096

typedef struct {
    int index;
    time_t timestamp;
    char transactions[MAX_TX][MAX_TX_LEN];
    int tx_count;
    char prev_hash[MAX_HASH_STR];
    unsigned long long nonce;
    char hash[MAX_HASH_STR];
} Block;

typedef struct {
    Block **blocks;
    size_t count;
    size_t capacity;
} Blockchain;

/* Convert sha256 bytes to hex string */
void sha256_to_hex(const unsigned char hash[], char out_hex[MAX_HASH_STR]) {
    for (int i = 0; i < SHA256_DIGEST_LENGTH; ++i) {
        sprintf(out_hex + (i * 2), "%02x", hash[i]);
    }
    out_hex[SHA256_DIGEST_LENGTH * 2] = '\0';
}

/* Compute SHA-256 of input string */
void compute_sha256_str(const char *str, char out_hex[MAX_HASH_STR]) {
    unsigned char hash[SHA256_DIGEST_LENGTH];
    SHA256_CTX sha256;
    SHA256_Init(&sha256);
    SHA256_Update(&sha256, str, strlen(str));
    SHA256_Final(hash, &sha256);
    sha256_to_hex(hash, out_hex);
}

/* Format time_t into human-readable string */
void format_time(time_t ts, char *out, size_t out_size) {
    struct tm *timeinfo = localtime(&ts);
    strftime(out, out_size, "%Y-%m-%d %H:%M:%S", timeinfo);
}

/* Build a textual representation of the block */
void block_to_string(const Block *b, char *out, size_t out_size) {
    char txs[MAX_BLOCK_STR] = "";
    for (int i = 0; i < b->tx_count; ++i) {
        strncat(txs, b->transactions[i], sizeof(txs) - strlen(txs) - 1);
        if (i < b->tx_count - 1) strncat(txs, ",", sizeof(txs) - strlen(txs) - 1);
    }
    snprintf(out, out_size, "%d|%ld|%s|%llu|%s",
            b->index, (long)b->timestamp, b->prev_hash, (unsigned long long)b->nonce, txs);
}

/* Blockchain creation */
Blockchain *blockchain_create(size_t initial_capacity) {
    Blockchain *bc = malloc(sizeof(Blockchain));
    if (!bc) { perror("malloc"); exit(1); }
    bc->blocks = calloc(initial_capacity, sizeof(Block *));
    bc->count = 0;
    bc->capacity = initial_capacity;
    return bc;
}

/* Append block */
void blockchain_append(Blockchain *bc, Block *b) {
    if (bc->count >= bc->capacity) {
        size_t newcap = bc->capacity * 2;
        bc->blocks = realloc(bc->blocks, newcap * sizeof(Block *));
        if (!bc->blocks) { perror("realloc"); exit(1); }
        bc->capacity = newcap;
    }
    bc->blocks[bc->count++] = b;
}

/* Genesis block */
Block *create_genesis_block() {
    Block *b = malloc(sizeof(Block));
    b->index = 0;
    b->timestamp = time(NULL);
    b->tx_count = 1;
    snprintf(b->transactions[0], MAX_TX_LEN, "genesis");
    strcpy(b->prev_hash, "0");
    b->nonce = 0;
    strcpy(b->hash, "0");
    return b;
}

/* Difficulty check */
int hash_meets_difficulty(const char hash_hex[MAX_HASH_STR], int difficulty) {
    for (int i = 0; i < difficulty; ++i) {
        if (hash_hex[i] != '0') return 0;
    }
    return 1;
}

/* Proof of Work */
unsigned long long proof_of_work(Block *block, int difficulty) {
    unsigned long long attempts = 0;
    char block_repr[MAX_BLOCK_STR];
    char hash_hex[MAX_HASH_STR];

    for (unsigned long long nonce = 0;; ++nonce) {
        block->nonce = nonce;
        block_to_string(block, block_repr, sizeof(block_repr));
        compute_sha256_str(block_repr, hash_hex);
        ++attempts;
        if (hash_meets_difficulty(hash_hex, difficulty)) {
            strcpy(block->hash, hash_hex);
            return attempts;
        }
    }
}

/* Mining result structure */
typedef struct {
    double elapsed_seconds;
    unsigned long long attempts;
} MiningResult;

/* Mine a block */
MiningResult mine_block(Block *block, int difficulty) {
    struct timeval t0, t1;
    gettimeofday(&t0, NULL);
    unsigned long long attempts = proof_of_work(block, difficulty);
    gettimeofday(&t1, NULL);

    double elapsed = (t1.tv_sec - t0.tv_sec) + (t1.tv_usec - t0.tv_usec) / 1e6;
    MiningResult res = { elapsed, attempts };
    return res;
}

/* Validate blockchain */
int validate_chain(const Blockchain *bc, int difficulty_check) {
    for (size_t i = 1; i < bc->count; ++i) {
        Block *prev = bc->blocks[i-1];
        Block *curr = bc->blocks[i];
        if (strcmp(curr->prev_hash, prev->hash) != 0) return 0;
        char repr[MAX_BLOCK_STR], recomputed[MAX_HASH_STR];
        block_to_string(curr, repr, sizeof(repr));
        compute_sha256_str(repr, recomputed);
        if (strcmp(recomputed, curr->hash) != 0) return 0;
        if (difficulty_check > 0 && !hash_meets_difficulty(curr->hash, difficulty_check)) return 0;
    }
    return 1;
}

/* Print block summary with human-readable timestamp */
void print_block(const Block *b) {
    char time_str[64];
    format_time(b->timestamp, time_str, sizeof(time_str));
    printf("Block %d | ts: %s | nonce: %llu | hash: %.16s... | prev: %.16s...\n",
        b->index, time_str, (unsigned long long)b->nonce, b->hash, b->prev_hash);
}

/* Simulation demo */
void simulation_demo() {
    printf("=== Blockchain Mining Simulation Demo ===\n");
    Blockchain *bc = blockchain_create(8);

    Block *gen = create_genesis_block();
    char gen_repr[MAX_BLOCK_STR];
    block_to_string(gen, gen_repr, sizeof(gen_repr));
    compute_sha256_str(gen_repr, gen->hash);
    blockchain_append(bc, gen);

    int difficulties[] = {2, 3, 4};
    int num_blocks = sizeof(difficulties) / sizeof(difficulties[0]);

    for (int i = 0; i < num_blocks; ++i) {
        int difficulty = difficulties[i];
        Block *b = malloc(sizeof(Block));
        b->index = (int)bc->count;
        b->timestamp = time(NULL);
        b->tx_count = 2;
        snprintf(b->transactions[0], MAX_TX_LEN, "Alice pays Bob %d", i+1);
        snprintf(b->transactions[1], MAX_TX_LEN, "Miner reward %d", i+1);
        strcpy(b->prev_hash, bc->blocks[bc->count - 1]->hash);
        b->nonce = 0;
        b->hash[0] = '\0';

        printf("\nMining block %d with difficulty %d...\n", b->index, difficulty);
        MiningResult r = mine_block(b, difficulty);
        blockchain_append(bc, b);

        printf("Mined block %d: nonce=%llu attempts=%" PRIu64 " time=%.4fs hash=%.16s...\n",
            b->index, (unsigned long long)b->nonce, (uint64_t)r.attempts, r.elapsed_seconds, b->hash);
    }

    printf("\nBlockchain summary:\n");
    for (size_t i = 0; i < bc->count; ++i) print_block(bc->blocks[i]);

    printf("\nValidating blockchain integrity... %s\n",
        validate_chain(bc, 0) ? "OK" : "FAILED");

    for (size_t i = 0; i < bc->count; ++i) free(bc->blocks[i]);
    free(bc->blocks);
    free(bc);
    printf("Demo finished.\n");
}

int main() {
    simulation_demo();
    return 0;
}
