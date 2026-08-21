#include "visual.h"




void esp::Update()
{

    if (!cfg::BoxEsp && !cfg::HpEsp && !cfg::LinesEsp && !cfg::FillBox && !cfg::CornerBox && !cfg::HeadDot)
        return;


    uintptr_t localPlayerPtr  = *reinterpret_cast<uintptr_t*>(mem::ac_base + offs::LocalPlayer);
    uintptr_t entityListArray = *reinterpret_cast<uintptr_t*>(mem::ac_base + offs::EntityList);
    Matrix4x4* viewMatrix     = reinterpret_cast<Matrix4x4*>(offs::ViewMatrix);

    if (!localPlayerPtr || !entityListArray || !viewMatrix)
        return;

    Entity* LocalPlayer = reinterpret_cast<Entity*>(localPlayerPtr);
    int numOfPlayers    = *reinterpret_cast<int*>(mem::ac_base + offs::NumOfPlayers);


    if (numOfPlayers <= 1 || numOfPlayers > 64)
        return;

    ImGuiIO& io = ImGui::GetIO();
    int windowWidth  = static_cast<int>(io.DisplaySize.x);
    int windowHeight = static_cast<int>(io.DisplaySize.y);
    ImDrawList* drawList = ImGui::GetBackgroundDrawList();


    for (int i = 1; i < numOfPlayers; i++)
    {
        uintptr_t playerPtr = *reinterpret_cast<uintptr_t*>(entityListArray + (i * 0x4));
        if (!playerPtr)
            continue;

        Entity* player = reinterpret_cast<Entity*>(playerPtr);
        if (cfg::TeamCheckVisual && player->Team == LocalPlayer->Team)
            continue;
        RenderESP(player, LocalPlayer, *viewMatrix, windowWidth, windowHeight, drawList);
    }
}

void esp::RenderESP(Entity* player, Entity* localPlayer, const Matrix4x4& viewMatrix, int screenW, int screenH, ImDrawList* drawList)
{

    if (!player || player == localPlayer)
        return;

    if (player->PlayerHealth <= 0 || player->PlayerHealth > 100)
        return;

    bool isTeammate = (player->Team == localPlayer->Team);


    Vector3 footWorldPos = player->PlayerPos;
    Vector3 headWorldPos = player->HeadPos; 

 
    Vector3 headTopWorldPos = headWorldPos;
    headTopWorldPos.z += 0.8f;

    Vector2 screenFoot, screenHeadCenter, screenHeadTop;
    if (!WorldToScreen(footWorldPos, screenFoot, viewMatrix, screenW, screenH) ||
        !WorldToScreen(headWorldPos, screenHeadCenter, viewMatrix, screenW, screenH) ||
        !WorldToScreen(headTopWorldPos, screenHeadTop, viewMatrix, screenW, screenH))
    {
        return;
    }

    float boxHeight = screenFoot.y - screenHeadTop.y;
    if (boxHeight <= 0) return;
    float boxWidth = boxHeight / 2.0f;

    ImVec2 topLeft(screenHeadTop.x - (boxWidth / 2.0f), screenHeadTop.y);
    ImVec2 bottomRight(screenHeadTop.x + (boxWidth / 2.0f), screenFoot.y);

    ImU32 boxColor = isTeammate ? IM_COL32(0, 255, 0, 255) : IM_COL32(255, 0, 0, 255);

    // Малювання візуальних елементів
    DrawBox(drawList, topLeft, bottomRight, boxColor);
    // DrawLines тепер приймає готові екранні координати
    DrawLines(drawList, screenHeadCenter, screenFoot, screenW, screenH);
    DrawHpBar(player, boxHeight, topLeft, bottomRight, drawList);
    DrawFillBox(topLeft, bottomRight, drawList);

    // Нова функція для малювання крапки на голові
    DrawHeadDot(drawList, screenHeadCenter);
}


void esp::DrawBox(ImDrawList* drawList, const ImVec2& topLeft, const ImVec2& bottomRight, ImU32 color, float thickness)
{
    if (cfg::BoxEsp)
    {
      ImU32 boxColor = IM_COL32(
          static_cast<int>(cfg::BoxColor[0] * 255.0f),
          static_cast<int>(cfg::BoxColor[1] * 255.0f),
          static_cast<int>(cfg::BoxColor[2] * 255.0f),
          255
       );
          drawList->AddRect(topLeft, bottomRight, boxColor, 3.0f, 0, thickness);
    }
}

