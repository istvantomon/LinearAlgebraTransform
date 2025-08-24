#include "buttonclass.h"
#include "checkboxclass.h"
#include "sliderclass.h"
#include "scrolldownclass.h"
#include "mouseclass.h"
#include "globalvariables.h"
#include <chrono>
#include "core_UI_handler.h"

std::string float_to_string(float x, int precision)
{
    std::string s = std::to_string(x);
    int ind = 0;
    while (ind < s.size() && s[ind] != '.')
        ind++;
    if (ind < s.size())
    {
        s = s.substr(0, (std::min)((int)s.size(), ind + 1 + precision));
        while (s.back() == '0')
            s.pop_back();
        if (s.back() == '.')
            s.pop_back();
    }
    if (s == "-0")
        s = "0";
    return s;
}

struct MatrixText
{
    const float gapx = 2.0;
    const float gapy = 2.0;
    TextClass* entry[16];
    UIIconClass* leftbracket;
    UIIconClass* rightbracket;
    void Initialize(GameContext* gc, float posX, float posY, float size)
    {
        TextSetup setup;
        setup.flags = Text_Flag_Center;
        setup.letterSize = size;
        setup.maxNumLetters = 10;
        setup.color = XMFLOAT4(1.0, 1.0, 1.0, 1.0);
        for (int i = 0; i < 4; i++)
        {
            for (int j = 0; j < 4; j++)
            {
                setup.posX= posX + (float)i * gapx * size;
                setup.posY= posY + (float)j * gapy * size;

                int ind = 4 * i + j;
                entry[ind] = new TextClass;
                entry[ind]->SetText(m_Direct3D, &setup);
                gc->renderEngine->AddUIElement(entry[ind]);
            }
        }
        float height = 3.0 * size * gapy + size;
        float width = 0.125 * height;
        leftbracket = new UIIconClass;
        leftbracket->SetIcon(m_Direct3D,posX-size*1.5,
            posY,width,height,
            "UI/Matrix_Left_Bracket.png",
            "UI/iconshader.fx","VS","PS");
        gc->renderEngine->AddUIElement(leftbracket);

        rightbracket = new UIIconClass;
        rightbracket->SetIcon(m_Direct3D, posX + 3*gapy*size+ size*0.5,
            posY, width, height,
            "UI/Matrix_Right_Bracket.png",
            "UI/iconshader.fx", "VS", "PS");
        gc->renderEngine->AddUIElement(rightbracket);
    }
    void DisplayMatrix(XMMATRIX mat)
    {
        const int FLOAT_PRECISION = 2;
        XMFLOAT4X4 m;
        XMStoreFloat4x4(&m, mat);
        std::string entry_text[16];
        entry_text[0] = float_to_string(m._11, FLOAT_PRECISION);
        entry_text[1] = float_to_string(m._12, FLOAT_PRECISION);
        entry_text[2] = float_to_string(m._13, FLOAT_PRECISION);
        entry_text[3] = float_to_string(m._14, FLOAT_PRECISION);
        entry_text[4] = float_to_string(m._21, FLOAT_PRECISION);
        entry_text[5] = float_to_string(m._22, FLOAT_PRECISION);
        entry_text[6] = float_to_string(m._23, FLOAT_PRECISION);
        entry_text[7] = float_to_string(m._24, FLOAT_PRECISION);
        entry_text[8] = float_to_string(m._31, FLOAT_PRECISION);
        entry_text[9] = float_to_string(m._32, FLOAT_PRECISION);
        entry_text[10] = float_to_string(m._33, FLOAT_PRECISION);
        entry_text[11] = float_to_string(m._34, FLOAT_PRECISION);
        entry_text[12] = float_to_string(m._41, FLOAT_PRECISION);
        entry_text[13] = float_to_string(m._42, FLOAT_PRECISION);
        entry_text[14] = float_to_string(m._43, FLOAT_PRECISION);
        entry_text[15] = float_to_string(m._44, FLOAT_PRECISION);

        for (int i = 0; i < 16; i++)
            entry[i]->UpdateText(m_Direct3D, entry_text[i]);
    }
};


std::chrono::time_point<std::chrono::steady_clock> timepoint;


std::vector<TextClass*> analysistext;
std::vector<CheckboxClass*> checkboxes;
ScrolldownClass* trans_select;
XMFLOAT4 textcolor;
ButtonClass* reset_world;
ButtonClass* reset_view;
MatrixText mWorld_text;
MatrixText mView_text;
MatrixText mProj_text;



int framecounter = 0;

