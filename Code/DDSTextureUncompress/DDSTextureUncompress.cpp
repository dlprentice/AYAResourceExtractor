#using <mscorlib.dll>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <limits>
#include <vector>

#include "DDSreader.h"

using namespace System;

namespace
{
    struct ImageGuard
    {
        Image* ptr;

        explicit ImageGuard(Image* image) : ptr(image) {}
        ~ImageGuard()
        {
            delete ptr;
        }

        ImageGuard(const ImageGuard&) = delete;
        ImageGuard& operator=(const ImageGuard&) = delete;
    };
}

//
// CLR C++ wrapper class to uncompress a DDS texture
//
public ref class DDSTextureUncompress
{
private:

public:

    int Uncompress(array<Byte>^ input, int length, array<Byte>^ output, int% width, int% height)
    {
        if (input == nullptr || output == nullptr || length <= 0 || length > input->Length)
        {
            width = 0;
            height = 0;
            return 0;
        }

        const std::size_t inputBytes = static_cast<std::size_t>(length);
        std::vector<uint8_t> newdata(inputBytes);
        {
            cli::pin_ptr<Byte> pinnedInput = &input[0];
            const Byte* src = pinnedInput;
            std::memcpy(newdata.data(), src, inputBytes);
        }

        ImageGuard imageGuard(read_dds(newdata));
        Image* image = imageGuard.ptr;
        if (image == nullptr || image->data.empty() || image->width <= 0 || image->height <= 0)
        {
            width = 0;
            height = 0;
            return 0;
        }

        const std::size_t w = static_cast<std::size_t>(image->width);
        const std::size_t h = static_cast<std::size_t>(image->height);
        const std::size_t maxPixels = static_cast<std::size_t>((std::numeric_limits<int>::max)()) / 4;
        if (w > maxPixels || h > maxPixels / w)
        {
            width = 0;
            height = 0;
            return 0;
        }

        const std::size_t pixelBytes = w * h * 4;
        if (image->data.size() < pixelBytes)
        {
            width = 0;
            height = 0;
            return 0;
        }

        if (output->Length < 0 || static_cast<std::size_t>(output->Length) < pixelBytes)
        {
            width = image->width;
            height = image->height;
            return 0;
        }

        {
            cli::pin_ptr<Byte> pinnedOutput = &output[0];
            Byte* dst = pinnedOutput;
            std::memcpy(dst, image->data.data(), pixelBytes);
        }

        width = image->width;
        height = image->height;

        return 1;
    }

};
