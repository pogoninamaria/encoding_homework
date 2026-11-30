#include "rc5.h"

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
}

std::vector<Byte> RC5::Encrypt(const std::vector<Byte>& plaintext) {
    return plaintext;
}

std::vector<Byte> RC5::Decrypt(const std::vector<Byte>& ciphertext) {
    return ciphertext;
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
    return rc5.Encrypt(data); 
}

std::vector<Byte> rc5_decrypt(std::vector<Byte> data) {
    RC5& rc5 = get_rc5_instance();
    return rc5.Decrypt(data); 
}

