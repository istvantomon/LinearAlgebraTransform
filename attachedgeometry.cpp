#include "attachedgeometry.h"
#include <fstream>
#include <iomanip>


float CalculateTiangleArea(XMFLOAT3 v1, XMFLOAT3 v2, XMFLOAT3 v3)
{
	XMVECTOR w1, w2, w3;
	w1 = XMLoadFloat3(&v1); 
	w2 = XMLoadFloat3(&v2);
	w3 = XMLoadFloat3(&v3);
	XMVECTOR vArea = XMVector3Cross(w2 - w1, w3 - w1);
	XMFLOAT3 v;
	XMStoreFloat3(&v, XMVector3Length(vArea));
	return 0.5f *v.x ;
}

float rand01()
{
	return (float)rand() / (float)RAND_MAX;
}

float rand_range(float a, float b)
{
	double x = (double)rand() / (double)RAND_MAX * (b - a) + a;
	return x;
}

XMVECTOR randVector()
{
	float h = 2 * rand01() - 1.0f;
	float r = sqrt(1 - h * h);
	float alpha = 2 * PI * rand01();
	return XMLoadFloat3(&(XMFLOAT3(h, r * cos(alpha), r * sin(alpha))));
}


RawMeshClass* CreateRawGeometryFromMesh(RawMeshClass* mesh, float density, XMFLOAT2 size, XMFLOAT3 direction, float angle)
{
	RawMeshClass* mRawData;
	mRawData = new RawMeshClass;
	int Counter = 0;
	for (int i = 0; i < mesh->IndexList.size() / 3; i++)
	{
		PNTTBVertex P, Q, R;
		P = mesh->VertexList[mesh->IndexList[3*i]];
		Q = mesh->VertexList[mesh->IndexList[3 * i + 1]];
		R = mesh->VertexList[mesh->IndexList[3 * i + 2]];

		//we attach a number of squares to each triangle proportional to its are
		float area = CalculateTiangleArea(P.Pos, Q.Pos, R.Pos);

		float npoints = area * density;
		int k = floor(npoints);
		//we correct rounding by randomness
		if (rand01() < npoints - (float)k)
		{
			k += 1;
		}

		//sample k random points on the surface
		for (int i = 0; i < k; i++)
		{
			float a = rand01(), b = rand01();
			if (a + b > 1)
			{
				a = 1 - a;
				b = 1 - b;
			}
			XMFLOAT3 pos;
			pos.x = a * (Q.Pos.x - P.Pos.x) + b * (R.Pos.x - P.Pos.x) + P.Pos.x;
			pos.y = a * (Q.Pos.y - P.Pos.y) + b * (R.Pos.y - P.Pos.y) + P.Pos.y;
			pos.z = a * (Q.Pos.z - P.Pos.z) + b * (R.Pos.z - P.Pos.z) + P.Pos.z;
			//XMFLOAT3 bin;
			XMVECTOR vDir = XMLoadFloat3(&direction);
			XMVECTOR vPos = XMLoadFloat3(&pos);
			XMVECTOR Normal = XMLoadFloat3(&P.Normal);
			Normal = XMVector3Normalize(Normal);
			XMVECTOR vdot = XMVector3Dot(Normal, vDir);
			XMVECTOR Tangent = -vdot * Normal + vDir;
			Tangent = XMVector3Normalize(Tangent);
			XMVECTOR Binormal = XMVector3Cross(Normal,Tangent);
			XMVECTOR vy = cos(angle) * Normal + sin(angle) * Tangent;
			XMVECTOR vn = -sin(angle) * Normal + cos(angle) * Tangent;
			XMVECTOR va, vb, vc, vd;
			va = vPos - 0.5 * size.x * Binormal;
			vb = vPos + 0.5 * size.x * Binormal;
			vc = vb + size.y * vy;
			vd = va + size.y * vy;

			XMFLOAT3 fy, fn,mfn, fa,fb,fc,fd,tn;
			XMStoreFloat3(&fy, vy);
			XMStoreFloat3(&fn, -vn);
			XMStoreFloat3(&mfn, vn);
			XMStoreFloat3(&fa, va);
			XMStoreFloat3(&fb, vb);
			XMStoreFloat3(&fc, vc);
			XMStoreFloat3(&fd, vd);
			XMStoreFloat3(&tn, Binormal);

			mRawData->AddVertex(fa, mfn, XMFLOAT2(1.0f, 1.0f), tn, fy);
			mRawData->AddVertex(fb, mfn, XMFLOAT2(0.0f, 1.0f), tn, fy);
			mRawData->AddVertex(fc, mfn, XMFLOAT2(0.0f, 0.0f), tn, fy);
			mRawData->AddVertex(fd, mfn, XMFLOAT2(1.0f, 0.0f), tn, fy);
			mRawData->AddVertex(fa, fn, XMFLOAT2(1.0f, 1.0f), tn, fy);
			mRawData->AddVertex(fb, fn, XMFLOAT2(0.0f, 1.0f), tn, fy);
			mRawData->AddVertex(fc, fn, XMFLOAT2(0.0f, 0.0f), tn, fy);
			mRawData->AddVertex(fd, fn, XMFLOAT2(1.0f, 0.0f), tn, fy);
			mRawData->AddTriangle(8 * Counter, 8 * Counter + 1, 8 * Counter + 2);
			mRawData->AddTriangle(8 * Counter, 8 * Counter + 2, 8 * Counter + 3);
			mRawData->AddTriangle(8 * Counter+4, 8 * Counter + 6, 8 * Counter + 5);
			mRawData->AddTriangle(8 * Counter+4, 8 * Counter + 7, 8 * Counter + 6);
			Counter += 1;
		}
	}

	return mRawData;
}

