#include "cameraclass.h"

CameraClass::CameraClass()
{
	keyForward = 'w';
	keyBackward = 's';
	keyLeft = 'a';
	keyRight = 'd';
	fMovementSpeed = 20.0f;
	fRotationSpeed = 0.005f;
	nCameraState = CAMERASTATE_FREE_MOUSE;
	bFixedPlane = false;
}

void CameraClass::Initialize(XMVECTOR Eye, XMVECTOR LookTo, XMVECTOR LookUp)
{
	vEye = Eye;
	vLookForward0 = XMVector3Normalize(XMVectorSubtract(LookTo, vEye));
	vLookForward = vLookForward0;
	vLookUp0 = XMVector3Normalize(LookUp);
	vLookUp = vLookUp0;
	vRight = XMVector3Cross(vLookUp, vLookForward);
	g_mView= XMMatrixLookToLH(Eye, vLookForward0, vLookUp0);
	fPitch = 0;
	fYaw = 0;
}

void CameraClass::HandleInput(InputClass* input, float fElapsedTime)
{
	
	bool bCameraRotate = (nCameraState == CAMERASTATE_FREE_MOUSE);
	bCameraRotate |= (nCameraState == CAMERASTATE_LEFT_MOUSE_DOWN) && (input->IsLeftMouseDown());
	bCameraRotate |= (nCameraState == CAMERASTATE_RIGHT_MOUSE_DOWN) && (input->IsRightMouseDown());
	if (bCameraRotate)
	{
		int x, y;
		input->GetMouseLocationChange(x, y);
		fPitch += (float)(y)*fRotationSpeed;
		fYaw += (float)(x)*fRotationSpeed;

		XMMATRIX mRotationMatrix = XMMatrixRotationRollPitchYaw(fPitch, fYaw, 0.0f);
		vLookForward = XMVector3TransformCoord(vLookForward0, mRotationMatrix);
		//	vLookForward = XMVector3Normalize(vLookForward);
		vLookUp = XMVector3TransformCoord(vLookUp0, mRotationMatrix);
		vRight = XMVector3Cross(vLookUp, vLookForward);
		//vRight = XMVector3TransformCoord(XMVectorSet(1.0f, 0.0f, 0.0f, 1.0f), mRotationMatrix);
		//vLookUp = XMVector3Cross(vLookUp0, vRight);
	}

	if (input->IsKeyDown(keyForward))
	{
		XMVECTOR vDir = vLookForward;
		if (bFixedPlane)
		{
			vDir = XMVectorSetY(vDir, 0.0);
			vDir = XMVector3Normalize(vDir);
		}
		XMMATRIX mTranslate = XMMatrixTranslationFromVector(XMVectorScale(vDir,fMovementSpeed*fElapsedTime));
		vEye = XMVector3TransformCoord(vEye, mTranslate);
	}
	if (input->IsKeyDown(keyBackward))
	{
		XMVECTOR vDir = vLookForward;
		if (bFixedPlane)
		{
			vDir = XMVectorSetY(vDir, 0.0);
			vDir = XMVector3Normalize(vDir);
		}
		XMMATRIX mTranslate = XMMatrixTranslationFromVector(XMVectorScale(vDir, -fMovementSpeed*fElapsedTime));
		vEye = XMVector3Transform(vEye, mTranslate);
	}
	if (input->IsKeyDown(keyLeft))
	{
		XMVECTOR vDir = vRight;
		if (bFixedPlane)
		{
			vDir = XMVectorSetY(vDir, 0.0);
			vDir = XMVector3Normalize(vDir);
		}
		XMMATRIX mTranslate = XMMatrixTranslationFromVector(XMVectorScale(vDir, -fMovementSpeed * fElapsedTime));
		vEye = XMVector3TransformCoord(vEye, mTranslate);
	}
	if (input->IsKeyDown(keyRight))
	{
		XMVECTOR vDir = vRight;
		if (bFixedPlane)
		{
			vDir = XMVectorSetY(vDir, 0.0);
			vDir = XMVector3Normalize(vDir);
		}
		XMMATRIX mTranslate = XMMatrixTranslationFromVector(XMVectorScale(vDir, fMovementSpeed * fElapsedTime));
		vEye = XMVector3TransformCoord(vEye, mTranslate);
	}

	
	
	g_mView = XMMatrixLookToLH(vEye, vLookForward, vLookUp);

}

void CameraClass::FollowPosition(XMVECTOR vPos, float fdistance)
{
	vEye = vPos - fdistance * vLookForward;
	g_mView = XMMatrixLookToLH(vEye, vLookForward, vLookUp);
}

XMMATRIX CameraClass::GetViewMatrix()
{
	return g_mView;
}

XMFLOAT3 CameraClass::GetEyePosition()
{
	XMFLOAT3 v;
	XMStoreFloat3(&v, vEye);
	return v;
}

XMFLOAT3 CameraClass::GetForwardDirection()
{
	XMFLOAT3 v;
	XMStoreFloat3(&v,vLookForward);
	return v;
}

XMFLOAT3 CameraClass::GetUpDirection()
{
	XMFLOAT3 v;
	XMStoreFloat3(&v, vLookUp);
	return v;
}

XMFLOAT3 CameraClass::GetRightDirection()
{
	XMFLOAT3 v;
	XMStoreFloat3(&v, vRight);
	return v;
}

float CameraClass::GetPitch()
{
	return fPitch;
}

float CameraClass::GetYaw()
{
	return fYaw;
}

void CameraClass::SetPitchYaw(float pitch, float yaw)
{
	fPitch = pitch; fYaw = yaw;
}

void CameraClass::SetMovementSpeed(float fspeed)
{
	fMovementSpeed = fspeed;
}
