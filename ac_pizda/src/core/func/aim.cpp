#include "aim.h"

static float NormalizeAngle(float angle)
{
    while (angle > 180.0f) angle -= 360.0f;
    while (angle < -180.0f) angle += 360.0f;
    return angle;
}

static Vector3 CalculateAngle(const Vector3& src, const Vector3& dst)
{
    Vector3 delta = dst - src;
    float dist2D = std::sqrt(delta.x * delta.x + delta.y * delta.y);

    float yaw = -std::atan2(delta.x, delta.y) * (180.0f / M_PI) + 180.0f;
    float pitch = std::atan2(delta.z, dist2D) * (180.0f / M_PI);

    return Vector3(yaw, pitch, 0.0f);
}

static float CalculateFov(const Vector3& currentAngles, const Vector3& targetAngles)
{
    float deltaYaw = NormalizeAngle(targetAngles.x - currentAngles.x);
    float deltaPitch = NormalizeAngle(targetAngles.y - currentAngles.y);

    return std::sqrt(deltaYaw * deltaYaw + deltaPitch * deltaPitch);
}

void aim::Update()
{
    if (!cfg::AimBot && !cfg::SilentAim && !cfg::InfAmmo)
        return;

    uintptr_t localPlayerPtr = *reinterpret_cast<uintptr_t*>(mem::ac_base + offs::LocalPlayer);
    if (!localPlayerPtr)
        return;

    Entity* localPlayer = reinterpret_cast<Entity*>(localPlayerPtr);
    if (!localPlayer || localPlayer->PlayerHealth <= 0 || localPlayer->PlayerHealth > 100)
        return;

    Vector2 targetScreenPos;
    Entity* target = GetClosestEnemy(targetScreenPos);

    AimBot(target, localPlayer);
    WeaponStats(localPlayer);
    SilentAim();
    FOVCircle(cfg::FovRadius, target != nullptr, targetScreenPos, IM_COL32(255, 255, 255, 255), 1.5f, 64);
}

Entity* aim::GetClosestEnemy(Vector2& outTargetScreenPos)
{
    uintptr_t localPlayerPtr = *reinterpret_cast<uintptr_t*>(mem::ac_base + offs::LocalPlayer);
    uintptr_t entityListPtr = *reinterpret_cast<uintptr_t*>(mem::ac_base + offs::EntityList);
    Matrix4x4* viewMatrix = reinterpret_cast<Matrix4x4*>(offs::ViewMatrix);

    if (!localPlayerPtr || !entityListPtr || !viewMatrix)
        return nullptr;

    Entity* localPlayer = reinterpret_cast<Entity*>(localPlayerPtr);
    if (!localPlayer || localPlayer->PlayerHealth <= 0 || localPlayer->PlayerHealth > 100)
        return nullptr;

    int numPlayers = *reinterpret_cast<int*>(mem::ac_base + offs::NumOfPlayers);
    if (numPlayers <= 1 || numPlayers > 64)
        return nullptr;

    Entity** entityList = reinterpret_cast<Entity**>(entityListPtr);

    ImGuiIO& io = ImGui::GetIO();
    int windowWidth = static_cast<int>(io.DisplaySize.x);
    int windowHeight = static_cast<int>(io.DisplaySize.y);
    Vector2 screenCenter = { io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f };

    Entity* bestTarget = nullptr;
    float bestDistance = cfg::FovRadius;
    Vector2 bestScreenPos = { 0.0f, 0.0f };

    for (int i = 1; i < numPlayers; i++)
    {
        Entity* currentEntity = entityList[i];

        if (!currentEntity || currentEntity->PlayerHealth <= 0 || currentEntity->PlayerHealth > 100)
            continue;

        if (cfg::TeamCheck && currentEntity->Team == localPlayer->Team)
            continue;

        Vector2 screenPos;
        if (!esp::WorldToScreen(currentEntity->HeadPos, screenPos, *viewMatrix, windowWidth, windowHeight))
            continue;

        float dist = std::hypot(screenPos.x - screenCenter.x, screenPos.y - screenCenter.y);

        if (dist < bestDistance)
        {
            bestDistance = dist;
            bestTarget = currentEntity;
            bestScreenPos = screenPos; 
        }
    }

    if (bestTarget)
    {
        outTargetScreenPos = bestScreenPos;
    }

    return bestTarget;
}

