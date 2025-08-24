#pragma once

#include <DirectXMath.h>
#include "Mesh.h"
using namespace DirectX;

const std::string ParticleSparkEffectFile = "Models/Utility/spark_particle.txt";

class ParticleSparkEffect
{
private:
	float fDuration;
	float fAnimationTime;
public:
//	ParticleSparkEffect();
//	~ParticleSparkEffect();
	Mesh* model;
	bool Initialize(D3DClass* device, int numParticle,  float speed, float lifetime, float size, XMFLOAT3 color);
	void StartAnimation(XMVECTOR position);
	void MoveAnimation();
};