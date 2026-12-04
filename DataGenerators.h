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

//--------------------Blowfish (Nikulshina)---------------------------
std::vector<Byte> GenerateBestDataBlowfish(int size);
std::vector<Byte> GenerateNormalDataBlowfish(int size);
std::vector<Byte> GenerateWorstDataBlowfish(int size);