Entity* aim::GetClosestEnemy()
{
    uintptr_t localPlayerPtr = *reinterpret_cast<uintptr_t*>(mem::ac_base + offs::LocalPlayer);
    if (!localPlayerPtr)
        return nullptr;

    Entity* localPlayer = reinterpret_cast<Entity*>(localPlayerPtr);
    if (!localPlayer || localPlayer->PlayerHealth <= 0 || localPlayer->PlayerHealth > 100)
        return nullptr;

    uintptr_t entityListPtr = *reinterpret_cast<uintptr_t*>(mem::ac_base + offs::EntityList);
    int numPlayers = *reinterpret_cast<int*>(mem::ac_base + offs::NumOfPlayers);

    if (!entityListPtr || numPlayers <= 1)
        return nullptr;

    Entity** entityList = reinterpret_cast<Entity**>(entityListPtr);

    Entity* closestEnemy = nullptr;
    float closestDistance = 999999.0f;

    for (int i = 1; i < numPlayers; i++)
    {
        Entity* currentEntity = entityList[i];

        if (!currentEntity)
            continue;

        if (currentEntity->PlayerHealth <= 0 || currentEntity->PlayerHealth > 100)
            continue;

        if (cfg::TeamCheck && currentEntity->Team == localPlayer->Team)
            continue;

        float dist = Vector3::distance(localPlayer->HeadPos, currentEntity->HeadPos);

        if (dist < closestDistance)
        {
            closestDistance = dist;
            closestEnemy = currentEntity;
        }
    }

    return closestEnemy;
}

void aim::SilentAim()
{
    if (!cfg::SilentAim)
    {
        aim::HasTarget = false;
        return;
    }

    Entity* enemy = GetClosestEnemy();

    if (enemy != nullptr)
    {
        aim::NearEnemy = enemy->HeadPos; 
        aim::HasTarget = true;
    }
    else
    {
        aim::HasTarget = false; 
    }
}

void aim::AimBot(Entity* target, Entity* localPlayer)
{
    if (!cfg::AimBot)
        return;

    if (!target || !localPlayer)
        return;

    if (!(GetAsyncKeyState(VK_RBUTTON) & 0x8000))
        return;

    Vector3 delta = target->HeadPos - localPlayer->HeadPos;

    float dist2D = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    if (dist2D < 0.001f)
        return;

    float yaw = -std::atan2(delta.x, delta.y) * (180.0f / M_PI) + 180.0f;
    float pitch = std::atan2(delta.z, dist2D) * (180.0f / M_PI);

    localPlayer->ViewAngles.x = yaw;
    localPlayer->ViewAngles.y = pitch;
}

void aim::FOVCircle(float radius, bool hasTarget, const Vector2& targetPos, ImU32 color, float thickness, int segments)
{
    if (!cfg::AimBot || radius <= 0.0f)
        return;

    ImGuiIO& io = ImGui::GetIO();
    ImVec2 screen_center = ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f);
    ImDrawList* draw_list = ImGui::GetForegroundDrawList();


    draw_list->AddCircle(screen_center, radius, color, segments, thickness);


    if (hasTarget)
    {
        ImU32 lineColor = IM_COL32(255, 0, 0, 255); 
        draw_list->AddLine(screen_center, ImVec2(targetPos.x, targetPos.y), lineColor, 1.5f);
    }
}

void aim::WeaponStats(Entity* localPlayer)
{
    if (!localPlayer)
        return;

    static bool wasInfAmmo = false;
    int ammoBuff = 0;

    if (localPlayer->PlayerHealth <= 0) {
        wasInfAmmo = false;
        return;
    }

    if (cfg::InfAmmo) {
        if (!wasInfAmmo) {
            ammoBuff = localPlayer->Inventory->CurrentWeaponMain->CurrentWeaponAmmo;
            wasInfAmmo = true;
        }

        localPlayer->Inventory->CurrentWeaponMain->CurrentWeaponAmmo = 1488;
    }
    else if (wasInfAmmo) {
        localPlayer->Inventory->CurrentWeaponMain->CurrentWeaponAmmo = ammoBuff;
        wasInfAmmo = false;
    }
}

Vector3 aim::GetClosestEnemyV()
{
    Entity* enemy = GetClosestEnemy();
    if (enemy)
    {
        return enemy->HeadPos;
    }

    return Vector3(0.0f, 0.0f, 0.0f);
}
