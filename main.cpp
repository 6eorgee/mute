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
    HRESULT hr = S_OK;
    IPropertyStore *pProps = NULL;
    hr = poDevice_p->OpenPropertyStore(STGM_READ, &pProps);
    PROPVARIANT varName;
    PropVariantInit(&varName);
    hr = pProps->GetValue(PKEY_Device_FriendlyName, &varName);
    if (varName.vt != VT_EMPTY)
    {
        std::wcout << varName.pwszVal << std::endl;
    }
    PropVariantClear(&varName);
    return hr;
}

int main(int argc, char** argv)
{
    HRESULT hr = S_OK;
    if (argc < 2)
    {   
        std::cout << "need an argument to set mute - 0 or 1\n";
        return hr;
    }
    
    bool bState = strncmp(argv[1], "0", 1);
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

    // PrintDeviceName(pDevice);

    pVol->Release();
    pDevice->Release();
    pEnumerator->Release();

    pVol = nullptr;
    pDevice = nullptr;
    pEnumerator = nullptr;

    CoUninitialize();

    return hr;
}