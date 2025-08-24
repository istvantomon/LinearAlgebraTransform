#pragma once

struct GameContext
{
    RenderEngineClass* renderEngine;
    Mesh* test_object;
    CameraClass* camera;
    XMMATRIX mProj;
};

bool mz_InitUI(GameContext& gc);
void mz_UpdateFPS();
bool core_HandleUI(GameContext& gc);
