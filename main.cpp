#include <iostream>
#include "mmdeviceapi.h"
#include "endpointvolume.h"
#include "functiondiscoverykeys.h"

int main(int argc, char** argv)
{
    HRESULT hr = 0;
    const char* unmute = "0";
    if (argc < 2)
    {   
        std::cout << "need an argument to set mute - 0 or 1\n";
        return 0;
    }
    
    bool bState = strncmp(argv[1], unmute, 1);
    const CLSID CLSID_MMDeviceEnumerator = __uuidof(MMDeviceEnumerator);
    const IID IID_IMMDeviceEnumerator = __uuidof(IMMDeviceEnumerator);
    const IID IID_IAudioEndpointVolume = __uuidof(IAudioEndpointVolume);

    IMMDeviceEnumerator* pEnumerator = nullptr;
    IMMDevice* pDevice = nullptr;
    IAudioEndpointVolume* pVol = nullptr;

    hr = CoInitialize(nullptr);
    hr = CoCreateInstance(CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, IID_IMMDeviceEnumerator, (void**)&pEnumerator);
    hr = pEnumerator->GetDefaultAudioEndpoint(EDataFlow::eRender, ERole::eMultimedia, &pDevice);
    hr = pDevice->Activate(IID_IAudioEndpointVolume, CLSCTX_ALL, NULL, (void**)&pVol);
    hr = pVol->SetMute(bState , NULL);

    // print endpoint's name
    // IPropertyStore *pProps = NULL;
    // hr = pDevice->OpenPropertyStore(STGM_READ, &pProps);
    // PROPVARIANT varName;
    // PropVariantInit(&varName);
    // hr = pProps->GetValue(PKEY_Device_FriendlyName, &varName);
    // if (varName.vt != VT_EMPTY)
    // {
    //     std::wcout << varName.pwszVal << std::endl;
    // }
    // PropVariantClear(&varName);

    pVol->Release();
    pDevice->Release();
    pEnumerator->Release();

    pVol = nullptr;
    pDevice = nullptr;
    pEnumerator = nullptr;

    CoUninitialize();

    return 0;
}