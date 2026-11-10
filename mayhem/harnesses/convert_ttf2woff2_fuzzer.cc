#include <stddef.h>
#include <stdint.h>

#include <string>

#include <woff2/encode.h>

// TTF -> WOFF2 through the public encoder, the same call sequence as woff2_compress.
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  woff2::WOFF2Params params;
  params.brotli_quality = 1;
  size_t out_len = woff2::MaxWOFF2CompressedSize(data, size);
  std::string out(out_len, 0);
  woff2::ConvertTTFToWOFF2(data, size, reinterpret_cast<uint8_t*>(&out[0]),
                           &out_len, params);
  return 0;
}
