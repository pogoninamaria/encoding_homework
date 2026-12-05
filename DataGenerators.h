#pragma once
#include <vector>
#include "Participants.h"

//Здесь описываем три вида входных данных (средние, лучшие и худшие), реализация будет в ваших cpp.(см. пример)
//size должен быть кратен 8

//Пример для Blowfish
//--------------------Blowfish (Фамилия)---------------------------
//std::vector<Byte> GenerateBestDataBlowfish(int size);
//std::vector<Byte> GenerateNormalDataBlowfish(int size);
//std::vector<Byte> GenerateWorstDataBlowfish(int size);

// IDEA: best — текст (64 KiB), normal — псевдослучайные (1 MiB), worst — нули (4 MiB).
// Категории различаются объёмом данных.
std::vector<Byte> GenerateBestDataIDEA(int size);
std::vector<Byte> GenerateNormalDataIDEA(int size);
std::vector<Byte> GenerateWorstDataIDEA(int size);
//--------------------Blowfish (Nikulshina)---------------------------
std::vector<Byte> GenerateBestDataBlowfish(int size);
std::vector<Byte> GenerateNormalDataBlowfish(int size);
std::vector<Byte> GenerateWorstDataBlowfish(int size);

//--------------------RC5 (Kiryukhina)---------------------------
std::vector<Byte> GenerateBestDataRC5(int size);
std::vector<Byte> GenerateNormalDataRC5(int size);
std::vector<Byte> GenerateWorstDataRC5(int size);