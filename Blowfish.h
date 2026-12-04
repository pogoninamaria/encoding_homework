#pragma once
#include <vector>
#include <array>
#include <cstdint>
#include "Participants.h"

class Blowfish {
private:
	std::array<uint32_t, 18> P;
	std::array<std::array<uint32_t, 256>, 4> S;

	void initialize();
	void encrypt_block(uint32_t& L, uint32_t& R);
	void decrypt_block(uint32_t& L, uint32_t& R);
	inline uint32_t F(uint32_t x) const;

public:
	Blowfish();

	std::vector<Byte> encrypt(const std::vector<Byte>& data);
	std::vector<Byte> decrypt(const std::vector<Byte>& data);
};

std::vector<Byte> blowfish_encrypt(std::vector<Byte> data);
std::vector<Byte> blowfish_decrypt(std::vector<Byte> data);