RawMeshClass* CreateRawGeometryFromMesh(RawMeshClass* mesh, AttachedGeometrySetup* setup)
{
	return CreateRawGeometryFromMesh(mesh,setup->density,setup->size,setup->direction,setup->angle);
}

RawMeshClass* CreateSpikesFromMesh(RawMeshClass* mesh, float density, XMFLOAT2 size, XMFLOAT3 direction, float angle, float variation)
{
	RawMeshClass* mRawData;
	mRawData = new RawMeshClass;
	int Counter = 0;
	for (int i = 0; i < mesh->IndexList.size() / 3; i++)
	{
		PNTTBVertex P, Q, R;
		P = mesh->VertexList[mesh->IndexList[3 * i]];
		Q = mesh->VertexList[mesh->IndexList[3 * i + 1]];
		R = mesh->VertexList[mesh->IndexList[3 * i + 2]];

		//we attach a number of squares to each triangle proportional to its are
		float area = CalculateTiangleArea(P.Pos, Q.Pos, R.Pos);

		float npoints = area * density;
		int k = floor(npoints);
		//we correct rounding by randomness
		if (rand01() < npoints - (float)k)
		{
			k += 1;
		}

		//sample k random points on the surface
		for (int i = 0; i < k; i++)
		{
			float a = rand01(), b = rand01();
			if (a + b > 1)
			{
				a = 1 - a;
				b = 1 - b;
			}
			XMFLOAT3 pos;
			pos.x = a * (Q.Pos.x - P.Pos.x) + b * (R.Pos.x - P.Pos.x) + P.Pos.x;
			pos.y = a * (Q.Pos.y - P.Pos.y) + b * (R.Pos.y - P.Pos.y) + P.Pos.y;
			pos.z = a * (Q.Pos.z - P.Pos.z) + b * (R.Pos.z - P.Pos.z) + P.Pos.z;

			XMVECTOR vDir = XMLoadFloat3(&direction);
			XMVECTOR vPos = XMLoadFloat3(&pos);
			XMVECTOR Normal = XMLoadFloat3(&P.Normal);
			Normal = XMVector3Normalize(Normal);
			XMVECTOR vdot = XMVector3Dot(Normal, vDir);
			XMVECTOR Tangent = -vdot * Normal + vDir;
			XMVECTOR vBinormal = XMLoadFloat3(&P.Binormal);
			XMVECTOR vTangent = XMLoadFloat3(&P.Tangent);
			Tangent = XMVector3Normalize(Tangent);
			XMVECTOR Binormal = XMVector3Cross(Normal, Tangent);
			XMVECTOR vy = cos(angle) * Normal + sin(angle) * Tangent;
			XMVECTOR vp[6];
			XMFLOAT2 vsize = XMFLOAT2((1.0f + (rand01() - 0.5f) * variation) * size.x, (1.0f + (rand01() - 0.5f) * variation) * size.y);
			for (int i = 0; i < 6; i++)
			{
				vp[i] = cos(2 * PI * i / 6) * vBinormal*vsize.x + sin(2 * PI * i / 6) * vTangent*vsize.x+vPos;
			}
			XMVECTOR vpeak = vPos + vy*vsize.y ;

			XMFLOAT3 fpeak;
			XMStoreFloat3(&fpeak, vpeak);
			XMFLOAT3 fp[6];
			for (int i = 0; i < 6; i++)
			{
				XMStoreFloat3(&fp[i], vp[i]);
			}

			XMFLOAT3 tp[6], bp[6], np[6];
			for (int i = 0; i < 6; i++)
			{
				XMVECTOR tpp = XMVector3Normalize(vp[(i + 1) % 6] - vp[i]);
				XMVECTOR bpp = XMVector3Normalize(vp[i] - vpeak);
				XMVECTOR npp = XMVector3Normalize(XMVector3Cross(tpp, -bpp));
				XMStoreFloat3(&tp[i], tpp);
				XMStoreFloat3(&bp[i], bpp);
				XMStoreFloat3(&np[i], npp);
			}
			for (int i = 0; i < 6; i++)
			{
				mRawData->AddVertex(fp[i], np[i], XMFLOAT2(0.0f, 0.0f), tp[i], bp[i]);
				mRawData->AddVertex(fp[(i + 1)%6], np[i], XMFLOAT2(0.0f, 1.0f), tp[i], bp[i]);
				mRawData->AddVertex(fpeak, np[i], XMFLOAT2(1.0f, 0.0f), tp[i], bp[i]);
				mRawData->AddTriangle(18 * Counter + 3 * i, 18 * Counter + 3 * i + 1, 18 * Counter + 3 * i + 2);
			}

			Counter += 1;
		}
	}

	return mRawData;
}

