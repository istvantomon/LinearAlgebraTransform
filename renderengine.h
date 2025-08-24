//------------------------------------------------------------------------------------------------------------------
//RenderEngineClass is responsible for every drawing operation, and also for the deletion of meshes and UI elements
//------------------------------------------------------------------------------------------------------------------

#pragma once
#include "Mesh.h"
#include "rendertextureclass.h"
#include "d3dclass.h"
#include "UIiconclass.h"
#include "quadclass.h"
#include "modelclass.h"
#include "scrolldownclass.h"
#include "buttonclass.h"
#include "sliderclass.h"
#include "checkboxclass.h"

class RenderEngineClass
{
public:
	enum struct StageType
	{
		Postprocess,
		PreScene,
		ShadowScene,
		Scene,
		Glass
	};
	struct StageDescription
	{
		StageType m_stagetype;
		std::vector<int> inputRenderTextures;
		RenderTextureClass* m_renderTexture;
		QuadClass* m_ScreenQuad;
		float fdownScale = 1.0;
	};
	struct GlobalConstantBuffer
	{
		XMMATRIX mView;
		XMMATRIX mProjection;
		XMMATRIX mLightViewProj;
		XMFLOAT4 vLightDir;
		XMFLOAT3 vLightPosition;
		XMFLOAT4 vLightColor;
		XMFLOAT3 vEye;
		float fTime;
		float fShadow;
	};
public:
	RenderEngineClass();
	RenderEngineClass(const RenderEngineClass&) = delete;
	bool LoadFromFile(D3DClass* device, std::string filename, int width, int height);
	GlobalConstantBuffer GlobalAttributes;
	void AddSceneObject(Mesh* mesh);
	void AddSceneObject(ModelClass* model);
	void AddUIElement(UIClass* UI);	
	void AddUIElement(CheckboxClass* checkbox);
	void AddUIElement(SliderClass* slider);
	void AddUIElement(ButtonClass* button);
	void AddUIElement(ScrolldownClass* scrolldown);
	void Render(D3DClass* direct3D);
	void Shutdown();
	void ClearSceneObjects();
	void SetMouseIcon(UIIconClass* mouse);
	bool bShadowEnabled;
	bool bGlowEnabled;
	bool bDrawMouse;
	bool bGlassEnabled;
	bool bDrawUI;
	bool bWireFrame;
	void RemoveSceneObject(Mesh* mesh);
	void DeleteSceneObject(Mesh* mesh);
	void DeleteUIElement(UIClass* UI);
	void RemoveSceneObject(ModelClass* model);
	void DeleteSceneObject(ModelClass* model);
	unsigned long numTrianglesDrawn();
	int numStages();
	void SetStageIndex(int n);
	std::vector<StageDescription> stages;
	void SetBackgroundColor(XMFLOAT4 fcolor);
	void DisableAlphaToCoverageBlending(D3DClass* direct3D)
	{
		bEnableAlphaToCoverageBlending = false;
		direct3D->DisableAlphaToCoverageBlending();
	}
	void EnableAlphaToCoverageBlending(D3DClass* direct3D)
	{
		bEnableAlphaToCoverageBlending = true;
		direct3D->EnableAlphaToCoverageBlending();
	}
private:
	int maxStageIndex;
	XMFLOAT4 cBackgroundColor;
	void CalculateCameraPosition();
	void CalculateLightView();
	void RenderPreScene(D3DClass* direct3D, float fdownScale);
	void RenderHeightMap(D3DClass* direct3D);
	void RenderScene(D3DClass* direct3D);
	void RenderGlass(D3DClass* direct3D);
	void UpdateSceneObjects(int index);
	void RenderUI(D3DClass* direct3D);
	ID3D11Buffer* m_ShadowConstantBuffer;
	int shadowstageindex;
	bool doGlowPostProcess;
	float fDownSample;
	UIIconClass* m_mouseIcon;
	std::vector<UIClass*> UIElements;
	std::vector<Mesh*> SceneObjects;
	bool bEnableAlphaToCoverageBlending;
	int screenWidth;
	int screenHeight;
};