#include "renderengine.h"
#include <fstream>

RenderEngineClass::RenderEngineClass()
{
    m_ShadowConstantBuffer = 0;
    shadowstageindex = -1;
    bShadowEnabled = true;
    bGlowEnabled = true;
    bGlassEnabled = true;
    bDrawMouse = false;
    bDrawUI = true;
    bWireFrame = false;
    GlobalAttributes.fShadow = 0.5f;
    cBackgroundColor = XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f);
    bEnableAlphaToCoverageBlending = true;
}

bool RenderEngineClass::LoadFromFile(D3DClass* device, std::string filename, int width, int height)
{
    screenWidth = width;
    screenHeight = height;
    std::ifstream file;
    file.open(filename);
    std::wstring wfilename(filename.begin(), filename.end());
    if (!file)
    {
        std::wstring warning = wfilename + L" cannot be opened.";
        MessageBox(NULL, warning.c_str(), L"Error", MB_OK);
        return false;
    }

    std::string folder = filename;
    while (folder.length() > 0 && folder.back() != '/')
    {
        folder.pop_back();
    }

    int n;
    file >> n;
    stages.resize(n);
    for (int i = 0; i < n; i++)
    {
        std::string s="";
        std::string shadername, VSName, PSName;
        while (s != "---")
        {          
            file >> s;
            if (s == "type")
            {
                std::string tp;
                file >> tp;
                if (tp == "scene")
                {
                    std::string scenetype;
                    file >> scenetype;
                    if (scenetype == "PreScene")
                    {
                        stages[i].m_stagetype = StageType::PreScene;
                    };
                    if (scenetype == "Shadow")
                    {
                        stages[i].m_stagetype = StageType::ShadowScene;
                        shadowstageindex = i;
                    };
                    if (scenetype == "Scene")
                    {
                        stages[i].m_stagetype = StageType::Scene;
                    };
                    if (scenetype== "Glass")
                    {
                        stages[i].m_stagetype = StageType::Glass;
                    }
                }
                else
                {
                    stages[i].m_stagetype=StageType::Postprocess;
                }
            }
            if (s == "downscale")
            {
                file >> stages[i].fdownScale;                
            }
            if (s == "inputtexture")
            {
                int k;
                file >> k;
                for (int j = 0; j < k; j++)
                {
                    int ind;
                    file >> ind;
                    stages[i].inputRenderTextures.push_back(ind);
                }
            }
            if (s == "shader")
            {
                file >> shadername >> VSName >> PSName;
                shadername = folder + shadername;
            }
        }
        float downscale = stages[i].fdownScale;
        if (stages[i].m_stagetype==StageType::Postprocess)
        {
            stages[i].m_ScreenQuad = new QuadClass();
            XMFLOAT4 v = XMFLOAT4(-1.0f, 1.0f - 2.0f / downscale, -1 + 2.0f / downscale, 1.0f);
            stages[i].m_ScreenQuad->Attributes.texel = XMFLOAT2(float(downscale) / (float)width,float(downscale)/float(height));

            if (!stages[i].m_ScreenQuad->Initialize(device,v, shadername, VSName, PSName))
                return false;

            stages[i].m_renderTexture= new RenderTextureClass;
            if (!stages[i].m_renderTexture->Initialize(device->GetDevice(), width / downscale, height / downscale))
                return false;
        }
        else
        {
            stages[i].m_ScreenQuad = 0;
            stages[i].m_renderTexture = new RenderTextureClass;
            if (!stages[i].m_renderTexture->Initialize(device->GetDevice(), width/downscale, height/downscale))
                return false;
        }
    }
    file.close();


    //Initialize height mapping

    HRESULT hr;
    D3D11_BUFFER_DESC bd;
    ZeroMemory(&bd, sizeof(bd));
    bd.Usage = D3D11_USAGE_DEFAULT;
    bd.ByteWidth = sizeof(ConstantBufferShadow); 
    bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    bd.CPUAccessFlags = 0;
    hr = device->GetDevice()->CreateBuffer(&bd, NULL, &m_ShadowConstantBuffer);
    if (FAILED(hr))
        return false;

    maxStageIndex = stages.size()-1;

    return true;
}


