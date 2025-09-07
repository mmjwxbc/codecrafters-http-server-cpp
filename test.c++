#include <string>
#include <vector>
#include <zlib.h>
#include <stdlib.h>
#include <cstring>
#include <iostream>
using namespace std;

bool gzip_compress(const std::string& input, std::vector<unsigned char>& output) {
    output.clear();

    z_stream zs;
    memset(&zs, 0, sizeof(zs));

    zs.next_in   = (Bytef*)input.data();
    zs.avail_in  = input.size();

    // windowBits = 16+15 表示生成 gzip 格式
    if (deflateInit2(&zs, Z_BEST_COMPRESSION, Z_DEFLATED, 16+15, 8, Z_DEFAULT_STRATEGY) != Z_OK) {
        return false;
    }

    int ret;
    char outbuf[1024];
    do {
        zs.next_out = reinterpret_cast<Bytef*>(outbuf);
        zs.avail_out = sizeof(outbuf);
        ret = deflate(&zs, Z_FINISH);
        size_t have = sizeof(outbuf) - zs.avail_out;
        output.insert(output.end(), (unsigned char*)outbuf, (unsigned char*)outbuf + have);
    } while (ret == Z_OK);

    deflateEnd(&zs);

    return (ret == Z_STREAM_END);
}

int main() {
    vector<unsigned char> output;
    gzip_compress("foo", output);

    cout << "Size: " << output.size() << endl;
    for (int i = 0; i < output.size(); i++) {
        printf("%02x ", output[i]);
    }
    printf("\n");
}
