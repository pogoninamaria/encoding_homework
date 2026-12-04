#pragma once
#include <vector>
#include "Participants.h"

// --- RC5 ---
std::vector<Byte> GenerateBestDataRC5(int size);
std::vector<Byte> GenerateNormalDataRC5(int size);
std::vector<Byte> GenerateWorstDataRC5(int size);

inline std::vector<Byte> GenerateBestDataRC5(int size) {
    return std::vector<Byte>(size, 0); 
}

inline std::vector<Byte> GenerateNormalDataRC5(int size) {
    std::vector<Byte> data(size);
    for (int i = 0; i < size; i++) {
        data[i] = static_cast<Byte>(i % 256);
    }
    return data;
}

inline std::vector<Byte> GenerateWorstDataRC5(int size) {
    std::vector<Byte> data(size);
    for (int i = 0; i < size; i++) {
        data[i] = (i % 2 == 0) ? 0x00 : 0xFF;
    }
    return data;
}