void RenderEngineClass::AddSceneObject(Mesh* mesh)
{
	SceneObjects.push_back(mesh);
}

void RenderEngineClass::AddSceneObject(ModelClass* model)
{
    for (int i = 0; i < model->MeshElements.size(); i++)
    {
        AddSceneObject(model->MeshElements[i]);
    }
}

void RenderEngineClass::AddUIElement(UIClass* UI)
{
    UIElements.push_back(UI);
}

void RenderEngineClass::AddUIElement(CheckboxClass* checkbox)
{
    UIElements.push_back(checkbox->m_Icon);
    UIElements.push_back(checkbox->m_Text);
}

void RenderEngineClass::AddUIElement(SliderClass* slider)
{
    AddUIElement(slider->m_Sliderbar);
    AddUIElement(slider->m_Slider);
    if (slider->m_Label != 0)
        AddUIElement(slider->m_Label);
}

void RenderEngineClass::AddUIElement(ButtonClass* button)
{
    AddUIElement(button->m_Button);
    AddUIElement(button->m_Text);
}

void RenderEngineClass::AddUIElement(ScrolldownClass* scrolldown)
{
    AddUIElement(scrolldown->m_Box);
    AddUIElement(scrolldown->m_Background);
    AddUIElement(scrolldown->m_Selected);
    for (int i = 0; i < scrolldown->ItemList.size(); i++)
    {
        AddUIElement(scrolldown->ItemList[i]);
    }
}

void RenderEngineClass::RenderPreScene(D3DClass* direct3D, float fdownScale)
{
    //turn off alpha to coverage blending state for faster performance
    direct3D->DisableAlphaToCoverageBlending();
    D3D11_VIEWPORT vp;
    vp.TopLeftX = 0.0f;
    vp.TopLeftY = 0.0f;
    vp.Width = (float)screenWidth/fdownScale;  // half the screen width in your case
    vp.Height = (float)screenHeight/fdownScale; // half the screen height
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;

    direct3D->GetDeviceContext()->RSSetViewports(1, &vp);
	for (int i = 0; i < SceneObjects.size(); i++)
	{       
        if (SceneObjects[i]->m_RenderInstructions.bGlow!=-1)
        {
            UpdateSceneObjects(i);
            SceneObjects[i]->SetCurrentShaders(SceneObjects[i]->m_RenderInstructions.bGlow, SceneObjects[i]->m_RenderInstructions.bGlow);
            SceneObjects[i]->Render(direct3D);
        }
	}
    if (bEnableAlphaToCoverageBlending)
        direct3D->EnableAlphaToCoverageBlending();

    vp;
    vp.TopLeftX = 0.0f;
    vp.TopLeftY = 0.0f;
    vp.Width = (float)screenWidth;  // half the screen width in your case
    vp.Height = (float)screenHeight; // half the screen height
    vp.MinDepth = 0.0f;
    vp.MaxDepth = 1.0f;

    direct3D->GetDeviceContext()->RSSetViewports(1, &vp);
}

void RenderEngineClass::RenderScene(D3DClass* direct3D)
{
    CalculateLightView();
	for (int i = 0; i < SceneObjects.size(); i++)
	{
        if (SceneObjects[i]->m_RenderInstructions.bScene!=-1)
        {
            UpdateSceneObjects(i);
            if (shadowstageindex != -1 && SceneObjects[i]->m_RenderInstructions.bRecieveShadow)
            {
                ID3D11ShaderResourceView* srv = stages[shadowstageindex].m_renderTexture->GetShaderResourceView();
                SceneObjects[i]->SetTexture(SceneObjects[i]->shadowTextureIndex, srv);
            }

            SceneObjects[i]->SetCurrentShaders(SceneObjects[i]->m_RenderInstructions.bScene, SceneObjects[i]->m_RenderInstructions.bScene);
            SceneObjects[i]->Render(direct3D);
        }
	}
}