RawMeshClass* CreateSpikesFromMesh(RawMeshClass* mesh, AttachedGeometrySetup* setup)
{
	return CreateSpikesFromMesh(mesh, setup->density, setup->size, setup->direction, setup->angle, setup->variation);
}

/*bool AttachedGeometryClass::CreateParticleEmissionFromMesh(Mesh* mesh, float density, float size, XMFLOAT3 direction, float angle, float speed, float lifetime, float variation, XMFLOAT4 color)
{
	int Counter = 0;
	for (int i = 0; i < mesh->IndexList.size() / 3; i++)
	{
		PNTTBVertex P, Q, R;
		P = mesh->PNTTBVertexList[mesh->IndexList[3 * i]];
		Q = mesh->PNTTBVertexList[mesh->IndexList[3 * i + 1]];
		R = mesh->PNTTBVertexList[mesh->IndexList[3 * i + 2]];

		//we attach a number of squares to each triangle proportional to its are
		float area = CalculateTiangleArea(P.Pos, Q.Pos, R.Pos);

		float npoints = area * density;
		int k = floor(npoints);
		//we correct rounding by randomness
		if (rand01() < npoints - (float)k)
		{
			k += 1;
		}

		//sample k random points on the surface
		for (int i = 0; i < k; i++)
		{
			float a = rand01(), b = rand01();
			if (a + b > 1)
			{
				a = 1 - a;
				b = 1 - b;
			}
			XMFLOAT3 pos;
			pos.x = a * (Q.Pos.x - P.Pos.x) + b * (R.Pos.x - P.Pos.x) + P.Pos.x;
			pos.y = a * (Q.Pos.y - P.Pos.y) + b * (R.Pos.y - P.Pos.y) + P.Pos.y;
			pos.z = a * (Q.Pos.z - P.Pos.z) + b * (R.Pos.z - P.Pos.z) + P.Pos.z;
			//XMFLOAT3 bin;
			XMVECTOR vDir = XMLoadFloat3(&direction);
			XMVECTOR vPos = XMLoadFloat3(&pos);
			XMVECTOR Normal = XMLoadFloat3(&P.Normal);
			Normal = XMVector3Normalize(Normal);
			XMVECTOR vdot = XMVector3Dot(Normal, vDir);
			XMVECTOR Tangent = -vdot * Normal + vDir;
			Tangent = XMVector3Normalize(Tangent);
			XMVECTOR Binormal = XMVector3Cross(Normal, Tangent);
			XMVECTOR vy = cos(angle) * Normal + sin(angle) * Tangent;
			XMVECTOR va, vb, vc ;
			va = vPos +size*randVector();
			vb = vPos + size * randVector();
			vc = vPos + size * randVector();

			XMFLOAT3 fy, fa, fb, fc;
			XMStoreFloat3(&fy, vy);
			XMStoreFloat3(&fa, va);
			XMStoreFloat3(&fb, vb);
			XMStoreFloat3(&fc, vc);
			XMFLOAT3 pdata = XMFLOAT3(speed, lifetime, rand01());
			XMFLOAT3 pcolor = XMFLOAT3(color.x, color.y, color.z);
			AddPNTTBVertex(fa, fy, XMFLOAT2(1.0f, 0.0f),pdata, pcolor);
			AddPNTTBVertex(fb, fy, XMFLOAT2(-0.5f, 0.87f), pdata, pcolor);
			AddPNTTBVertex(fc, fy, XMFLOAT2(-0.5f, -0.87f), pdata, pcolor);
			AddTriangle(3 * Counter, 3 * Counter + 1, 3 * Counter + 2);
			AddTriangle(3 * Counter, 3 * Counter + 2, 3 * Counter + 1);

			Counter += 1;
		}
	}

	mesh->GetBoundingBox3D(mBoundingBox3D[0], mBoundingBox3D[1], mBoundingBox3D[2],
		mBoundingBox3D[3], mBoundingBox3D[4], mBoundingBox3D[5]);

	return true;
}*/

