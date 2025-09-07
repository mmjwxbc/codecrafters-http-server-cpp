#include "utils.h"
#include <stdlib.h>
#include <cstring>

bool gzip_compress(const std::string& input, std::vector<unsigned char>& output){
    z_stream zs;
    memset(&zs, 0, sizeof(zs));

    if (deflateInit2(&zs, Z_DEFAULT_COMPRESSION, Z_DEFLATED, 31, 8, Z_DEFAULT_STRATEGY) != Z_OK) {
        return false;
    }

    zs.next_in = (Bytef*)input.data();
    zs.avail_in = input.size();

    int ret;
    char out_buffer[32768];

    do {
        zs.next_out = reinterpret_cast<Bytef*>(out_buffer);
        zs.avail_out = sizeof(out_buffer);

        ret = deflate(&zs, Z_FINISH);
        if (output.size() == 0) {
            output.reserve(zs.total_in);
        }

        output.insert(output.end(), out_buffer, out_buffer + sizeof(out_buffer) - zs.avail_out);
    } while (ret == Z_OK);

    deflateEnd(&zs);

    if (ret != Z_STREAM_END) {
        return false;
    }

    return true;
}