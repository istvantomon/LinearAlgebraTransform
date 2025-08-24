//----------------------------------------------
//Class for handling the camera
//------------------------------------------------

#pragma once

#include <DirectXMath.h>
#include "inputclass.h"
#include <stdlib.h>

using namespace DirectX;

const int CAMERASTATE_NO_MOUSE = 0;
const int CAMERASTATE_FREE_MOUSE = 1;
const int CAMERASTATE_LEFT_MOUSE_DOWN = 2;
const int CAMERASTATE_MIDDLE_MOUSE_DOWN = 3;
const int CAMERASTATE_RIGHT_MOUSE_DOWN = 4;

class CameraClass
{
public:
	CameraClass();
	void Initialize(XMVECTOR Eye, XMVECTOR LookAt, XMVECTOR LookUp);	
	void HandleInput(InputClass* input, float fElapsedTime);
	void FollowPosition(XMVECTOR vPos, float fdistance);
	int nCameraState;
	bool bFixedPlane;
	XMMATRIX GetViewMatrix();
	XMFLOAT3 GetEyePosition();
	XMFLOAT3 GetForwardDirection();
	XMFLOAT3 GetUpDirection();
	XMFLOAT3 GetRightDirection();
	float GetPitch();
	float GetYaw();
	void SetPitchYaw(float pitch, float yaw);
	void SetMovementSpeed(float fspeed);
	XMVECTOR vLookForward;
	XMVECTOR vEye;
	XMVECTOR vRight;
private:
	float fPitch;
	float fYaw;
	XMVECTOR vLookUp;
	XMVECTOR vLookUp0;
	XMVECTOR vLookForward0;
	float fRotationSpeed;
	float fMovementSpeed;
	char keyForward;
	char keyBackward;
	char keyLeft;
	char keyRight;
	XMMATRIX g_mView;
};