RawMeshClass* CreateParticleEmissionFromMesh(RawMeshClass* mesh, float density, float size, XMFLOAT3 direction, float angle, float speed, float lifetime, float variation, XMFLOAT4 color)
{
	RawMeshClass* mRawData;
	mRawData = new RawMeshClass;
	int Counter = 0;
	for (int i = 0; i < mesh->IndexList.size() / 3; i++)
	{
		PNTTBVertex P, Q, R;
		P = mesh->VertexList[mesh->IndexList[3 * i]];
		Q = mesh->VertexList[mesh->IndexList[3 * i + 1]];
		R = mesh->VertexList[mesh->IndexList[3 * i + 2]];

		//we attach a number of squares to each triangle proportional to its are
		float area = CalculateTiangleArea(P.Pos, Q.Pos, R.Pos);

		float npoints = area * density;
		int k = floor(npoints);
		//we correct rounding by randomness
		if (rand01() < npoints - (float)k)
		{
			k += 1;
		}

		//sample k random points on the surface
		for (int i = 0; i < k; i++)
		{
			float a = rand01(), b = rand01();
			if (a + b > 1)
			{
				a = 1 - a;
				b = 1 - b;
			}
			XMFLOAT3 pos;
			pos.x = a * (Q.Pos.x - P.Pos.x) + b * (R.Pos.x - P.Pos.x) + P.Pos.x;
			pos.y = a * (Q.Pos.y - P.Pos.y) + b * (R.Pos.y - P.Pos.y) + P.Pos.y;
			pos.z = a * (Q.Pos.z - P.Pos.z) + b * (R.Pos.z - P.Pos.z) + P.Pos.z;
			//XMFLOAT3 bin;
			XMVECTOR vDir = XMLoadFloat3(&direction);
			XMVECTOR vPos = XMLoadFloat3(&pos);
			XMVECTOR Normal = XMLoadFloat3(&P.Normal);
			Normal = XMVector3Normalize(Normal);
			XMVECTOR vdot = XMVector3Dot(Normal, vDir);
			XMVECTOR Tangent = -vdot * Normal + vDir;
			Tangent = XMVector3Normalize(Tangent);
			XMVECTOR vy = cos(angle) * Normal + sin(angle) * Tangent;

			XMFLOAT3 fy;
			XMStoreFloat3(&fy, vy);
			XMFLOAT3 pdata = XMFLOAT3(speed, lifetime, rand01());
			XMFLOAT3 pcolor = XMFLOAT3(color.x+rand01()*variation, color.y+rand01()*variation, color.z+rand01()*variation);
			mRawData->AddVertex(pos, fy, XMFLOAT2(size*(1+rand01()*variation), 0.0f), pdata, pcolor);
			mRawData->IndexList.push_back(Counter);
			Counter += 1;
		}
	}


	return mRawData;
}

