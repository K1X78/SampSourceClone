#ifndef SAMP_RECOVERED_CAMERA_H
#define SAMP_RECOVERED_CAMERA_H
#include "game/entity.h"
#pragma pack(push, 1)
class CCamera
{
public:
    CEntity* m_pAttachedTo;
    CMatrix* m_pMatrix;
    CCamera();
    // Provisional external binding; standalone native destructor identity unverified.
    void Fade(BOOL in);
    void GetMatrix(CMatrix* matrix);
    void SetMatrix(CMatrix matrix);
    // Target is a GTA entity pointer, not a recovered CEntity wrapper.
    void TakeControl(void* target, int mode, int switchType);
    void SetMoveVector(CVector* from, CVector* to, int time, BYTE mode);
    void SetTrackVector(CVector* from, CVector* to, int time, BYTE mode);
    void Attach(CEntity* owner);
    void SetToOwner();
    float GetDistanceToPoint(CVector* point);
    void Restore();
    void Set(float x, float y, float z, float rotationX, float rotationY, float rotationZ);
    void PointAt(float x, float y, float z, int switchStyle);
    void Detach();
};
#pragma pack(pop)
typedef char CameraExtent[(sizeof(CCamera) == 8) ? 1 : -1];
// 0x0009fda0 (header inline, emitted with game.cpp)
inline CCamera::CCamera()
{
    m_pMatrix = (CMatrix*)0xb6f99c;
    m_pAttachedTo = 0;
}
BYTE __cdecl GameIsCameraPointValid(const CVector* point);
#endif
