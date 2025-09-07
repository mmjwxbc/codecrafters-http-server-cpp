#pragma once
#include <string>
#include <vector>
#include <zlib.h>

bool gzip_compress(const std::string& input, std::vector<unsigned char>& output);