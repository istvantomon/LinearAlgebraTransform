#include "particleeffect.h"
#include "rawmeshclass.h"
#include "attachedgeometry.h"

bool ParticleSparkEffect::Initialize(D3DClass* device, int numParticle, float speed, float lifetime,float size, XMFLOAT3 color)
{
	fDuration = lifetime;
	model = new Mesh;
	RawMeshClass* rawdata = new RawMeshClass;
	for (int i = 0; i < numParticle; i++)
	{
		XMFLOAT3 pos = XMFLOAT3(0.0,0.0,0.0);
		float alpha = 2.0*PI*rand01();
		float beta = 2.0 * PI * rand01();
		XMFLOAT3 vn = XMFLOAT3(cos(alpha)*cos(beta), cos(alpha)*sin(beta), sin(alpha));
		XMFLOAT2 vsize = XMFLOAT2(size, size);
		XMFLOAT3 pdata = XMFLOAT3(speed, lifetime, 0.0);
		rawdata->AddVertex(pos, vn, vsize, pdata, color);
		rawdata->IndexList.push_back(i);
	}
	model->bHidden = true; 
	return model->LoadFromFile(device, rawdata, ParticleSparkEffectFile);
}

void ParticleSparkEffect::StartAnimation(XMVECTOR position)
{
	model->Attributes.mWorld = XMMatrixTranslationFromVector(position);
	fAnimationTime = GetTickCount() / 1000.0;
	model->Attributes.specularIntensity = fAnimationTime;
	model->bHidden = false;
}

void ParticleSparkEffect::MoveAnimation()
{
	if (GetTickCount() / 1000.0-fAnimationTime>fDuration-0.05)
		model->bHidden = true;
}