void RenderEngineClass::RenderGlass(D3DClass* direct3D)
{
    for (int i = 0; i < SceneObjects.size(); i++)
    {
        if (SceneObjects[i]->m_RenderInstructions.bGlass != -1)
        {
            UpdateSceneObjects(i);
            SceneObjects[i]->SetCurrentShaders(SceneObjects[i]->m_RenderInstructions.bGlass, SceneObjects[i]->m_RenderInstructions.bGlass);
            SceneObjects[i]->Render(direct3D);
        }
    }
}

void RenderEngineClass::UpdateSceneObjects(int index)
{
    SceneObjects[index]->Attributes.mView = GlobalAttributes.mView;
    SceneObjects[index]->Attributes.mProjection = GlobalAttributes.mProjection;
    SceneObjects[index]->Attributes.vLightDir = GlobalAttributes.vLightDir;
    SceneObjects[index]->Attributes.vLightColor = GlobalAttributes.vLightColor;
    SceneObjects[index]->Attributes.cameraPosition = GlobalAttributes.vEye;
    SceneObjects[index]->Attributes.time = GlobalAttributes.fTime;
    SceneObjects[index]->Attributes.fShadow = GlobalAttributes.fShadow;
    SceneObjects[index]->Attributes.mLightViewProj = GlobalAttributes.mLightViewProj;
}

void RenderEngineClass::RenderUI(D3DClass* direct3D)
{
    direct3D->DisableAlphaToCoverageBlending();
    direct3D->GetDeviceContext()->IASetPrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    direct3D->GetDeviceContext()->HSSetShader(NULL, NULL, 0);
    direct3D->GetDeviceContext()->DSSetShader(NULL, NULL, 0);
    direct3D->GetDeviceContext()->GSSetShader(NULL, NULL, 0);
    direct3D->TurnZBufferOff();
    if (bDrawUI)
    {
        for (int i = 0; i < UIElements.size(); i++)
        {
            if (!UIElements[i]->bHidden)
                UIElements[i]->Draw(direct3D->GetDeviceContext());
        }
    }
    //draw the mouse icon last
    if (bDrawMouse)
        m_mouseIcon->Draw(direct3D->GetDeviceContext());

    direct3D->TurnZBufferOn();
}


void RenderEngineClass::RenderHeightMap(D3DClass* direct3D)
{
    ID3D11DeviceContext* devicecontext = direct3D->GetDeviceContext();
    CalculateLightView();
    ConstantBufferShadow cb1;
    cb1.mView = XMMatrixTranspose(GlobalAttributes.mLightViewProj);
    cb1.mProjection = XMMatrixTranspose(GlobalAttributes.mProjection);
    
    for (int i = 0; i < SceneObjects.size(); i++)
    {
        if (SceneObjects[i]->m_RenderInstructions.bCastShadow!=-1 && !SceneObjects[i]->bHidden)
        {
            SceneObjects[i]->SetCurrentShaders(SceneObjects[i]->m_RenderInstructions.bCastShadow, SceneObjects[i]->m_RenderInstructions.bCastShadow);
            
            cb1.mWorld = XMMatrixTranspose(SceneObjects[i]->Attributes.mWorld);
            devicecontext->UpdateSubresource(m_ShadowConstantBuffer, 0, NULL, &cb1, 0, 0);
            devicecontext->VSSetShader(SceneObjects[i]->VertexShader->GetShader(), NULL, 0);
            devicecontext->VSSetConstantBuffers(0, 1, &m_ShadowConstantBuffer);

            devicecontext->PSSetShader(SceneObjects[i]->PixelShader->GetShader(), NULL, 0);
            devicecontext->PSSetConstantBuffers(0, 1, &m_ShadowConstantBuffer);
            ID3D11ShaderResourceView* tx = SceneObjects[i]->GetTexture(0);
            devicecontext->PSSetShaderResources(0, 1, &tx);
            devicecontext->IASetInputLayout(SceneObjects[i]->VertexShader->GetVertexLayout());
            SceneObjects[i]->mGeometry->Draw(direct3D);
        }
    }    
}


