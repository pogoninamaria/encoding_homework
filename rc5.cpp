#include "rc5.h"
#include <algorithm>

word32 rotl(word32 val, int shift) {
    shift &= 31;
    if (shift == 0) return val;
    return (val << shift) | (val >> (32 - shift));
}

word32 rotr(word32 val, int shift) {
    shift &= 31;
    if (shift == 0) return val;
    return (val >> shift) | (val << (32 - shift));
}

RC5::RC5() {
    S.resize(T, 0); 
}

void RC5::KeyExpansion(const std::vector<Byte>& key) {
    std::vector<word32> L(C, 0);

    for (size_t i = 0; i < key.size(); i++) {
        L[i / 4] |= (static_cast<word32>(key[i]) << (8 * (i % 4)));
    }

    S[0] = P32;
    for (int i = 1; i < T; i++) {
        S[i] = S[i - 1] + Q32; 
    }

    int i = 0, j = 0;
    word32 A = 0, B = 0;
    
    int n = std::max(T, C); 
    
    for (int k = 0; k < 3 * n; k++) {
        A = S[i] = rotl(S[i] + A + B, 3);
        B = L[j] = rotl(L[j] + A + B, A + B);
        i = (i + 1) % T;
        j = (j + 1) % C;
    }
}

std::vector<Byte> RC5::Encrypt(const std::vector<Byte>& plaintext) {
    word32 A = 0;
    word32 B = 0;
    
    for (int i = 0; i < 4; i++) {
        A |= (static_cast<word32>(plaintext[i]) << (8 * i));
        B |= (static_cast<word32>(plaintext[i + 4]) << (8 * i));
    }

    A += S[0];
    B += S[1];

    for (int i = 1; i <= R; i++) {
        A = rotl(A ^ B, B) + S[2 * i];
        B = rotl(B ^ A, A) + S[2 * i + 1];
    }

    std::vector<Byte> ciphertext(8);
    for (int i = 0; i < 4; i++) {
        ciphertext[i] = (A >> (8 * i)) & 0xFF;
        ciphertext[i + 4] = (B >> (8 * i)) & 0xFF;
    }

    return ciphertext;
}

std::vector<Byte> RC5::Decrypt(const std::vector<Byte>& ciphertext) {
    word32 A = 0;
    word32 B = 0;
    
    for (int i = 0; i < 4; i++) {
        A |= (static_cast<word32>(ciphertext[i]) << (8 * i));
        B |= (static_cast<word32>(ciphertext[i + 4]) << (8 * i));
    }

    for (int i = R; i >= 1; i--) {
        B = rotr(B - S[2 * i + 1], A) ^ A;
        A = rotr(A - S[2 * i], B) ^ B;
    }

    B -= S[1];
    A -= S[0];

    std::vector<Byte> plaintext(8);
    for (int i = 0; i < 4; i++) {
        plaintext[i] = (A >> (8 * i)) & 0xFF;
        plaintext[i + 4] = (B >> (8 * i)) & 0xFF;
    }

    return plaintext;
}

static RC5& get_rc5_instance() {
    static RC5 instance;
    static bool initialized = false;
    
    if (!initialized) {
        std::vector<Byte> key_vector(KEY, KEY + KEY_LEN);
        instance.KeyExpansion(key_vector);
        initialized = true;
    }
    return instance;
}

std::vector<Byte> rc5_encrypt(std::vector<Byte> data) {
    RC5& rc5 = get_rc5_instance();
    std::vector<Byte> result;

    for (size_t i = 0; i < data.size(); i += BLOCK_SIZE) {
        if (i + BLOCK_SIZE <= data.size()) {
            std::vector<Byte> block(data.begin() + i, data.begin() + i + BLOCK_SIZE);
            std::vector<Byte> encrypted_block = rc5.Encrypt(block);
            result.insert(result.end(), encrypted_block.begin(), encrypted_block.end());
        }
    }
    return result;
}

std::vector<Byte> rc5_decrypt(std::vector<Byte> data) {
    RC5& rc5 = get_rc5_instance();
    std::vector<Byte> result;

    for (size_t i = 0; i < data.size(); i += BLOCK_SIZE) {
        if (i + BLOCK_SIZE <= data.size()) {
            std::vector<Byte> block(data.begin() + i, data.begin() + i + BLOCK_SIZE);
            std::vector<Byte> decrypted_block = rc5.Decrypt(block);
            result.insert(result.end(), decrypted_block.begin(), decrypted_block.end());
        }
    }
    return result;
}

std::vector<Byte> GenerateBestDataRC5(int size) {
    return std::vector<Byte>(size, 0); 
}

std::vector<Byte> GenerateNormalDataRC5(int size) {
    std::vector<Byte> data(size);
    for (int i = 0; i < size; i++) {
        data[i] = static_cast<Byte>(i % 256);
    }
    return data;
}

std::vector<Byte> GenerateWorstDataRC5(int size) {
    std::vector<Byte> data(size);
    for (int i = 0; i < size; i++) {
        data[i] = (i % 2 == 0) ? 0x00 : 0xFF;
    }
    return data;
}