void esp::DrawCornerBox(ImDrawList* drawList, const ImVec2& topLeft, const ImVec2& bottomRight, ImU32 color, float thickness)
{
    if (cfg::CornerBox)
    {


        float width = bottomRight.x - topLeft.x;
        float height = bottomRight.y - topLeft.y;

        // Довжина відрізків кутика (наприклад, 1/4 від ширини боксу)
        float lineW = width / 4.0f;
        float lineH = height / 4.0f;

        // Верхній лівий кут
        drawList->AddLine(topLeft, ImVec2(topLeft.x + lineW, topLeft.y), color, thickness);
        drawList->AddLine(topLeft, ImVec2(topLeft.x, topLeft.y + lineH), color, thickness);

        // Верхній правий кут
        drawList->AddLine(ImVec2(bottomRight.x, topLeft.y), ImVec2(bottomRight.x - lineW, topLeft.y), color, thickness);
        drawList->AddLine(ImVec2(bottomRight.x, topLeft.y), ImVec2(bottomRight.x, topLeft.y + lineH), color, thickness);

        // Нижній лівий кут
        drawList->AddLine(ImVec2(topLeft.x, bottomRight.y), ImVec2(topLeft.x + lineW, bottomRight.y), color, thickness);
        drawList->AddLine(ImVec2(topLeft.x, bottomRight.y), ImVec2(topLeft.x, bottomRight.y - lineH), color, thickness);

        // Нижній правий кут
        drawList->AddLine(bottomRight, ImVec2(bottomRight.x - lineW, bottomRight.y), color, thickness);
        drawList->AddLine(bottomRight, ImVec2(bottomRight.x, bottomRight.y - lineH), color, thickness);
    }
}

void esp::DrawHeadDot(ImDrawList* drawList, const Vector2& screenHeadPos)
{
    if (cfg::HeadDot)
    {
        ImU32 dotColor = IM_COL32(
            static_cast<int>(cfg::HeadDotColor[0] * 255.0f),
            static_cast<int>(cfg::HeadDotColor[1] * 255.0f),
            static_cast<int>(cfg::HeadDotColor[2] * 255.0f),
            255
        );

        float radius = 3.0f;


        drawList->AddCircleFilled(ImVec2(screenHeadPos.x, screenHeadPos.y), radius, dotColor);
    }
}

void esp::DrawLines(ImDrawList* drawList, const Vector2& screenHead, const Vector2& screenFoot, int screenW, int screenH)
{
    if (cfg::LinesEsp)
    {
        ImU32 lineColor = IM_COL32(
            static_cast<int>(cfg::LinesColor[0] * 255.0f),
            static_cast<int>(cfg::LinesColor[1] * 255.0f),
            static_cast<int>(cfg::LinesColor[2] * 255.0f),
            255
        );

        // Лінія йде від центру верху екрана до центру голови
        drawList->AddLine(
            ImVec2(static_cast<float>(screenW) / 2.0f, 0.0f),
            ImVec2(screenHead.x, screenHead.y),
            lineColor,
            0.5f
        );
    }
}

void esp::DrawHpBar(Entity* player,float boxHeight, ImVec2 topLeft, ImVec2 bottomRight, ImDrawList* drawList)
{
    if (cfg::HpEsp)
    {
        float healthPercent = player->PlayerHealth / 100.0f;
        float barWidth = 4.0f;
        ImVec2 barTopLeft(topLeft.x - barWidth - 3.0f, topLeft.y);
        ImVec2 barBottomRight(topLeft.x - 3.0f, bottomRight.y);

        drawList->AddRectFilled(barTopLeft, barBottomRight, IM_COL32(0, 0, 0, 180));
        float currentHealthHeight = boxHeight * healthPercent;
        ImVec2 fillTopLeft(barTopLeft.x, bottomRight.y - currentHealthHeight);
        drawList->AddRectFilled(fillTopLeft, barBottomRight, IM_COL32((1.0f - healthPercent) * 255, healthPercent * 255, 0, 255));
    }
}

void esp::DrawFillBox(const ImVec2& topLeft, const ImVec2& bottomRight, ImDrawList* drawList)
{
    if (cfg::FillBox)
    {
        ImU32 fillColor = IM_COL32(
            static_cast<int>(cfg::FillColor[0] * 255.0f),
            static_cast<int>(cfg::FillColor[1] * 255.0f),
            static_cast<int>(cfg::FillColor[2] * 255.0f),
            50
        );
        drawList->AddRectFilled(topLeft, bottomRight, fillColor);
    }
}


bool esp::WorldToScreen(Vector3 pos, Vector2& screen, const Matrix4x4& matrix, int windowWidth, int windowHeight)
{
    Vector4 clipCoords = matrix * Vector4{ pos.x, pos.y, pos.z, 1.0f };

    if (clipCoords.w < 0.1f)
        return false;

    Vector3 NDC;
    NDC.x = clipCoords.x / clipCoords.w;
    NDC.y = clipCoords.y / clipCoords.w;
    NDC.z = clipCoords.z / clipCoords.w;

    screen.x = (windowWidth / 2.0f * NDC.x) + (windowWidth / 2.0f);
    screen.y = -(windowHeight / 2.0f * NDC.y) + (windowHeight / 2.0f);
    return true;
}