void RenderEngineClass::Render(D3DClass* direct3D)
{
    for (int i = 0; i <=maxStageIndex; i++)
    {
        if (i <= maxStageIndex - 1)
        {
            stages[i].m_renderTexture->SetRenderTarget(direct3D->GetDeviceContext(), direct3D->GetDepthStencilView());
            
            //In case of a heightmap, we want the background to be white, representing infinite distance
            if (stages[i].m_stagetype==StageType::ShadowScene)
                stages[i].m_renderTexture->ClearRenderTarget(direct3D->GetDeviceContext(), direct3D->GetDepthStencilView(), 1.0f, 1.0f, 1.0f, 1.0f);
            else if (stages[i].m_stagetype==StageType::Scene)
                stages[i].m_renderTexture->ClearRenderTarget(direct3D->GetDeviceContext(), direct3D->GetDepthStencilView(), cBackgroundColor.x, cBackgroundColor.y, cBackgroundColor.z, cBackgroundColor.w);
            else
                stages[i].m_renderTexture->ClearRenderTarget(direct3D->GetDeviceContext(), direct3D->GetDepthStencilView(), 0.0f, 0.0f, 0.0f, 0.0f);
        }
        else
        {
            //In the last stage we draw onto the screen intead of a rendertexture
            direct3D->BeginScene(cBackgroundColor.x, cBackgroundColor.y, cBackgroundColor.z, cBackgroundColor.w);
        }

        switch (stages[i].m_stagetype)
        {
        case StageType::Postprocess:
        {
            if (bWireFrame)
                direct3D->SetRasterStateSolid();
            for (int k = 0; k < stages[i].inputRenderTextures.size(); k++)
            {
                int r = stages[i].inputRenderTextures[k];
                stages[i].m_ScreenQuad->SetTexture(k, stages[r].m_renderTexture->GetShaderResourceView());
            }
            stages[i].m_ScreenQuad->Draw(direct3D->GetDeviceContext());
            break;
        }
        case StageType::PreScene:
        {
            if (bWireFrame)
                direct3D->SetRasterStateWireFrame();
            if (bGlowEnabled)
                RenderPreScene(direct3D,stages[i].fdownScale);
            break;
        }
        case StageType::ShadowScene:
        {
            if (bShadowEnabled)
            {
                RenderHeightMap(direct3D);
            }
            break;
        }
        case StageType::Scene:
        {
            if (bWireFrame)
                direct3D->SetRasterStateWireFrame();
            else
                direct3D->SetRasterStateSolid();
            RenderScene(direct3D);
            break;
        }
        case StageType::Glass:
        {
            if (bWireFrame)
                direct3D->SetRasterStateWireFrame();
            if (bGlassEnabled)
            {
                RenderGlass(direct3D);
            }
            break;
        }
        }

        if (i == maxStageIndex )
        {
            //In the last scene, draw the UI and finish the scene
            RenderUI(direct3D);  
            direct3D->EndScene();
        }

    }

}

void RenderEngineClass::Shutdown()
{
    ClearSceneObjects();
    for (int i = 0; i < stages.size(); i++)
    {
        if (stages[i].m_renderTexture)
        {
            stages[i].m_renderTexture->Shutdown();
            delete stages[i].m_renderTexture;
            stages[i].m_renderTexture = 0;
        }
        if (stages[i].m_ScreenQuad) 
        {
            stages[i].m_ScreenQuad->Shutdown();
            delete stages[i].m_ScreenQuad;
            stages[i].m_ScreenQuad = 0;
        }
    }

    if (m_ShadowConstantBuffer)
    {
        m_ShadowConstantBuffer->Release();
    }

    for (int i = 0; i < UIElements.size(); i++)
    {
        if (UIElements[i])
        {
            UIElements[i]->Shutdown();
            delete UIElements[i];
            UIElements[i] = 0;
        }
    }
    UIElements.clear();

    if (m_mouseIcon)
    {
        m_mouseIcon->Shutdown();
        delete m_mouseIcon;
        m_mouseIcon = 0;
    }
}

