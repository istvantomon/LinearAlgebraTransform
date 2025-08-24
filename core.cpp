#include "primitivegeometries.h"
#include <fstream>
#include "cameraclass.h"
#include "polygonclass.h"
#include "particleeffect.h"
#include "core_UI_handler.h"
#include "buttonclass.h"
#include "checkboxclass.h"
#include "sliderclass.h"
#include "scrolldownclass.h"
#include "mouseclass.h"
#include "globalvariables.h"
#include "collision.h"

const std::string RENDERENGINE_POSTPROCESS_BASIC = "PostProcess/RenderFlow_Basic.txt";
const std::string RENDERENGINE_POSTPROCESS_GLOW = "PostProcess/RenderFlow_Glow.txt";
const std::string RENDERENGINE_POSTPROCESS_GLOW_GLASS = "PostProcess/RenderFlow_Glow_Glass.txt";
const std::string RENDERENGINE_POSTPROCESS_GLOW_SHADOW = "PostProcess/RenderFlow_Glow_Shadow.txt";

float fCameraDistance = 20.0f;
MouseClass* mz_mouse;
RenderEngineClass* mz_RenderEngine;
CameraClass* mz_Camera;
XMFLOAT4 mz_lightdir = XMFLOAT4(0.3f, -1.0f, -0.3f, 1.0f); //Direction of light.
Mesh* mz_BoxWireframe;
Mesh* mz_SphereWireframe;
bool bEditMode = false;
Mesh* mz_testobject;
Mesh* mz_backgroundobject;
GameContext gc;


bool mz_InitModels();

//Loading models.
bool mz_InitModels()
{
   //fixed random seed 
    srand(time(NULL));

    //Create box
    mz_testobject = new Mesh;
    if (!mz_testobject->LoadFromFile(m_Direct3D, "Models/Utility/box.txt"))
        return false;
    mz_RenderEngine->AddSceneObject(mz_testobject);

    mz_backgroundobject = new Mesh;
    if (!mz_backgroundobject->LoadFromFile(m_Direct3D, "Models/Utility/box.txt"))
        return false;
    mz_RenderEngine->AddSceneObject(mz_backgroundobject);
    mz_backgroundobject->SetWorldMatrix(XMMatrixTranslation(-7.0, 0.0, 7.0), 0);

    //Helper objects
    mz_BoxWireframe = new Mesh;
    if (!mz_BoxWireframe->LoadFromFile(m_Direct3D,BoxWireframe(XMFLOAT3(1.0,1.0,1.0)), "Models/Utility/red_wireframe.txt"))
        return false;
    mz_BoxWireframe->bHidden = true;
    mz_RenderEngine->AddSceneObject(mz_BoxWireframe);

    mz_SphereWireframe = new Mesh;
    if (!mz_SphereWireframe->LoadFromFile(m_Direct3D, SphereWireframe(8, 4, 1.0), "Models/Utility/red_wireframe.txt"))
        return false;
    mz_SphereWireframe->bHidden = true;
    mz_RenderEngine->AddSceneObject(mz_SphereWireframe);

    return true;
}

//This is the master function responsible for loading all objects
bool core_Initialize()
{
    float dist=mz_lightdir.x*mz_lightdir.x+ mz_lightdir.y * mz_lightdir.y+ mz_lightdir.z * mz_lightdir.z;
    dist = sqrt(dist);
    mz_lightdir.x /= dist;
    mz_lightdir.y /= dist;
    mz_lightdir.z /=dist;
    //set camera
    XMVECTOR Eye = XMVectorSet(0.0f, 0.0f, -10.0f, 1.0f);
    XMVECTOR LookTo = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
    XMVECTOR Up = XMVectorSet(0.0f, 1.0f, 0.0f, 1.0f);
    mz_Camera = new CameraClass;
    mz_Camera->Initialize(Eye, LookTo, Up);
    mz_Camera->bFixedPlane = false;
    mz_Camera->SetMovementSpeed(10.0f);
    mz_Camera->nCameraState = CAMERASTATE_RIGHT_MOUSE_DOWN;

    //Create mouse icon
    mz_mouse = new MouseClass(m_Direct3D, 16.0f / 1024.0f);

	//set up render engine and load models and UI
    mz_RenderEngine = new RenderEngineClass;
    if (!mz_RenderEngine->LoadFromFile(m_Direct3D,
        RENDERENGINE_POSTPROCESS_BASIC,
        m_Window->GetWidth(), m_Window->GetHeight()))
        return false;
    mz_RenderEngine->SetBackgroundColor(XMFLOAT4(0.0f, 0.0f, 0.0f, 0.0f));
    mz_RenderEngine->SetMouseIcon(mz_mouse);
    mz_RenderEngine->bDrawUI = true;
    mz_RenderEngine->bDrawMouse = true;
    mz_RenderEngine->GlobalAttributes.vLightColor = XMFLOAT4(1.0f, 1.0f, 1.0f, 1.0f);
    m_Direct3D->GetProjectionMatrix(mz_RenderEngine->GlobalAttributes.mProjection);

    //Load models
    if (!mz_InitModels())
        return false;
 
    //Load UI
    gc.renderEngine = mz_RenderEngine;
    gc.test_object = mz_testobject;
    gc.camera = mz_Camera;
    gc.mProj = mz_RenderEngine->GlobalAttributes.mProjection;
    if (!mz_InitUI(gc))
        return false;

    return true;
}


