#include <iostream>
#include "mmdeviceapi.h"
#include "endpointvolume.h"
#include "functiondiscoverykeys.h"

int PrintDeviceName(IMMDevice* poDevice_p)
{
    if (!poDevice_p)
    {
        return E_POINTER;
    }
    HRESULT lResult = S_OK;
    IPropertyStore* pProps = nullptr;
    lResult = poDevice_p->OpenPropertyStore(STGM_READ, &pProps);
    PROPVARIANT oVarName;
    PropVariantInit(&oVarName);
    lResult = pProps->GetValue(PKEY_Device_FriendlyName, &oVarName);
    if (oVarName.vt != VT_EMPTY)
    {
        std::wcout << oVarName.pwszVal << std::endl;
    }
    PropVariantClear(&oVarName);
    return lResult;
}

int main(int argc, char** argv)
{
    HRESULT lResult = S_OK;
    if (argc < 2)
    {   
        std::cout << "Usage:\n\tmute 0\t\t- unnmute\n\tmute 1\t\t- mute" << std::endl;
        return lResult;
    }
    if (strnlen(argv[1], 2) > 1 || argv[1][0] < '0' || argv[1][0] > '1')
    {
        std::cout << "Bad argument, see usage" << std::endl;
        return lResult;
    }
    
    bool bState = strncmp(argv[1], "0", 1);
    const CLSID CLSID_MMDeviceEnumerator = __uuidof(MMDeviceEnumerator);
    const IID IID_IMMDeviceEnumerator = __uuidof(IMMDeviceEnumerator);
    const IID IID_IAudioEndpointVolume = __uuidof(IAudioEndpointVolume);

    IMMDeviceEnumerator* pEnumerator = nullptr;
    IMMDevice* pDevice = nullptr;
    IAudioEndpointVolume* pVol = nullptr;

    lResult = CoInitialize(nullptr);
    lResult = CoCreateInstance(CLSID_MMDeviceEnumerator, nullptr, CLSCTX_ALL, IID_IMMDeviceEnumerator, reinterpret_cast<void**>(&pEnumerator));
    lResult = pEnumerator->GetDefaultAudioEndpoint(EDataFlow::eRender, ERole::eMultimedia, &pDevice);
    lResult = pDevice->Activate(IID_IAudioEndpointVolume, CLSCTX_ALL, nullptr, reinterpret_cast<void**>(&pVol));
    lResult = pVol->SetMute(bState , nullptr);

    // PrintDeviceName(pDevice);

    pVol->Release();
    pDevice->Release();
    pEnumerator->Release();

    pVol = nullptr;
    pDevice = nullptr;
    pEnumerator = nullptr;

    CoUninitialize();

    return lResult;
}