void RenderEngineClass::ClearSceneObjects()
{
    for (int i = 0; i < SceneObjects.size(); i++)
    {
        if (SceneObjects[i])
        {
            SceneObjects[i]->Shutdown();
            delete SceneObjects[i];
        }
    }
    SceneObjects.clear();
}

void RenderEngineClass::SetMouseIcon(UIIconClass* mouse)
{
    m_mouseIcon = mouse;
    bDrawMouse = true;
}

void RenderEngineClass::RemoveSceneObject(Mesh* mesh)
{
    for (int i = 0; i < SceneObjects.size(); i++)
    {
        if (mesh->nObjectID == SceneObjects[i]->nObjectID)
        {
            SceneObjects.erase(SceneObjects.begin()+i);
        }
    }
}

void RenderEngineClass::DeleteSceneObject(Mesh* mesh)
{
    int ind = -1;
    for (int i = 0; i < SceneObjects.size(); i++)
    {
        if (mesh == SceneObjects[i])
        {
            mesh->Shutdown();
            delete mesh;
            ind = i;
            break;
        }
    }
    if (ind != -1)
    {
        SceneObjects.erase(SceneObjects.begin() + ind);
    }
}

void RenderEngineClass::DeleteUIElement(UIClass* UI)
{
    int ind = -1;
    for (int i = 0; i < UIElements.size(); i++)
    {
        if (UI == UIElements[i])
        {
            UI->Shutdown();
            delete UI;
            ind = i;
            break;
        }
    }
    if (ind != -1)
    {
        UIElements.erase(UIElements.begin() + ind);
    }
}

void RenderEngineClass::RemoveSceneObject(ModelClass* model)
{
    for (int j = 0; j < model->MeshElements.size(); j++)
    {
        RemoveSceneObject(model->MeshElements[j]);
    }
}

void RenderEngineClass::DeleteSceneObject(ModelClass* model)
{  
    for (int j = 0; j < model->MeshElements.size(); j++)
    {
        DeleteSceneObject(model->MeshElements[j]);
    }
    delete model;
}

unsigned long RenderEngineClass::numTrianglesDrawn()
{
    unsigned long sum = 0;
    for (int i = 0; i < SceneObjects.size(); i++)
    {
        if (!SceneObjects[i]->bInstanced)
            sum += SceneObjects[i]->mGeometry->numIndices() / 3;
        else
        {
            sum += static_cast<InstancedMeshGeometryClass*>(SceneObjects[i]->mGeometry)->numInstances() *
                    SceneObjects[i]->mGeometry->numIndices() / 3;
        }
    }
    return sum;
}

int RenderEngineClass::numStages()
{
    return stages.size();
}

void RenderEngineClass::SetStageIndex(int n)
{
    maxStageIndex = n;
}

void RenderEngineClass::SetBackgroundColor(XMFLOAT4 fcolor)
{
    cBackgroundColor = fcolor;
}

void RenderEngineClass::CalculateCameraPosition()
{
    //Camera position
    XMVECTOR det = XMMatrixDeterminant(GlobalAttributes.mView);
    XMFLOAT4X4 mInverseView;
    XMStoreFloat4x4(&mInverseView, XMMatrixInverse(&det, GlobalAttributes.mView));
    GlobalAttributes.vEye = XMFLOAT3(mInverseView._41, mInverseView._42, mInverseView._43);
}

void RenderEngineClass::CalculateLightView()
{
    XMVECTOR At = XMVectorSet(0.0f, 0.0f, 0.0f, 0.0f);
    XMVECTOR Up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);
    GlobalAttributes.mLightViewProj = XMMatrixLookAtLH(XMLoadFloat3(&GlobalAttributes.vLightPosition),At,Up);
    GlobalAttributes.mLightViewProj = GlobalAttributes.mLightViewProj*GlobalAttributes.mProjection;
}
