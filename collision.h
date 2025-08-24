#pragma once

#include <DirectXMath.h>
#include "inputclass.h"
#include "cameraclass.h"
#include <stdlib.h>
#include "Mesh.h"
#include "primitivegeometries.h"




XMFLOAT3 ConstraintFromSegment(XMFLOAT2 A, XMFLOAT2 B); //retunr (a,b,c), where ax+by<c is the constraint determined by the segment AB
XMFLOAT2 Float2Normalize(XMFLOAT2 x);
XMVECTOR MouseToSpaceDirectionVector(InputClass* mouse, XMMATRIX viewMat, XMMATRIX projMat);
XMVECTOR RayIntersectXZ(XMVECTOR center, XMVECTOR dir);
bool	RayIntersectBoundingBox(XMMATRIX mboxMatrix, XMVECTOR ray_center, XMVECTOR ray_dir); //mboxMatrix moves [-0.5,0.5]^3 to the bounding box
bool	RayIntersectBoundingSphere(XMMATRIX mboxMatrix, XMVECTOR ray_center, XMVECTOR ray_dir);
bool	PointInBoundingBox(XMMATRIX mboxMatrix, XMVECTOR pos);