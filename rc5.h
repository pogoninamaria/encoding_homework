#pragma once
#include <vector>
#include <cstdint>
#include "Participants.h" 

const int W = 32;
const int R = 12;
const int B = 16;
const int C = (B +(W / 8) - 1) / (W / 8);
const int T = 2 * (R + 1);

const word32 P32 = 0xb7e15163;
const word32 Q32 = 0x9e3779b9;

class RC5 {
private:
    std::vector<word32> S;
    
public:
    RC5();
    void KeyExpansion(const std::vector<Byte>& key);
    void Encrypt(const std::vector<Byte>& plaintext, std::vector<Byte>& out_block);
    void Decrypt(const std::vector<Byte>& ciphertext, std::vector<Byte>& out_block);
};

std::vector<Byte> rc5_encrypt(std::vector<Byte> data);
std::vector<Byte> rc5_decrypt(std::vector<Byte> data);

