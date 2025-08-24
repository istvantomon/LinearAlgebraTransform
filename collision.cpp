#include "collision.h"
#include <unordered_map>
#include "attachedgeometry.h"

XMFLOAT3 ConstraintFromSegment(XMFLOAT2 A, XMFLOAT2 B)
{
	float a = B.y - A.y;
	float b = A.x - B.x;
	float length = sqrt(a * a + b * b);
	a /= length;
	b /= length;
	float c = a * A.x + b * A.y;
	return XMFLOAT3(a, b, c);
}

XMFLOAT2 Float2Normalize(XMFLOAT2 x)
{
	float r = sqrt(x.x * x.x + x.y * x.y);
	return XMFLOAT2(x.x/r,x.y/r);
}

XMVECTOR MouseToSpaceDirectionVector(InputClass* mouse, XMMATRIX viewMat, XMMATRIX projMat)
{
	int x, y;
	mouse->GetMouseLocation(x, y);
	float rx = 2.0f*(float)x / (float)mouse->m_screenWidth-1.0f;
	float ry = 1.0f-2.0f*(float)y / (float)mouse->m_screenHeight;
	XMVECTOR nearPlane = XMVectorSet(rx, ry, -1.0, 1.0);
	XMVECTOR farPlane = XMVectorSet(rx, ry, 1.0, 1.0);
	XMMATRIX invProj = XMMatrixInverse(nullptr, projMat);
	XMVECTOR nearView = XMVector4Transform(nearPlane, invProj);
	XMVECTOR farView = XMVector4Transform(farPlane, invProj);

	XMMATRIX invView = XMMatrixInverse(nullptr, viewMat);
	nearView = XMVectorScale(nearView, 1.0f / XMVectorGetW(nearView));
	farView = XMVectorScale(farView, 1.0f / XMVectorGetW(farView));

	XMVECTOR nearWorld = XMVector4Transform(nearView,invView);
	XMVECTOR farWorld = XMVector4Transform(farView, invView);
	return farWorld-nearWorld;
}

XMVECTOR RayIntersectXZ(XMVECTOR center, XMVECTOR dir)
{
	float a=XMVectorGetY(center);
	float b = XMVectorGetY(dir);
	float t = a / b;
	return  center - t * dir;
}


bool RayIntersectBoundingBox(XMMATRIX mboxMatrix, XMVECTOR origin, XMVECTOR dir)
{
	XMMATRIX invWorld;
	invWorld = XMMatrixInverse(nullptr, mboxMatrix);

	// Transform ray to local space
	XMVECTOR ro = XMVector3Transform(origin, invWorld);
	XMVECTOR rd = XMVector3TransformNormal(dir, invWorld);

	XMFLOAT3 O, D;
	XMStoreFloat3(&O, ro);
	XMStoreFloat3(&D, rd);

	float tmin = -FLT_MAX;
	float tmax = FLT_MAX;

	// AABB is [-0.5,0.5]^3
	for (int i = 0; i < 3; i++)
	{
		float o = ((float*)&O)[i];
		float d = ((float*)&D)[i];
		float t1, t2;

		if (fabs(d) < 1e-6f)
		{
			// Ray is parallel; must be within slab
			if (o < -0.5f || o > 0.5f) return false;
			continue;
		}

		t1 = (-0.5f - o) / d;
		t2 = (0.5f - o) / d;
		if (t1 > t2) std::swap(t1, t2);

		tmin = max(tmin, t1);
		tmax = min(tmax, t2);

		if (tmin > tmax) return false; // No intersection
	}

	return tmax > 0; // Intersection in front of ray
}

bool RayIntersectBoundingSphere(XMMATRIX mboxMatrix, XMVECTOR origin, XMVECTOR dir)
{
	XMMATRIX invWorld=XMMatrixInverse(nullptr, mboxMatrix);

	// Transform ray to local space
	XMVECTOR ro = XMVector3Transform(origin, invWorld);
	XMVECTOR rd = XMVector3TransformNormal(dir, invWorld);
	rd = XMVector3Normalize(rd);
	
	// Check if transformed ray intersects the sphere centered at origin with radius 1
	float a = XMVectorGetX(XMVector3Dot(rd, ro));
	if (a > 0)
		return false;
	XMVECTOR closestPoint = ro - a * rd;

	return XMVectorGetX(XMVector3LengthSq(closestPoint))<1.0; 
}


bool PointInBoundingBox(XMMATRIX mboxMatrix, XMVECTOR pos)
{
	XMMATRIX mWorld = mboxMatrix;
	XMMATRIX invWorld = XMMatrixInverse(nullptr, mWorld);

	XMVECTOR rpos= XMVector3Transform(pos, invWorld);
	XMFLOAT3 p; XMStoreFloat3(&p, rpos);
	
	return p.x > -0.5f && p.x<0.5f && p.y > -0.5f && p.y < 0.5f && p.z > -0.5f && p.z < 0.5f;
}