//This is responsible for all drawing operations
void core_Render()
{
    //Setting up global parameters of the rendering stage, such as camera, ligthing and time
    mz_RenderEngine->GlobalAttributes.mView = mz_Camera->GetViewMatrix();
    mz_RenderEngine->GlobalAttributes.vLightDir = mz_lightdir;
    mz_RenderEngine->GlobalAttributes.fTime = (float)GetTickCount() / 1000.0f;
    mz_RenderEngine->GlobalAttributes.vLightPosition = XMFLOAT3(-30.0f * mz_lightdir.x, -30.0f * mz_lightdir.y, -30.0f * mz_lightdir.z);
    mz_RenderEngine->GlobalAttributes.vEye = mz_Camera->GetEyePosition();
    mz_RenderEngine->Render(m_Direct3D);
}


void CheckMouseHit()
{
    XMVECTOR vMouseDirection = MouseToSpaceDirectionVector(m_input, mz_Camera->GetViewMatrix(), mz_RenderEngine->GlobalAttributes.mProjection);
    XMVECTOR vMouseinWorld = RayIntersectXZ(mz_Camera->vEye, vMouseDirection);

  /*  for (int i = 0; i < mz_testobject->GetInstancedGeometry()->numInstances(); i++)
    {
        bool bHit = RayIntersectBoundingBox(mz_testobject,i, mz_Camera->vEye, v);
        if (bHit)
        {
            mz_BoxWireframe->Attributes.mWorld = mz_testobject->GetBoundingBoxWorldMatrix(i);
            mz_BoxWireframe->bHidden = false;
            return;
        }
    }
    mz_BoxWireframe->bHidden = true;*/
 /*   for (int i = 0; i < mz_testobject->GetInstancedGeometry()->numInstances(); i++)
    {
        bool bHit = RayIntersectBoundingSphere(mz_testobject,i, mz_Camera->vEye, vMouseDirection);
        if (bHit)
        {
            mz_SphereWireframe->Attributes.mWorld = mz_testobject->GetBoundingSphereWorldMatrix(i);
            mz_SphereWireframe->bHidden = false;
            return;
        }
    }
    mz_SphereWireframe->bHidden = true;*/
}



//This is responsible for handling all input such as keyboard and mouse messages
bool core_HandleInput()
{
    mz_UpdateFPS();
    if (!m_input->Frame())
        return false;

    mz_Camera->HandleInput(m_input, deltaTime);
    mz_mouse->Update(m_Direct3D, m_input);

    //Switch to editing mode

    if (m_input->IsKeyPressed('f'))
        mz_RenderEngine->bWireFrame = !mz_RenderEngine->bWireFrame;

    CheckMouseHit();

    int dX, dY;
    m_input->GetMouseLocationChange(dX, dY);
    if (m_input->IsMouseMoving() && !m_input->bFocusCaptured)
    {
        //Rotate the light
  /*     if (m_input->IsRightMouseDragging())
        {
            float drotx, droty;
            drotx = -(float)(dX) / 100.0f;
            droty = -(float)(dY) / 100.0f;
            XMMATRIX mRotate = XMMatrixRotationY(drotx) * XMMatrixRotationX(droty);
            XMVECTOR vvLightDir = XMLoadFloat4(&mz_lightdir);
            vvLightDir = XMVector3Transform(vvLightDir, mRotate);
            XMStoreFloat4(&mz_lightdir, vvLightDir);
        }*/
    }

    core_HandleUI(gc);
}

//Cleaning up
void core_Shutdown()
{
    if (mz_RenderEngine)
    {
        //This deletes all meshes and UI icons/texts that are uploaded to the RenderEngine
        mz_RenderEngine->Shutdown();
        delete mz_RenderEngine;
        mz_RenderEngine = 0;
    }
    delete mz_Camera;
}