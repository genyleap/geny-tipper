module;

#include <zlib.h>
#include <string>

export module my_zlib;

export namespace my_zlib {
    std::string compress_string(const std::string& input) {
        z_stream zs;
        zs.zalloc = Z_NULL;
        zs.zfree = Z_NULL;
        zs.opaque = Z_NULL;

        if (deflateInit(&zs, Z_DEFAULT_COMPRESSION) != Z_OK) {
            return "";
        }

        zs.avail_in = input.size();
        zs.next_in = (Bytef*)input.data();

        std::string output;
        char outbuffer[32768];
        do {
            zs.avail_out = sizeof(outbuffer);
            zs.next_out = (Bytef*)outbuffer;
            deflate(&zs, Z_FINISH);
            output.append(outbuffer, sizeof(outbuffer) - zs.avail_out);
        } while (zs.avail_out == 0);

        deflateEnd(&zs);
        return output;
    }
}