bool mz_InitUI(GameContext& gc)
{
    textcolor = XMFLOAT4(1.0, 1.0, 1.0, 1.0);
    analysistext.resize(10);
    for (int i = 0; i < analysistext.size(); i++)
    {
        analysistext[i] = new TextClass;
        TextSetup txtsetup;
        txtsetup.posX = 0.01;
        txtsetup.posY = 0.01 + 0.035 * (float)i;
        txtsetup.letterSize = 0.025;
        txtsetup.maxNumLetters = 100;
        txtsetup.maxWidth = 100;
        txtsetup.fLetterGap = 0.0;
        analysistext[i]->SetText(m_Direct3D, &txtsetup);
        analysistext[i]->SetSharpness(1.0f);
        analysistext[i]->SetColor(textcolor);
        gc.renderEngine->AddUIElement(analysistext[i]);
    }

    std::vector<std::string> checkboxTexts;
    checkboxes.resize(checkboxTexts.size());
    for (int i = 0; i < checkboxes.size(); i++)
    {
        checkboxes[i] = new CheckboxClass;
        checkboxes[i]->Initialize(m_Direct3D, 0.01, 0.96 - 0.03 * (float)i, 0.025, checkboxTexts[i]);
        checkboxes[i]->m_Text->SetColor(textcolor);
        checkboxes[i]->SetState(false);
        gc.renderEngine->AddUIElement(checkboxes[i]);
    }

    trans_select = new ScrolldownClass;
    trans_select->Initialize(m_Direct3D, 0.01, 0.5, 0.2, 0.035);
    trans_select->AddItem(m_Direct3D, "Rotation X");
    trans_select->AddItem(m_Direct3D, "Rotation Y");
    trans_select->AddItem(m_Direct3D, "Rotation Z");
    trans_select->AddItem(m_Direct3D, "Translation X");
    trans_select->AddItem(m_Direct3D, "Translation Y");
    trans_select->AddItem(m_Direct3D, "Translation Z");
    trans_select->AddItem(m_Direct3D, "Scaling");
    trans_select->SetCurrentIndex(m_Direct3D, 0);
    gc.renderEngine->AddUIElement(trans_select);
    
    reset_world = new ButtonClass;
    reset_world->Initialize(m_Direct3D, 0.01, 0.1, 0.15,0.035, "Reset World");
    gc.renderEngine->AddUIElement(reset_world);

    reset_view = new ButtonClass;
    reset_view->Initialize(m_Direct3D, 0.01, 0.15, 0.15, 0.035, "Reset View");
    gc.renderEngine->AddUIElement(reset_view);

    analysistext[1]->UpdateTextBox(m_Direct3D, 0.77, 0.04, 0.03, "World matrix");
    mWorld_text.Initialize(&gc, 0.8, 0.1, 0.02);
    mWorld_text.DisplayMatrix(gc.test_object->GetWorldMatrix(0));

    analysistext[2]->UpdateTextBox(m_Direct3D, 0.77, 0.3, 0.03, "View matrix");
    mView_text.Initialize(&gc, 0.8, 0.36, 0.02);
    mView_text.DisplayMatrix(gc.camera->GetViewMatrix());

    analysistext[3]->UpdateTextBox(m_Direct3D, 0.77, 0.56, 0.03, "Projection matrix");
    mProj_text.Initialize(&gc, 0.8, 0.62, 0.02);
    mProj_text.DisplayMatrix(gc.mProj);

    analysistext[4]->UpdateTextBox(m_Direct3D, 0.5, 0.9, 0.04, 
        "Output vector = Projection * View * World * (Input vector)",
        Text_Flag_Center);

    timepoint = std::chrono::steady_clock::now();

    return true;
}

void mz_UpdateFPS()
{
    //FPS
    framecounter += 1;
    auto timenow = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(timenow - timepoint).count() > 1000)
    {
        analysistext[0]->UpdateText(m_Direct3D, "FPS: " + std::to_string(framecounter));
        framecounter = 0;
        timepoint = timenow;
    }
}


bool core_HandleUI(GameContext& gc)
{

    for (int i = 0; i < checkboxes.size(); i++)
        checkboxes[i]->HandleInput(m_Direct3D, m_input);
    trans_select->HandleInput(m_Direct3D, m_input);

    if (m_input->IsLeftMouseDragging() && !m_input->bFocusCaptured)
    {
        int dX, dY;
        m_input->GetMouseLocationChange(dX, dY);
        float delta_x, delta_y;
        delta_x = -(float)(dX) / 100.0f;
        delta_y = -(float)(dY) / 100.0f;
        XMMATRIX mTransform=XMMatrixIdentity() ;
        switch (trans_select->SelectedIndex())
        {
        case 0: mTransform = XMMatrixRotationX(delta_x); break;
        case 1: mTransform = XMMatrixRotationY(delta_x); break;
        case 2: mTransform = XMMatrixRotationZ(delta_x); break;
        case 3: mTransform = XMMatrixTranslation(delta_x, 0.0, 0.0); break;
        case 4: mTransform = XMMatrixTranslation(0.0, delta_x, 0.0); break;
        case 5: mTransform = XMMatrixTranslation(0.0, 0.0, delta_x); break;
        case 6: float x = exp(delta_x); mTransform = XMMatrixScaling(x, x, x); break;
        };
        gc.test_object->SetWorldMatrix(gc.test_object->GetWorldMatrix(0)*mTransform, 0);
        mWorld_text.DisplayMatrix(gc.test_object->GetWorldMatrix(0));
    }

    mView_text.DisplayMatrix(gc.camera->GetViewMatrix());

    reset_world->HandleInput(m_Direct3D, m_input);
    if (reset_world->bOnClick(m_input))
    {
        gc.test_object->SetWorldMatrix(XMMatrixIdentity(), 0);
        mWorld_text.DisplayMatrix(gc.test_object->GetWorldMatrix(0));
    }

    if (reset_view->bOnClick(m_input))
    {
        XMVECTOR Eye = XMVectorSet(0.0f, 0.0f, -10.0f, 1.0f);
        XMVECTOR LookTo = XMVectorSet(0.0f, 0.0f, 0.0f, 1.0f);
        XMVECTOR Up = XMVectorSet(0.0f, 1.0f, 0.0f, 1.0f);
        gc.camera->Initialize(Eye, LookTo, Up);
    }
    return true;
}