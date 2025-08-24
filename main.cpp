//--------------------------------------------------------------------------------------
//
// This application demonstrates simple lighting in the vertex shader
//
// Copyright (c) Microsoft Corporation. All rights reserved.
//--------------------------------------------------------------------------------------
//#include <vld.h>
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include "resource.h"
#include <sstream>
#include <iomanip>
#include <string>
#include <stdlib.h>
#include <time.h>
#include "d3dclass.h"
#include <memory>
#include "globalvariables.h"
#include "systemclass.h"
#include "core.h"



//--------------------------------------------------------------------------------------
// Global Variables
//--------------------------------------------------------------------------------------
D3D_DRIVER_TYPE         g_driverType = D3D_DRIVER_TYPE_NULL;
D3D_FEATURE_LEVEL       g_featureLevel = D3D_FEATURE_LEVEL_11_0;

SystemClass*            m_Window;
D3DClass*               m_Direct3D;
int                     nObjectIndex = 0;
TextureArrayClass*      GlobalTextureList;
InputClass*             m_input;
double                   deltaTime;
int                     FPS;
const UINT              cSampleCount=1;  
const UINT              cSampleQuality = 0;//For antialiasing:  Count  Max Quality
                                            //                     1        0
                                            //                     2        4
                                            //                     4        16
                                            //                     8        16




//--------------------------------------------------------------------------------------
// Forward declarations
//--------------------------------------------------------------------------------------
HRESULT InitDevice();
void CleanupDevice();
void Render();
bool HandleInput();


//--------------------------------------------------------------------------------------
// Entry point to the program. Initializes everything and goes into a message processing 
// loop. Idle time is used to render the scene.
//--------------------------------------------------------------------------------------
int WINAPI wWinMain( HINSTANCE hInstance, HINSTANCE hPrevInstance, LPWSTR lpCmdLine, int nCmdShow )
{
    UNREFERENCED_PARAMETER( hPrevInstance );
    UNREFERENCED_PARAMETER( lpCmdLine );

    m_Window = new SystemClass;
    if (!m_Window->InitWindow(hInstance, nCmdShow, { 0,0,1960,1024 }))
    {
        delete m_Window;
        return 0;
    }

    if( FAILED( InitDevice() ) )
    {
        CleanupDevice();
        return 0;
    }
   
    while(true)
    {
        HandleInput();
        if (m_input->IsEscapePressed())
            break;           

        Render();
    }

    CleanupDevice();

    return 0;
}


bool HandleInput()
{
    static DWORD prevtickcount = GetTickCount();
    deltaTime = (GetTickCount() - prevtickcount) / 1000.0;
   
    static int FPScount=0;
    ++FPScount;
    if (int((float)GetTickCount() / 1000.0f) > int((float)prevtickcount / 1000.0f))
    {
        FPS = FPScount;
        FPScount = 0;
    }
    prevtickcount = GetTickCount();

    return core_HandleInput();
}



//--------------------------------------------------------------------------------------
// Create Direct3D device and swap chain
//--------------------------------------------------------------------------------------
HRESULT InitDevice()
{
    srand(time(NULL));

    HRESULT hr = S_OK;

    UINT createDeviceFlags = 0;
#ifdef _DEBUG
    createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

    D3D_DRIVER_TYPE driverTypes[] =
    {
        D3D_DRIVER_TYPE_HARDWARE,
        D3D_DRIVER_TYPE_WARP,
        D3D_DRIVER_TYPE_REFERENCE,
    };
    UINT numDriverTypes = ARRAYSIZE( driverTypes );

    D3D_FEATURE_LEVEL featureLevels[] =
    {
        D3D_FEATURE_LEVEL_11_0,
        D3D_FEATURE_LEVEL_10_1,
        D3D_FEATURE_LEVEL_10_0,
    };
	UINT numFeatureLevels = ARRAYSIZE( featureLevels );

    //Init texture list
    GlobalTextureList = new TextureArrayClass;

    //Load our graphics device
    m_Direct3D = new D3DClass;
    m_Direct3D->Initialize(m_Window->GetWidth(), m_Window->GetHeight(), false, m_Window->GetHwnd(), false, 1000.0f, 0.01f);
    
    //Load inut device
    m_input = new InputClass;
    if (!m_input->Initialize(m_Window->GethInstance(), m_Window->GetHwnd(), m_Window->GetWidth(), m_Window->GetHeight()))
    {
        MessageBox(NULL, L"The input device cannot be initialized.", L"Error", MB_OK);
        return E_FAIL;
    }

    //Initialize the bulk of the program
 
    if (!core_Initialize())
        return E_FAIL;
   

    return S_OK;
}


//--------------------------------------------------------------------------------------
// Clean up the objects we've created
//--------------------------------------------------------------------------------------
void CleanupDevice()
{
    if (m_Direct3D)
    {
        m_Direct3D->Shutdown();
        delete m_Direct3D;
        m_Direct3D = 0;
    }

    if (m_input)
    {
        m_input->Shutdown();
        delete m_input;
        m_input = 0;
    }

    //Delete UI objects
    core_Shutdown();
  
    //Delete all textures and shaders.
    ReleaseShaders();
    
    if (GlobalTextureList)
    {
        GlobalTextureList->Shutdown();
        delete GlobalTextureList;
        GlobalTextureList = 0;
    }

    delete m_Window;
}

//--------------------------------------------------------------------------------------
// Render a frame
//--------------------------------------------------------------------------------------
void Render()
{
   core_Render();
}