RawMeshClass* CreateParticleEmissionFromMesh(RawMeshClass* mesh, AttachedGeometrySetup* setup)
{
	return CreateParticleEmissionFromMesh(mesh,setup->density,setup->size.x,setup->direction,setup->angle,setup->speed,setup->lifetime,setup->variation,setup->color);
}

RawMeshClass* CreateSmokeSpritesInBox(XMFLOAT3 vMin, XMFLOAT3 vMax, float density, float size)
{
	RawMeshClass* mRawData;
	mRawData = new RawMeshClass;
	float volume = (vMax.x - vMin.x) * (vMax.y - vMin.y) * (vMax.z - vMin.z);
	for (int i = 0; i < volume * density; i++)
	{
		XMFLOAT3 pos;
		pos.x = vMin.x + rand01() * (vMax.x - vMin.x);
		pos.y = vMin.y + rand01() * (vMax.y - vMin.y);
		pos.z = vMin.z + rand01() * (vMax.z - vMin.z);
		XMVECTOR vpos = XMLoadFloat3(&pos);
		XMVECTOR vdirx = randVector();
		XMVECTOR vHelper = randVector();
		XMVECTOR vdiry = XMVector3Normalize(XMVector3Cross(vdirx, vHelper));
		XMVECTOR vNormal = XMVector3Cross(vdirx, vdiry);

		XMFLOAT3 fa, fb, fc, fd,fn,ft,fbin,mfn;
		XMStoreFloat3(&fa, vpos - 0.5f * size * vdirx-0.5*size*vdiry);
		XMStoreFloat3(&fb, vpos + 0.5f * size * vdirx - 0.5 * size * vdiry);
		XMStoreFloat3(&fc, vpos + 0.5f * size * vdirx + 0.5 * size * vdiry);
		XMStoreFloat3(&fd, vpos - 0.5f * size * vdirx + 0.5 * size * vdiry);
		XMStoreFloat3(&fn, vNormal);
		XMStoreFloat3(&mfn, -vNormal);
		XMStoreFloat3(&ft, vdirx);
		XMStoreFloat3(&fbin, vdiry);

		mRawData->AddVertex(fa, mfn, XMFLOAT2(1.0f, 1.0f), ft, fbin);
		mRawData->AddVertex(fb, mfn, XMFLOAT2(0.0f, 1.0f), ft, fbin);
		mRawData->AddVertex(fc, mfn, XMFLOAT2(0.0f, 0.0f), ft, fbin);
		mRawData->AddVertex(fd, mfn, XMFLOAT2(1.0f, 0.0f), ft, fbin);
		mRawData->AddVertex(fa, fn, XMFLOAT2(1.0f, 1.0f), ft, fbin);
		mRawData->AddVertex(fb, fn, XMFLOAT2(0.0f, 1.0f), ft, fbin);
		mRawData->AddVertex(fc, fn, XMFLOAT2(0.0f, 0.0f), ft, fbin);
		mRawData->AddVertex(fd, fn, XMFLOAT2(1.0f, 0.0f), ft, fbin);
		mRawData->AddTriangle(8 * i, 8 * i + 1, 8 * i + 2);
		mRawData->AddTriangle(8 * i, 8 * i + 2, 8 * i + 3);
		mRawData->AddTriangle(8 * i + 4, 8 * i + 6, 8 * i + 5);
		mRawData->AddTriangle(8 * i + 4, 8 * i + 7, 8 * i + 6);
	}

	return mRawData;
}

