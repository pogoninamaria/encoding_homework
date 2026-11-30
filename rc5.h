#pragma once
#include <vector>
#include <cstdint>
#include "Participants.h" 

class RC5 {
private:
    std::vector<uint32_t> S;
    
public:
    RC5();
    void KeyExpansion(const std::vector<Byte>& key);
    std::vector<Byte> Encrypt(const std::vector<Byte>& plaintext);
    std::vector<Byte> Decrypt(const std::vector<Byte>& ciphertext);
};

std::vector<Byte> rc5_encrypt(std::vector<Byte> data);
std::vector<Byte> rc5_decrypt(std::vector<Byte> data);

