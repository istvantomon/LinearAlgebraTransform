#pragma once

#include "d3dclass.h"
#include "Mesh.h"
#include "rendertextureclass.h"
#include "renderengine.h"
#include "inputclass.h"
#include "textclass.h"
#include "UIclass.h"
#include "UIiconclass.h"
#include "cameraclass.h"
#include "modelclass.h"
#include "attachedgeometry.h"
#include "texturearray.h"
#include "systemclass.h"

extern SystemClass*			m_Window;
extern D3DClass*			m_Direct3D;
extern InputClass*			m_input;
extern int                  nObjectIndex ;
extern TextureArrayClass*	GlobalTextureList;
extern double				deltaTime;
extern int					FPS;

extern const UINT cSampleCount;
extern const UINT cSampleQuality;