RawMeshClass* CreateSmokeSpritesInBoundingBox(RawMeshClass* mesh, float density, float size)
{
	BoundingBox box=mesh->GetBoundingBox();
	return CreateSmokeSpritesInBox(box.Min,box.Max,density, size);
}

RawMeshClass* CreateFurOnSurface(RawMeshClass* mesh, float density, float size,float hardness, XMFLOAT3 color)
{
	RawMeshClass* mRawData;
	mRawData = new RawMeshClass;
	int Counter = 0;
	for (int i = 0; i < mesh->IndexList.size() / 3; i++)
	{
		PNTTBVertex P, Q, R;
		P = mesh->VertexList[mesh->IndexList[3 * i]];
		Q = mesh->VertexList[mesh->IndexList[3 * i + 1]];
		R = mesh->VertexList[mesh->IndexList[3 * i + 2]];

		//we attach a number of squares to each triangle proportional to its are
		float area = CalculateTiangleArea(P.Pos, Q.Pos, R.Pos);

		float npoints = area * density;
		int k = floor(npoints);
		//we correct rounding by randomness
		if (rand01() < npoints - (float)k)
		{
			k += 1;
		}

		//sample k random points on the surface
		for (int i = 0; i < k; i++)
		{
			float a = rand01(), b = rand01();
			if (a + b > 1)
			{
				a = 1 - a;
				b = 1 - b;
			}
			XMFLOAT3 pos;
			pos.x = a * (Q.Pos.x - P.Pos.x) + b * (R.Pos.x - P.Pos.x) + P.Pos.x;
			pos.y = a * (Q.Pos.y - P.Pos.y) + b * (R.Pos.y - P.Pos.y) + P.Pos.y;
			pos.z = a * (Q.Pos.z - P.Pos.z) + b * (R.Pos.z - P.Pos.z) + P.Pos.z;

			mRawData->AddVertex(pos, P.Normal, XMFLOAT2(size, hardness), 
							 XMFLOAT3(0.0f, 0.0f, 0.0f), color);
			mRawData->IndexList.push_back(Counter);

			Counter += 1;
		}
	}
	mRawData->SetTopology(D3D10_PRIMITIVE_TOPOLOGY_POINTLIST);
	return mRawData;
}

RawMeshClass* CreateFurOnLineList(RawMeshClass* mesh, float density, float size, float hardness, XMFLOAT3 color)
{
	RawMeshClass* mRawData;
	mRawData = new RawMeshClass;
	int Counter = 0;
	for (int i = 0; i < mesh->IndexList.size() / 2; i++)
	{
		PNTTBVertex P, Q;
		P = mesh->VertexList[mesh->IndexList[2 * i]];
		Q = mesh->VertexList[mesh->IndexList[2 * i + 1]];

		//we attach a number of squares to each triangle proportional to its are
		XMVECTOR vP = XMLoadFloat3(&P.Pos);
		XMVECTOR vQ = XMLoadFloat3(&Q.Pos);
		XMFLOAT3 lw;
		XMStoreFloat3(&lw,XMVector3Length(vP - vQ));
		float npoints = density * lw.x;
		int k = floor(npoints);
		//we correct rounding by randomness
		if (rand01() < npoints - (float)k)
		{
			k += 1;
		}

		//sample k random points on the surface
		for (int i = 0; i < k; i++)
		{
			float a = rand01();
			XMVECTOR pos=a*(vQ-vP)+vP;
			XMFLOAT3 randomf = XMFLOAT3(rand01(), rand01(), rand01());
			XMVECTOR randomv = XMLoadFloat3(&randomf);
			XMVECTOR nv=XMVector3Cross(vQ - vP, randomv);
			nv = XMVector3Normalize(nv);
			XMFLOAT3 nf;
			XMStoreFloat3(&nf, nv);
			XMFLOAT3 pf;
			XMStoreFloat3(&pf, pos);
			mRawData->AddVertex(pf, nf, XMFLOAT2(size, hardness),
				XMFLOAT3(0.0f, 0.0f, 0.0f), color);
			mRawData->IndexList.push_back(Counter);

			Counter += 1;
		}
	}
	mRawData->SetTopology(D3D10_PRIMITIVE_TOPOLOGY_POINTLIST);
	return mRawData;
}

