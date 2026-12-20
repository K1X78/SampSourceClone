#ifndef SAMP_RECOVERED_AUDIO_H
#define SAMP_RECOVERED_AUDIO_H
#include "game/entity.h"
#pragma pack(push, 1)
class CAudio
{
public:
    BOOL m_bSoundLoaded;
    bool m_bOutdoorAmbienceTrackDisabled;
    // samp.dll RVA: unknown (inline initialization in CGame RVA 0x0009fdc0; standalone entry not established)
    CAudio() : m_bSoundLoaded(FALSE), m_bOutdoorAmbienceTrackDisabled(false) {}
    int GetRadioStation();
    void StartRadio(int station);
    // Native wrapper at A2080; external A2260 anchor points into HUD code.
    void StopRadio();
    float GetRadioVolume();
    void StopOutdoorAmbienceTrack();
    void SetOutdoorAmbienceTrack(int track);
    bool IsOutdoorAmbienceTrackDisabled();
    void Play(int sound, float x, float y, float z);
    void Process();
};
#pragma pack(pop)
typedef char AudioExtent[(sizeof(CAudio) == 5) ? 1 : -1];
#endif
