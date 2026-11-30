#include "rc5.h"

uint32_t rotl(uint32_t val, int shift) {
    return val; 
}

uint32_t rotr(uint32_t val, int shift) {
    return val;
}

RC5::RC5() {
    S.resize(26, 0); 
}

void RC5::KeyExpansion(const std::vector<Byte>& key) {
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