RawMeshClass* CreateRawGeometryFromLinelist(RawMeshClass* mesh, float size, int numperedge)
{
	RawMeshClass* mRawData;
	mRawData = new RawMeshClass;
	int Counter = 0;
	for (int i = 0; i < mesh->IndexList.size() / 2; i++)
	{
		PNTTBVertex P, Q;
		P = mesh->VertexList[mesh->IndexList[2 * i]];
		Q = mesh->VertexList[mesh->IndexList[2 * i + 1]];
		XMVECTOR vP = XMLoadFloat3(&P.Pos);
		XMVECTOR vQ = XMLoadFloat3(&Q.Pos);
		XMFLOAT3 dir, fy;
		dir = XMFLOAT3(P.Pos.x - Q.Pos.x, P.Pos.y - Q.Pos.y, P.Pos.z - Q.Pos.z);
		float t = sqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) / size;
		fy = XMFLOAT3(dir.y, -dir.x, 0.0f);
		XMVECTOR vdir = XMLoadFloat3(&dir);
		vdir = XMVector3Normalize(vdir);
		XMVECTOR vy = XMLoadFloat3(&fy);
		vy = XMVector3Normalize(vy);
		for (int i = 0; i < numperedge; i++)
		{
			XMMATRIX m = XMMatrixRotationAxis(vdir, 2 * PI * i / numperedge);
			XMVECTOR vside = XMVector3Transform(size * vy, m);
			XMVECTOR vn = XMVector3Cross(vside, vdir);
			vn = XMVector3Normalize(vn);

			XMFLOAT3 fn, mfn, fc, fd, tn, bn;
			XMStoreFloat3(&fn, -vn);
			XMStoreFloat3(&mfn, vn);
			XMStoreFloat3(&tn, vdir);
			XMStoreFloat3(&bn, XMVector3Normalize(vside));
			XMStoreFloat3(&fc, vP + vside);
			XMStoreFloat3(&fd, vQ + vside);

			t = 1.0f;
			mRawData->AddVertex(P.Pos, mfn, XMFLOAT2(t, 1.0f), tn, bn);
			mRawData->AddVertex(Q.Pos, mfn, XMFLOAT2(0.0f, 1.0f), tn, bn);
			mRawData->AddVertex(fd, mfn, XMFLOAT2(0.0f, 0.0f), tn, bn);
			mRawData->AddVertex(fc, mfn, XMFLOAT2(t, 0.0f), tn, bn);
			mRawData->AddVertex(P.Pos, fn, XMFLOAT2(t, 1.0f), tn, bn);
			mRawData->AddVertex(Q.Pos, fn, XMFLOAT2(0.0f, 1.0f), tn, bn);
			mRawData->AddVertex(fd, fn, XMFLOAT2(0.0f, 0.0f), tn, bn);
			mRawData->AddVertex(fc, fn, XMFLOAT2(t, 0.0f), tn, bn);
			mRawData->AddTriangle(8 * Counter, 8 * Counter + 1, 8 * Counter + 2);
			mRawData->AddTriangle(8 * Counter, 8 * Counter + 2, 8 * Counter + 3);
			mRawData->AddTriangle(8 * Counter + 4, 8 * Counter + 6, 8 * Counter + 5);
			mRawData->AddTriangle(8 * Counter + 4, 8 * Counter + 7, 8 * Counter + 6);
			Counter += 1;
		}

	}
	return mRawData;
}

AttachedGeometrySetup::AttachedGeometrySetup()
{
	density = 1.0f;
	size = XMFLOAT2(1.0f, 1.0f);
	lifetime = 1.0f;
	variation = 0.0f;
	speed = 1.0f;
	direction = XMFLOAT3(0.0f, 1.0f, 0.0f);
	color = XMFLOAT4(0.0f, 0.0f, 0.0f, 1.0f);
	angle = 0.0f;
	hardness = 0.0f;
}
