#pragma once

#include <windows.h>
#include <dxcapi.h>
#include <wrl.h>
#include <format>
#include <limits>
#include "Logger.h"

namespace ShaderSource {

    // Shader source and includes are UTF-8, with or without a BOM. Never use ACP.
    inline HRESULT LoadUtf8(IDxcUtils* utils, LPCWSTR fileName, IDxcBlobEncoding** result) {
        if (result == nullptr) {
            return E_POINTER;
        }
        *result = nullptr;
        if (utils == nullptr || fileName == nullptr) {
            return E_INVALIDARG;
        }

        Microsoft::WRL::ComPtr<IDxcBlobEncoding> source;
        // Read raw bytes first; attach the encoding after validation.
        HRESULT hr = utils->LoadFile(fileName, nullptr, &source);
        if (FAILED(hr)) {
            Logger::Log(std::format(L"Shader source read failed: {} (HRESULT=0x{:08X})\n",
                fileName, static_cast<unsigned long>(hr)));
            return hr;
        }

        const SIZE_T size = source->GetBufferSize();
        if (size > static_cast<SIZE_T>((std::numeric_limits<int>::max)())) {
            Logger::Log(std::format(L"Shader source is too large: {}\n", fileName));
            return HRESULT_FROM_WIN32(ERROR_FILE_TOO_LARGE);
        }
        if (size != 0 && MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
            static_cast<const char*>(source->GetBufferPointer()), static_cast<int>(size), nullptr, 0) == 0) {
            hr = HRESULT_FROM_WIN32(GetLastError());
            Logger::Log(std::format(L"Shader source is not valid UTF-8: {} (HRESULT=0x{:08X}). Save as UTF-8.\n",
                fileName, static_cast<unsigned long>(hr)));
            return hr;
        }

        return utils->CreateBlob(source->GetBufferPointer(), static_cast<UINT32>(size), DXC_CP_UTF8, result);
    }

    class Utf8IncludeHandler final : public Microsoft::WRL::RuntimeClass<
        Microsoft::WRL::RuntimeClassFlags<Microsoft::WRL::ClassicCom>, IDxcIncludeHandler> {
    public:
        explicit Utf8IncludeHandler(IDxcUtils* utils) : utils_(utils) {}

        HRESULT STDMETHODCALLTYPE LoadSource(LPCWSTR fileName, IDxcBlob** includeSource) override {
            if (includeSource == nullptr) {
                return E_POINTER;
            }
            *includeSource = nullptr;
            Microsoft::WRL::ComPtr<IDxcBlobEncoding> source;
            HRESULT hr = LoadUtf8(utils_.Get(), fileName, &source);
            if (FAILED(hr)) {
                return hr;
            }
            return source.CopyTo(includeSource);
        }

    private:
        Microsoft::WRL::ComPtr<IDxcUtils> utils_;
    };

} // namespace ShaderSource
